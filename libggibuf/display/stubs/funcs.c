/*
******************************************************************************

   Libbuf implementation for "stubs" target -- API functions.
  
   Copyright (c) Wed Aug 29 2001 by: 
	Brian S. Julin		bri@tull.umassp.edu
        Christoph Egger         Christoph_Egger@t-online.de
   
This software may be redistributed under the terms of the GNU Library
(a.k.a. "Lesser") Public License -- see the file COPYING in the parent 
directory of the source code.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.




******************************************************************************
*/

#include <stdio.h>
#include "stubsbuf.h"


/* _All_ non-local (ie not declared 'static') functions and variables _must_
   be prefixed with the extension name, and for sublibs also with a unique
   sublib identifier. This is to keep the namespace clean on systems where
   all symbols are exported by default.
*/

/*-* API Implementation */

ggiBuf_t BUF_Stubs_ggiBuf_tie(ggi_visual_t vis, 
			      ggiGA_resource_handle handle_tank,
			      ggiGA_resource_handle handle_motor,
			      ggiGA_resource_handle handle_carb, 
			      int narg, void *args)
{
	int err;
	char *fname;
	ggiBuf_t newbuf;
	struct ggiGA_resource_props *props;
	bufpriv *priv;

	priv = LIBGGI_BUFEXT(vis);

	/* Check is we actually own the resource we are being asked to tie */
	if(ggiGAGetVisual(handle_tank) != vis) goto err0;
	/* TODO: Check some other stuff about the resource */
	props = ggiGAGetProperties(handle_tank);
	/* TODO: Check that we have code to deal with this type/subtype */

	newbuf = calloc(1, sizeof(struct ggiBuf));
	if (newbuf == NULL) goto err0;

	/* This all needs to be cleaned up nicely */
	if (!priv->def_ops.usage) {
	  fname = ggMatchConfig(priv->cfghand, "storage-stubs", NULL);
	  if (fname == NULL) goto err1;
	  ggiExtensionLoadDL(vis, fname, NULL,
			     &(priv->def_ops), "BUFdl_");
	  free(fname);
	}
	priv->def_ops.usage++;

	newbuf->ops = &(priv->def_ops);
	newbuf->res_handle_tank = handle_tank;
	newbuf->props = ggiGAGetProperties(handle_tank);
	newbuf->type = ggiGAGetType(handle_tank);
	newbuf->type &=  GA_RT_SUBTYPE_MASK | GA_RT_TYPE_MASK;
	/* TODO: handle narg/qty or (size_t)*args/tank.buf_snap as per docs */
	newbuf->read =  newbuf->props->sub.tank.read;
	newbuf->write = newbuf->props->sub.tank.write;

	newbuf->w = props->size.area.x; /* TODO: use size.linear for 1d */
	newbuf->h = props->size.area.y;
	newbuf->stride = newbuf->w;     /* TODO: use props->sub.tank.db */
	/* depth is perhaps a bad name. */
	newbuf->depth = GT_SIZE(props->sub.tank.gt);

	switch (newbuf->type) {
	case GA_RT_BUFFER_DONTCARE:

		ggiBufSetTestRule(newbuf, BUF_GT);
		ggiBufSetGCForeground(newbuf, LIBGGI_GC_FGCOLOR(newbuf->vis));
		ggiBufSetGCBackground(newbuf, 0);
		break;

	case GA_RT_BUFFER_RAW:

		ggiBufSetTestRule(newbuf, BUF_GT);
		ggiBufSetGCForeground(newbuf, LIBGGI_GC_FGCOLOR(newbuf->vis));
		ggiBufSetGCBackground(newbuf, 0);
		break;

	case GA_RT_BUFFER_ZBUFFER:

		ggiBufSetTestRule(newbuf, BUF_GT);
		ggiBufSetGCForeground(newbuf, (1 << newbuf->depth) - 1);
		ggiBufSetGCBackground(newbuf, 0);
		break;

	case GA_RT_BUFFER_ABUFFER:

		ggiBufSetTestRule(newbuf, BUF_GT);
		ggiBufSetGCForeground(newbuf, (1 << newbuf->depth) - 1);
		ggiBufSetGCBackground(newbuf, 0);
		break;

	case GA_RT_BUFFER_SBUFFER:
	case GA_RT_BUFFER_TBUFFER:
	case GA_RT_BUFFER_SWATCH:

		ggiBufSetTestRule(newbuf, BUF_GT);
		ggiBufSetGCForeground(newbuf, LIBGGI_GC_FGCOLOR(newbuf->vis));
		ggiBufSetGCBackground(newbuf, 0);
		break;

	default:
		goto err1;
	}	/* switch */

	return(newbuf);

 err1:
	free(newbuf);
 err0:
	printf("_tie returning NULL\n");
	return NULL;
}	/* BUF_Stubs_ggiBufTie */


