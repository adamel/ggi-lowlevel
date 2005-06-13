/* $Id: bufalpha.c,v 1.5 2004/09/18 12:25:03 cegger Exp $
******************************************************************************

   Demo of the LibBuf extension.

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

#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <ggi/gg.h>
#include <ggi/ggi.h>
#include <ggi/galloc.h>
#include <ggi/buf.h>


#include "testtime.inc"

/* Global varialbes
 */
ggiGA_resource_list reqlist;
ggi_mode mode;



static void drawsquares(ggi_visual_t vis, ggiBuf_t a, 
		int x, int y, int w, int h,
		const char *title)
{
	ggi_color c;

	ggiBufSetGCForeground(a, 128);
	ggiBufSetGCBackground(a, 64);

	c.r = c.g = c.b = 65535;
	ggiSetGCForeground(vis, ggiMapColor(vis, &c));
	ggiDrawBox(vis, x + w/8, y, 6*w/8, 3*h/8);
	ggiFlush(vis);
  
	c.b = 0; c.r = 0;
	ggiSetGCForeground(vis, ggiMapColor(vis, &c));
	ggiDrawBox(vis, x, y + h/8, 3*w/8, 6*h/8);
	ggiFlush(vis);

	c.b = 65535; c.g = 0;
	ggiSetGCForeground(vis, ggiMapColor(vis, &c));
	ggiDrawBox(vis, x + 5*w/8, y + h/8, 3*w/8, 6*h/8);
	ggiFlush(vis);
  
	c.r = 65535; c.b = 0;
	ggiSetGCForeground(vis, ggiMapColor(vis, &c));
	ggiDrawBox(vis, x + w/8, y + 5*h/8, 6*w/8, 3*h/8);
	ggiFlush(vis);

	c.r = c.g = c.b = 65535;
	ggiSetGCForeground(vis, ggiMapColor(vis, &c));
	c.r = c.g = c.b = 0;
	ggiSetGCBackground(vis, ggiMapColor(vis, &c));
	ggiBufSetGCForeground(a, 255);
	ggiBufSetGCBackground(a, 255);
	ggiBufSetGCFlags(a, 0);
	ggiPuts(vis, x, y + 3*h/8, title);
}	/* drawsquares */


static void copybox(ggi_visual_t vis, ggiBuf_t a)
{
	int i;
	int sx_5, sy_5;
	int count;
	ggi_flags saveflags;

	sx_5 = mode.visible.x / 5;
	sy_5 = mode.visible.y / 5;

	/* Turn on synchronous mode to make drawing visible
	 * An alternative would be calling ggiFlush() after each
	 * ggiCopyBox() call.
	 */
	saveflags = ggiGetFlags(vis);
	ggiRemoveFlags(vis, GGIFLAG_ASYNC);

	ggiBufSetGCForeground(a, 192);
	ggiBufSetGCBackground(a, 96);
#if 0	/* Leaving the current alpha buffer untouched gives interesting effects */
	ggiBufClearBuffer(a);
#endif
	ggiBufSetGCFlags(a, BUF_PUTGET | BUF_BLEND_OVER);

#define RUNTIME	30

	count = 0;
	TestStart();
	while (TestTime() < RUNTIME) {
		ggiBufSetGCForeground(a, 192);
		ggiBufSetGCBackground(a, 96);
		for (i=0; (i < sy_5) && (TestTime() < RUNTIME); i++) {
			ggiCopyBox(vis, /* from */ sx_5*2, sy_5*2, sx_5*2, sy_5*2,
					/* to */ sx_5*2, sy_5*2 - 1);
			if (ggiKbhit(vis)) {
				count += i;
				goto copybox_end;
			}
		}
		count += i;
		if (TestTime() >= RUNTIME) break;

		ggiBufSetGCForeground(a, 128);
		ggiBufSetGCBackground(a, 64);
		for (i=0; (i < sx_5) && (TestTime() < RUNTIME); i++) {
			ggiCopyBox(vis, /* from */ sx_5, sy_5, sx_5*2, sy_5*2,
					/* to */ sx_5 - 1, sy_5);
			if (ggiKbhit(vis)) {
				count += i;
				goto copybox_end;
			}
		}
		count += i;
		if (TestTime() >= RUNTIME) break;

		ggiBufSetGCForeground(a, 0);
		ggiBufSetGCBackground(a, 128);
		for (i=0; (i < sx_5) && (TestTime() < RUNTIME); i++) {
			ggiCopyBox(vis, /* from */ 10, sy_5*2, sx_5*2, sy_5*2,
					/* to */ 11, sy_5*2);
			if (ggiKbhit(vis)) {
				count += i;
				goto copybox_end;
			}
		}
		count += i;
		if (TestTime() >= RUNTIME) break;

		ggiBufSetGCForeground(a, 255);
		ggiBufSetGCBackground(a, 0);
		for (i=0; (i < sy_5) && (TestTime() < RUNTIME); i++) {
			ggiCopyBox(vis, /* from */ sx_5, 0, sx_5*2, sy_5*2,
					/* to */ sx_5, 1);
			if (ggiKbhit(vis)) {
				count += i;
				goto copybox_end;
			}
		}
		count += i;
	}

#undef RUNTIME

  copybox_end:
	printf("CopyBox(): %d boxes\n", count);

	/* Restore flags */
	ggiSetFlags(vis, saveflags);

	return;
}	/* copybox */


