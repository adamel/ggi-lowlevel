/* $Id: bufz.c,v 1.4 2004/09/18 12:25:03 cegger Exp $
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


static void drawthings (ggi_visual_t vis, ggiBuf_t z,
		 int x, int y, int w, int h, ggi_bufval bgval, double phase,
		 const char *title)
{
	int i;
	ggi_color c;
	enum ggiBuf_flags tmp;

	c.r = 0; c.b = 0; c.g = 0;
	ggiSetGCForeground(vis, ggiMapColor(vis, &c));
	ggiBufSetGCForeground(z, bgval);
	ggiBufGetGCFlags(z, &tmp);
	ggiBufSetGCFlags(z, 0); /* Turn off Z clip */
	ggiDrawBox(vis, x, y, w, h);
	ggiBufSetGCFlags(z, tmp);

#define numobjs 25
	for (i = 0; i < numobjs; i++) {
		double sini, cosi;
		int bw, bh;

		sini = sin(3.14159265 * 2 * 
			(double)((i + numobjs/3) % numobjs)/numobjs); 
		c.r = (int)(65535 + 65535 * sini)/2;
		sini = sin(3.14159265 * 2 * 
			(double)((i + 2 * numobjs/3) % numobjs)/numobjs); 
		c.g = (int)(65535 + 65535 * sini)/2;
		sini = sin(3.14159265 * 2 * (double)i/numobjs); 
		c.b = (int)(65535 + 65535 * sini)/2;

		sini = sin(phase + 3.14159265 * 2 * (double)i/numobjs); 
		cosi = cos(phase + 3.14159265 * 2 * (double)i/numobjs);

		bw = w / 10 - sini * w / 100;
		bh = h / 10 - sini * h / 100;
		ggiSetGCForeground(vis, ggiMapColor(vis, &c));
		ggiBufSetGCForeground(z, (ggi_bufval)(127 + 127 * sini));
		ggiDrawBox(vis, 
			(int)floor(x + w/2 + w * sini/6) - bw/2, 
			(int)floor(y + h/2 + h * cosi/3) - bh/2,
			bw, bh);
	}	/* for */

	for (i = 0; i < numobjs; i++) {
		double sini, cosi;
		int bw, bh;

		sini = sin(3.14159265 * 2 * 
			(double)((i + numobjs/3) % numobjs)/numobjs); 
		c.r = (int)(65535 + 65535 * sini)/2;
		sini = sin(3.14159265 * 2 * 
			(double)((i + 2 * numobjs/3) % numobjs)/numobjs); 
		c.g = (int)(65535 + 65535 * sini)/2;
		sini = sin(3.14159265 * 2 * (double)i/numobjs); 
		c.b = (int)(65535 + 65535 * sini)/2;

		ggiSetGCForeground(vis, ggiMapColor(vis, &c));
		ggiBufSetGCForeground(z, (ggi_bufval)(127 - 127 * sini));

		sini = sin(phase + 3.14159265 * 2 * (double)i/numobjs); 
		cosi = cos(phase + 3.14159265 * 2 * (double)i/numobjs);

		bw = i * w / numobjs;
		bh = i * h / numobjs;
		ggiDrawHLine(vis, (w - bw) / 2, (h - h * i / numobjs) / 2, bw);
		ggiDrawHLine(vis, (w - bw) / 2, (h + h * i / numobjs) / 2, bw);
		ggiDrawVLine(vis, (w - w * i / numobjs) / 2, (h - bh) / 2, bh);
		ggiDrawVLine(vis, (w + w * i / numobjs) / 2, (h - bh) / 2, bh);
	}	/* for */
}	/* drawthings */


ggiGA_resource_list reqlist;
ggi_mode mode;


static void do_z8_demo(ggi_visual_t vis)
{
	double phase;
	ggiBuf_t z;

	z = ggiBufCreateZ(vis, NULL, GA_STORAGE_SWAP,
			      GT_CONSTRUCT(8, GT_GREYSCALE, 8), BUF_CMP_LTE);
	if (z == NULL) {
		fprintf(stderr, "Could not create Z buffer,"
			"skipping Z tests.\n");
		return;
	}	/* if */

	ggiBufCladVis(vis, 1, &z);

	phase = 0.0;
	while (1) {
		ggiBufSetGCBackground(z, 255);
		ggiBufClearBuffer(z);
		ggiBufSetGCFlags(z, BUF_CMP_LTE);
		drawthings (vis, z, 0, 0, mode.visible.x, 
			    mode.visible.y, 255, phase, ""); 
		ggiFlush(vis);
		phase += 0.01;
		if (ggiKbhit(vis)) break;
		if (phase > 3.1415) break;
		ggUSleep(100000);
	}	/* while */

	(void) ggiGetc(vis);

	ggiBufStrip(vis);

}	/* do_z8_demo */


static void do_demo(ggi_visual_t vis)
{
	do_z8_demo(vis);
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