int BUF_Stubs_ggiBuf_untie(ggi_visual *vis, ggiBuf_t *buf)
{

	BUFDPRINT("Function BUF_Stubs_ggiBuf_untie(ggi_visual *vis,
			ggiBuf_t *buf) called.\n");
	return(0);
}	/* BUF_Stubs_ggiBuf_untie */


int BUF_Stubs_ggiBufStrip(ggi_visual *vis)
{
	bufpriv *priv;
	priv = LIBGGI_BUFEXT(vis);
	
	if (priv->old_opdraw != NULL) {
		if (priv->is_clad)
			/* Restore the visual's drawing primitives. */
			memcpy(vis->opdraw, priv->old_opdraw, 
                               sizeof(struct ggi_visual_opdraw));
		free(priv->old_opdraw);
		priv->is_clad = 0;
	}	/* if */

	return(0);
}	/* BUF_Stubs_ggiBufStrip */


int BUF_Stubs_getapi(ggi_visual_t vis,int num, char *apiname ,char *arguments)
{

	/* We call libggi's getapi function to not break it.
	 */
	LIBGGI_BUFEXT(vis)->getapi(vis, num, apiname, arguments);

	*arguments = '\0';
	switch (num) {
		case 0:
			strcpy(apiname  ,"display-stubs");
			return 0;
		case 1:
			strcpy(apiname ,"generic-stubs");
			return 0;
		case 2:
			strcpy(apiname ,"generic-color");
			return 0;
		case 3:
			sprintf(apiname, "generic-linear-%d",
				GT_SIZE(LIBGGI_MODE(vis)->graphtype));
			return 0;
	}	/* switch */

	return -1;
}	/* BUF_Stubs_getapi */



/* TODO: move this to a better place, perhaps even GGI internal core. */
#define GETAPI_FSTR_GIVE_PIXFMT 1
#define GETAPI_FSTR_ALPHA_USED  2
static void getapi_fstr (ggi_visual *vis, char* str, int flags)
{

	if (flags & GETAPI_FSTR_GIVE_PIXFMT) {
		char alpha_or_pad, *ptr;
		ggi_pixelformat *pixfmt;
		int idx;

		pixfmt = LIBGGI_PIXFMT(vis);
		alpha_or_pad = (flags & GETAPI_FSTR_ALPHA_USED) ? 'a' : 'p';
		idx = pixfmt->depth - 1;
		if (idx > 31) return; /* paranoia never hurts. */
		ptr = str;

		while (1) {
			switch(pixfmt->bitmeaning[idx] & 0x00ffff00) {
			      case GGI_BM_TYPE_COLOR | GGI_BM_SUB_RED:
				*(ptr++) = 'r';
				break;
			      case GGI_BM_TYPE_COLOR | GGI_BM_SUB_GREEN:
				*(ptr++) = 'g';
				break;
			      case GGI_BM_TYPE_COLOR | GGI_BM_SUB_BLUE:
				*(ptr++) = 'b';
				break;
			      case GGI_BM_TYPE_ATTRIB | GGI_BM_SUB_ALPHA:
				*(ptr++) = alpha_or_pad;
				break;
			      default:
				*(ptr++) = 'p';
				break;
			}
			while ((pixfmt->bitmeaning[idx] & 0x00ffff00) ==
			       (pixfmt->bitmeaning[idx - 1] & 0x00ffff00)) {
			  if (idx == 0) break;
			  idx--;
			}
			ptr += sprintf(ptr, "%d", 
				       256-(pixfmt->bitmeaning[idx] & 0xff)
				       );
			idx--;
			if (idx < 0) break;

		}	/* while */
		*ptr = '\0';
	}	/* if */
	else sprintf(str, "%d", GT_SIZE(LIBGGI_GT(vis)));
}	/* getapi_fstr */