static void do_a8_demo(ggi_visual_t vis)
{
	ggiBuf_t a;
	enum ggiBuf_flags postdiv;
	int i, j;

	a = ggiBufCreateAlpha(vis, NULL, GA_STORAGE_SWAP, 
			      GT_CONSTRUCT(8, GT_GREYSCALE, 8), 
			      BUF_BLENDTYPE_MASK | BUF_BLEND_POSTDIV | 
			      (BUF_BLENDTYPE_MASK << BUF_ALTBLEND_SHIFT) |
			      (BUF_BLEND_POSTDIV << BUF_ALTBLEND_SHIFT));
	if (a == NULL) {
		fprintf(stderr, "Could not create Alpha buffer,"
			"skipping Alpha tests.\n");
		return;
	}	/* if */

	ggiBufCladVis(vis, 1, &a);

	ggiBufSetGCForeground(a, 0);
	ggiBufSetGCBackground(a, 0);
	ggiBufClearBuffer(a);

	postdiv = BUF_BLEND_POSTDIV;

	ggiBufSetGCForeground(a, 255);
	ggiBufSetGCFlags(a, 0);
	for (i = 0; i < mode.visible.x; i++) {
		ggi_color c;

		c.r = c.g = c.b = i % 10 * 6553;
		ggiSetGCForeground(vis, ggiMapColor(vis, &c));
		ggiDrawVLine(vis, i, 0, mode.visible.y);
	}	/* for */

	for (i = 0; i < mode.visible.y; i++) {
		if (i % 9) {
			ggiBufConst2Buf(a, 0, (size_t)(i), 0,
					(size_t)(((i % 9) << 5) - 1),
					(size_t)(mode.visible.x), (size_t)(1));
		} else {
			ggiBufConst2Buf(a, 0, (size_t)(i), 0, 0,
					(size_t)(mode.visible.x), (size_t)(1));
		}	/* if */
	}	/* for */


#define drawblendsquares(blend, title) 				\
	  ggiBufSetGCFlags(a, blend | postdiv);			\
	  drawsquares(vis, a, (i * mode.visible.x)/11,		\
		      (j * mode.visible.y)/11,			\
		      mode.visible.x/12, mode.visible.y/13, title);

	i = 1; j = 0;

	drawblendsquares(BUF_BLEND_OVER,    " OVER  ");		i++;
	drawblendsquares(BUF_BLEND_UNDER,   " UNDER ");		i++;
	drawblendsquares(BUF_BLEND_XOR,     "  XOR  ");	        i++;
	drawblendsquares(BUF_BLEND_PLUS,    " PLUS  ");		i++;
	drawblendsquares(BUF_BLEND_SRC_IN,  "SRC_IN ");	        i++;
	drawblendsquares(BUF_BLEND_DST_IN,  "DST_IN ");		i++;
	drawblendsquares(BUF_BLEND_SRC_OUT, "SRC_OUT");	        i++;
	drawblendsquares(BUF_BLEND_DST_OUT, "DST_OUT");	        i++;
	drawblendsquares(BUF_BLEND_TOP,     "  TOP  ");		i++;
	drawblendsquares(BUF_BLEND_BOTTOM,  "BOTTOM ");		i++;

	i = 0; j = 1;

#undef drawblendsquares
#define drawblendsquares(blend, title)				\
	  ggiBufSetGCFlags(a, ((blend | postdiv)		\
		      << BUF_ALTBLEND_SHIFT) | BUF_BLEND_ALT);	\
	  drawsquares(vis, a, (i * mode.visible.x)/11,		\
		      (j * mode.visible.y)/11,			\
		      mode.visible.x/12, mode.visible.y/13, title);

	drawblendsquares(BUF_BLEND_OVER,    " OVER  ");		j++;
	drawblendsquares(BUF_BLEND_UNDER,   " UNDER ");		j++;
	drawblendsquares(BUF_BLEND_XOR,     "  XOR  ");	        j++;
	drawblendsquares(BUF_BLEND_PLUS,    " PLUS  ");		j++;
	drawblendsquares(BUF_BLEND_SRC_IN,  "SRC_IN ");	        j++;
	drawblendsquares(BUF_BLEND_DST_IN,  "DST_IN ");		j++;
	drawblendsquares(BUF_BLEND_SRC_OUT, "SRC_OUT");	        j++;
	drawblendsquares(BUF_BLEND_DST_OUT, "DST_OUT");	        j++;
	drawblendsquares(BUF_BLEND_TOP,     "  TOP  ");		j++;
	drawblendsquares(BUF_BLEND_BOTTOM,  "BOTTOM ");		j++;

#undef drawblendsquares
#define drawblendsquares(blend1, blend2)			\
	  ggiBufSetGCFlags(a, ((blend2 | postdiv)		\
                                      << BUF_ALTBLEND_SHIFT)	\
			  | blend1 | postdiv | BUF_BLEND_ALT);	\
	  drawsquares(vis, a, (i * mode.visible.x)/11,		\
		      (j * mode.visible.y)/11,			\
		      mode.visible.x/12, mode.visible.y/12, "");

#define drawcolumn(blend1) \
	j = 1;			\
	drawblendsquares(blend1, BUF_BLEND_OVER);		j++;\
	drawblendsquares(blend1, BUF_BLEND_UNDER);		j++;\
	drawblendsquares(blend1, BUF_BLEND_XOR);		j++;\
	drawblendsquares(blend1, BUF_BLEND_PLUS);		j++;\
	drawblendsquares(blend1, BUF_BLEND_SRC_IN);		j++;\
	drawblendsquares(blend1, BUF_BLEND_DST_IN);		j++;\
	drawblendsquares(blend1, BUF_BLEND_SRC_OUT);		j++;\
	drawblendsquares(blend1, BUF_BLEND_DST_OUT);		j++;\
	drawblendsquares(blend1, BUF_BLEND_TOP);		j++;\
	drawblendsquares(blend1, BUF_BLEND_BOTTOM);		j++;

	i = 1;
	drawcolumn(BUF_BLEND_OVER);		i++;
	drawcolumn(BUF_BLEND_UNDER);		i++;
	drawcolumn(BUF_BLEND_XOR);		i++;
	drawcolumn(BUF_BLEND_PLUS);		i++;
	drawcolumn(BUF_BLEND_SRC_IN);		i++;
	drawcolumn(BUF_BLEND_DST_IN);		i++;
	drawcolumn(BUF_BLEND_SRC_OUT);		i++;
	drawcolumn(BUF_BLEND_DST_OUT);		i++;
	drawcolumn(BUF_BLEND_TOP);		i++;
	drawcolumn(BUF_BLEND_BOTTOM);		i++;


	copybox(vis, a);

	/* Wait for any keypress. 
	 * This is a blocking call which returns a 16 bit wide unicode
	 * character
	 */
	(void) ggiGetc(vis);

}	/* do_a8_demo */


