/*
******************************************************************************

   LibBuf extension API header file.

   Copyright (c) Wed Aug 29 2001 by: 
	Brian S. Julin		bri@tull.umassp.edu

  
   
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
#include <string.h>

#include <ggi/internal/buf.h>
#include <ggi/internal/buf_debug.h>

#include <ggi/gg.h> /* We use LibGG to manage config files */


/* Static variables 
 */
static int 	 _BufLibIsUp       = 0;
static void	*_BufConfigHandle  = NULL;
static char      _Bufconfstub[512] = BUFCONFFILE;
static char     *_Bufconffile      = _Bufconfstub+BUFTAGLEN;

#ifdef BUILD_WIDTH_LIBGALLOC
static ggiGA_resource_list reqdummy = NULL;
#endif

int _bufDebugSync = 0;
uint32 _bufDebugState = 0;



/* Extension ID. Defaulting to -1 should make segfault on abuse more likely...
   This is exported so that sublibs can use it.
 */
EXPORTVAR ggi_extid _BufID = -1;


#define SUBLIB_PREFIX   "BUFdl_"


/* Dummy function which returns -1
   We use this to reset the function pointers */
static int dummyfunc(void)
{
	BUFDPRINT_CORE("dummyfunc() of LibBUF called\n");

	return -1;
}	/* dummyfunc */


/*-* Reset all function pointers to dummyfunc */
static void clearfuncs(Bufpriv *priv)
{
	priv->strip  = (void *) dummyfunc;
	priv->_untie = (void *) dummyfunc;
	priv->_clad  = (void *) dummyfunc;
	priv->tie    = (void *) dummyfunc;

	priv->buf2mem = (void *)dummyfunc;
	priv->mem2buf = (void *)dummyfunc;
	priv->buf2buf = (void *)dummyfunc;
	priv->const2buf = (void *)dummyfunc;
}	/* clearfuncs */


/* This function is called by LibGGI when the API-list changes */
static int changed(ggi_visual_t vis, int whatchanged)
{
	BUFDPRINT_LIBS("changed(%p, 0x%x) of LibBUF called\n",
		vis, whatchanged);

	switch (whatchanged) {
	case GGI_CHG_APILIST: {
		int i;
		const char *fname;
		ggi_dlhandle *lib;
		char api[GGI_MAX_APILEN], args[GGI_MAX_APILEN];

		clearfuncs(LIBGGI_BUFEXT(vis));

		for(i=0; ggiGetAPI(vis, i, api, args) == 0; i++) {
			strcat(api,"-buf");
			fname = ggMatchConfig(_BufConfigHandle, api, NULL);
			if (fname == NULL) {
				/* No special implementation for this sublib */
				continue;
			}	/* if */
			lib = ggiExtensionLoadDL(vis, fname, args, NULL, 
						 SUBLIB_PREFIX);
		}	/* for */
	}
	break;
	}	/* switch */
                                
	return 0;
}	/* changed */



/* Initialize the extension
 */
int ggiBufInit(void)
{
	int err;
	char *str;

	_BufLibIsUp++;
	if (_BufLibIsUp > 1) return 0; /* Initialize only at first call. */

	str = getenv("BUF_DEBUG");
	if (str != NULL) {
		_bufDebugState = atoi(str);
		BUFDPRINT_CORE("Debugging=%d\n", _bufDebugState);
	}	/* if */

	str = getenv("BUF_DEBUGSYNC");
	if (str != NULL) {
		_bufDebugSync = 1;
	}	/* if */

	err = ggLoadConfig(_Bufconffile, &_BufConfigHandle);
	if (err != GGI_OK) {
		fprintf(stderr,"LibBuf: couldn't open %s\n",
			_Bufconffile);
		_BufLibIsUp--;
		return err;
	}	/* if */

	_BufID = ggiExtensionRegister("BUF", sizeof(Bufpriv), changed);

	if (_BufID < 0) {
		fprintf(stderr,
			"LibBuf: failed to register as extension.\n");
		_BufLibIsUp--;
		ggFreeConfig(_BufConfigHandle);
		return _BufID;
	}	/* if */


#ifdef BUILD_WIDTH_LIBGALLOC
	ggiGAInit();
#endif

	return 0;
}	/* ggiBufInit */


/* Deinitialize the extension
 */