int BUF_Stubs_ggiBuf_clad(ggi_visual *vis, int flags, 
			  int numbufs, ggiBuf_t *bufs, ggiBuf_t *res) {

	int err, idx;

	if (flags & BUF_CLAD_VISUAL) {
		bufpriv *priv;
		char fstr[150], zstr[5], astr[5], lstr[200];
		priv = LIBGGI_BUFEXT(vis);
		fstr[0] = zstr[0] = astr[0] = '\0';

		/* Save the current set of primitives. */
		if (priv->old_opdraw == NULL) {
			priv->old_opdraw = 
				calloc(1, sizeof(struct ggi_visual_opdraw));
			if (priv->old_opdraw == NULL) return GGI_EFATAL;
		}	/* if */
		memcpy(priv->old_opdraw, vis->opdraw, sizeof(*vis->opdraw));

		/* kill off the vanilla GGI primitives and put stubs in. */
		err = _ggiOpenDL(vis, "generic-stubs", NULL, NULL);
		if (err) {
			fprintf(stderr,"LibBuf: Can't open generic-stubs\n");
			return GGI_EFATAL;
		} else {
			GGIDPRINT_LIBS("Success in loading generic stubs\n");
		}
		for (idx = 0; idx < numbufs; idx++) {
			if (bufs[idx]->type == GA_RT_BUFFER_ZBUFFER) {
				sprintf(zstr, "-z%d", bufs[idx]->depth);
				LIBGGI_BUFEXT(vis)->zbuf = bufs[idx];
			}
			if (bufs[idx]->type == GA_RT_BUFFER_ABUFFER) {
				if (0 /* TODO:test for alpha in pixel */) {
					getapi_fstr(vis, fstr,
						    GETAPI_FSTR_GIVE_PIXFMT |
						    GETAPI_FSTR_ALPHA_USED);
				}
				else {
					sprintf(astr,"-a%d",bufs[idx]->depth);
					getapi_fstr(vis, fstr,
						    GETAPI_FSTR_GIVE_PIXFMT);
					LIBGGI_BUFEXT(vis)->abuf = bufs[idx];
				}
			}
		}
		if (*fstr == '\0') getapi_fstr(vis, fstr, 0);
		if (*fstr == '\0') return GGI_EFATAL;
		sprintf(lstr, "generic-stubs%s%s", astr, zstr);
		err = _ggiOpenDL(vis, lstr, NULL, NULL);
		if (err) {
			fprintf(stderr,"LibBuf: Can't open %s\n", lstr);
			return GGI_EFATAL;
		} else {
			BUFDPRINT_LIBS("Success in loading %s\n", lstr);
		}
		*lstr = '\0';
		if (GT_SCHEME(LIBGGI_GT(vis)) == GT_TRUECOLOR) {
		  sprintf(lstr, "generic-linear-%s%s%s", fstr, astr, zstr);
		}
		if (*lstr != '\0') {
		  err = _ggiOpenDL(vis, lstr, NULL, NULL);
		  if (err) {
		    BUFDPRINT_LIBS(stderr,"LibBuf: Can't open %s\n", lstr);
		    /* Continue, using stubs */
		    return 0;
		  } else {
		    BUFDPRINT_LIBS("Success in loading %s\n", lstr);
		    return 0;
		  }
		}
		return GGI_EFATAL;
	}
	else {
	  /* TODO: Clad other buffers */
	  return GGI_EFATAL;
	}
	
	return(0);
}