static void do_demo(ggi_visual_t vis)
{
	do_a8_demo(vis);
}	/* do_demo */



int main(void)
{
	ggi_visual_t vis;


	reqlist = NULL; /* Needed for Create* functions */

	/* Initialize LibGGI */
	if (ggiInit() != 0) {
		fprintf(stderr, "Unable to initialize LibGGI\n");
		exit(1);
	}	/* if */

	/* Initialize LibBuf extension */
	if (ggiBufInit() != 0) {
		ggiPanic("Unable to initialize LibBuf extension\n");
	}	/* if */

	/* Open the default visual */
	if ((vis = ggiOpen(NULL)) == NULL) {
		ggiPanic("Unable to open default visual\n");
	}	/* if */

	/* Turn on asynchronous mode (which should always be used) */
	ggiSetFlags(vis, GGIFLAG_ASYNC);

	/* Set the default mode */
	if (ggiSetSimpleMode(vis, GGI_AUTO, GGI_AUTO, GGI_AUTO, GT_AUTO) < 0) {
		ggiPanic("Unable to set default mode\n");
	}	/* if */

	ggiGetMode(vis, &mode);

	/* Attach the LibBuf extension to the visual */
	if (ggiBufAttach(vis, &reqlist) < 0) {
		ggiPanic("Unable to attach LibBuf extension to visual\n");
	}	/* if */

	do_demo(vis);

	/* Detach the LibBuf extension from visual */
	ggiBufDetach(vis);

	/* Close visual */
	ggiClose(vis);

	/* Deinitialize LibBuf extension */
	ggiBufExit();

	/* Deinitialize LibGGI */
	ggiExit();

	return 0;
}	/* main */


#if 0
	/* Code fragment For eyeball consistancy testing */
	ggiBufConst2Buf(z, x, y, 0, bgval, w, h);
	c.r = 0; c.b = 0; c.g = 0;
	ggiSetGCForeground(vis, ggiMapColor(vis, &c));
	ggiBufSetGCForeground(z, bgval);
	ggiDrawBox(vis, x, y, w, h);

	for (i = 0; i < w; i++) {
		ggiBufConst2Buf(z,i,y,0, i % 8, 1, h);
	}	/* for */
	c.r = 0; c.b = 0; c.g = 65535;
	ggiSetGCForeground(vis, ggiMapColor(vis, &c));
	for (i = 0; i < h; i++) {
		ggiBufSetGCForeground(z, i % 8);
		ggiDrawHLine(vis, 0, i, 64 - i / 16);
	}	/* for */
	ggiFlush(vis);

	(void) ggiGetc(vis);
#endif




