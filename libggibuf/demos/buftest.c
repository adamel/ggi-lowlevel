/*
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

#include <stdio.h>
#include <stdlib.h>

#include <ggi/ggi.h>
#include <ggi/galloc.h>
#include <ggi/buf.h>

int main(void)
{
	ggiGA_resource_list reqlist;
	ggi_visual_t vis;
	ggiBuf_t z, a, bufbunch[2];
	ggi_color c;

	reqlist = NULL; /* Needed for Create* functions */

	/* Initialize LibGGI */
	if (ggiInit() != 0) {
		fprintf(stderr, "Unable to initialize LibGGI\n");
		exit(1);
	}
	
	/* Initialize LibBuf extension */
	if (ggiBufInit() != 0) {
		ggiPanic("Unable to initialize LibBuf extension\n");
	}

	/* Open the default visual */
	if ((vis = ggiOpen(NULL)) == NULL) {
		ggiPanic("Unable to open default visual\n");
	}
	
	/* Turn on asynchronous mode (which should always be used) */
	ggiSetFlags(vis, GGIFLAG_ASYNC);
	
	/* Set the default mode */
	if (ggiSetSimpleMode(vis, GGI_AUTO, GGI_AUTO, GGI_AUTO, GT_AUTO) < 0) {
		ggiPanic("Unable to set default mode\n");
	}
	
	/* Attach the LibBuf extension to the visual */
	if (ggiBufAttach(vis, &reqlist) < 0) {
		ggiPanic("Unable to attach LibBuf extension to visual\n");
	}

	/* Try the API functions */
	a = ggiBufCreateAlpha(vis, NULL /* */,
				0 /* LibGAlloc related */,
				8, 1);

	z = ggiBufCreateZ(vis, NULL /* */,
				0 /* LibGAlloc related */,
				8, 1);

	bufbunch[0] = z;
	bufbunch[1] = a;
	ggiBufCladVis(vis, 2, bufbunch);

	c.r = c.g = c.b = 65535;
	ggiSetGCForeground(vis, ggiMapColor(vis, &c));
	ggiBufSetGCForeground(z, 128);
	ggiBufSetGCForeground(a, 128);
	ggiDrawBox(vis, 40, 10, 50, 50);
	ggiFlush(vis);

	sleep(3);

	c.b = 0;
	ggiSetGCForeground(vis, ggiMapColor(vis, &c));
	ggiBufSetGCForeground(z, 20);
	ggiBufSetGCForeground(a, 75);
	ggiDrawBox(vis, 10, 20, 50, 50);
	ggiFlush(vis);

	sleep(3);	

	ggiSetGCForeground(vis, ggiMapColor(vis, &c));
	ggiBufSetGCForeground(z, 200);
	ggiDrawBox(vis, 60, 20, 50, 50);
	ggiFlush(vis);

	sleep(3);	

	c.r = c.g = 0;
	ggiSetGCForeground(vis, ggiMapColor(vis, &c));
	ggiBufSetGCForeground(z, 199);
	ggiBufSetGCForeground(a, 10);
	ggiDrawBox(vis, 40, 40, 50, 50);
	ggiFlush(vis);

	sleep(3);	

	/* Detach the LibBuf extension from visual */
	ggiBufDetach(vis);

	/* Close visual */
	ggiClose(vis);

	/* Deinitialize LibBuf extension */
	ggiBufExit();

	/* Deinitialize LibGGI */
	ggiExit();

	return 0;
}