int ggiBufExit(void)
{
	int rc;
    
	if (!_BufLibIsUp) return -1;

	if (_BufLibIsUp > 1) {
		/* Exit only at last call */
		_BufLibIsUp--;
		return 0;
	}	/* if */
	
	rc = ggiExtensionUnregister(_BufID);
	ggFreeConfig(_BufConfigHandle);

	_BufLibIsUp = 0;

#ifdef BUILD_WIDTH_LIBGALLOC
	ggiGAExit();
#endif

	return rc;
}	/* ggiBufExit */


/* Attach the extension to a visual
 */
#ifdef BUILD_WIDTH_LIBGALLOC
int ggiBufAttach(ggi_visual_t vis, ggiGA_resource_list *reqlist)
#else
int ggiBufAttach(ggi_visual_t vis)
#endif
{
	int rc;

	BUFDPRINT_CORE("ggiBufAttach(%p) called\n", vis);

	rc = ggiExtensionAttach(vis, _BufID);
	if (rc < 0) {
		/* error occured */
		goto err0;
	}	/* if */

	if (rc == 0) {
#ifdef BUILD_WIDTH_LIBGALLOC
		rc = ggiGAAttach(vis);
		if (rc < 0) {
			goto err1;
		}	/* if */
#endif
		rc = 0;


		/* We are actually creating the primary instance. */
		memset(LIBGGI_BUFEXT(vis), 0, sizeof(bufpriv));
		LIBGGI_BUFEXT(vis)->priv = NULL;

		/*-* Apply initial values */
		LIBGGI_BUFEXT(vis)->is_clad = 0;
		LIBGGI_BUFEXT(vis)->old_opdraw = NULL;
		LIBGGI_BUFEXT(vis)->abuf = NULL;
		LIBGGI_BUFEXT(vis)->zbuf = NULL;


#ifdef BUILD_WIDTH_LIBGALLOC
		if (reqlist == NULL) {
			LIBGGI_BUFEXT(vis)->reqlist = &reqdummy;
		} else {
			LIBGGI_BUFEXT(vis)->reqlist = reqlist;
		}	/* if */
#endif
		/* Now fake an "API change" so the right libs get loaded */
		changed(vis, GGI_CHG_APILIST);
	}	/* if */

	return rc;

#ifdef BUILD_WIDTH_LIBGALLOC
err1:
	ggiExtensionDetach(vis, _bufID);
#endif
err0:
	return rc;
}	/* ggiBufAttach */


/* Detach the extension from a visual
 */
int ggiBufDetach(ggi_visual_t vis)
{
	int rc;

#ifdef BUILD_WIDTH_LIBGALLOC
	ggiGA_resource_list list = NULL;
	ggiGA_resource_handle current = NULL;
	ggiGA_resource_handle next = NULL;
#endif

	int type;

	bufpriv *priv = NULL;



	priv = LIBGGI_BUFEXT(vis)->priv;


	BUFDPRINT_CORE("ggiBufDetach(%p) called\n", vis);

	rc = ggiExtensionDetach(vis, _bufID);
	if (rc != 0) return rc;


	if (priv->old_opdraw != NULL) {
		if (priv->is_clad) {
		/* Restore the visual's drawing primitives. */
			memcpy(vis->opdraw, priv->old_opdraw, 
			       sizeof(struct ggi_visual_opdraw));
		}	/* if */

		free(priv->old_opdraw);
	}	/* if */

#ifdef BUILD_WIDTH_LIBGALLOC
	rc = ggiGAGet(vis, &list);
	LIB_ASSERT(rc == GALLOC_OK);

	current = list;
	while (current != NULL) {
		if (ggiGAGetVisual(current) != vis) {
			current = ggiGAGetNext(current);
			continue;
		}	/* if */


		next = ggiGAGetNext(current);

		/* Release all BUFFERs here */
		type = (ggiGAGetType(current) & GA_RT_TYPE_MASK);
		if (type == GA_RT_BUFFER) {
			rc = ggiGARelease(vis, &list, &current);
			LIB_ASSERT(rc == GALLOC_OK);
		}	/* if */

		current = next;
	}	 /* while */

	rc = ggiGAEmptyList(&list);
	LIB_ASSERT(rc == GALLOC_OK);
#endif


	if (priv != NULL) {
		free(priv);
	}	/* if */

#ifdef BUILD_WIDTH_LIBGALLOC
	ggiGADetach(vis);
#endif

	return rc;
}	/* ggiBufDetach */


/* This should be included by exactly _one_ file in each extension library. */
#include <ggi/internal/ggilibinit.h>
