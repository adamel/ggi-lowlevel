/*
******************************************************************************

   Demo of the BLT extension.

   Authors:	2001 Christoph Egger	[Christoph_Egger@t-online.de]
  
   This code is placed in the public domain and may be used freely for any
   purpose.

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
#include <time.h>

#include <ggi/ggi.h>
#include <ggi/blt.h>


static int do_demo(ggi_visual_t vis)
{
	int rc;
	ggi_color col;
	ggi_mode *mode = NULL;
	int width, height;
	int inc, temp;
	ggiBlt_t bob;
	char *pr;


	struct ggiGA_ResourceProperties props;

	ggiGA_resource_list reqlist = NULL;
	ggiGA_resource_list reslist = NULL;
	ggiGA_resource_handle frame_handle = NULL;
	ggiGA_resource_handle bob_handle = NULL;


	ggiGAClearProperties(&props);

	printf("call ggiGAAddSimpleMode...");
	rc = ggiGAAddSimpleMode(vis, &reqlist, GGI_AUTO, GGI_AUTO,
			GGI_AUTO, GT_AUTO, &frame_handle);
	printf("done -- rc: %i\n", rc);


	props.size.area.x = 50;
	props.size.area.y = 50;
	props.sub.tank.gt = GT_AUTO;

	printf("call ggiBltAddBob...");
	rc = ggiBltAddBob(&reqlist, &props, &bob_handle);
	printf("done -- rc: %i\n", rc);


	printf("reqlist..... (before ggiGACheck)\n");
	ggiGAanprintf(vis, reqlist, 1024, NULL, &pr);
	printf("%s\n", pr);
	free(pr);


#if 0
	rc = ggiGACheck(vis, reqlist, &reqlist);
#else
	rc = ggiGACheck(vis, reqlist, NULL);
#endif
	if (rc != GALLOC_OK) {
		printf("check failed: %i!\n", rc);
		return -1;
	}	/* if */

	printf("reqlist..... (after ggiGACheck)\n");
	ggiGAanprintf(vis, reqlist, 1024, NULL, &pr);
	printf("%s", pr);
	free(pr);

	rc = ggiGASet(vis, reqlist, &reslist);
	if (rc != GALLOC_OK) {
		printf("set failed: %i!\n", rc);
		return -1;
	}	/* if */


	printf("reqlist.....\n");
	ggiGAanprintf(vis, reqlist, 1024, NULL, &pr);
	printf("%s", pr);
	free(pr);

	printf("reslist.....\n");
	ggiGAanprintf(vis, reslist, 1024, NULL, &pr);
	printf("%s", pr);
	free(pr);


	bob_handle = ggiGAHandle(reslist, reqlist, bob_handle);
	frame_handle = ggiGAHandle(reslist, reqlist, frame_handle);

	printf("call ggiBltTie...");
	bob = ggiBltTie(bob_handle);
	if (!bob) {
		printf("failed!\n");
		return -1;
	}	/* if */
	printf("passed!\n");

	ggiBltSetCoordBase(bob, GA_COORD_BASE_PIXELS);


	/* Set foreground color to white */
	col.r = 0xffff;
	col.g = 0xffff;
	col.b = 0xffff;
	ggiSetGCForeground(vis, ggiMapColor(vis, &col));

	/* Check what mode we actually got */
	mode = ggiGAGetGGIMode(frame_handle);

	width = mode->visible.x;
	height = mode->visible.y;

	/* Draw a bunch of lines... */
	inc = height / 66;
	for (temp = 0; temp <= (height-inc); temp += inc) {
		ggiDrawLine(vis, 0, temp, width-1, height-temp);
	}	/* for */

	/* ...and flush the screen */
	ggiPuts(vis,0,0,"Enter to draw, Space to toggle stretching, Esc to quit.");
	ggiFlush(vis);


	/* Set up the random number generator. */
	srandom(time(NULL));

	printf("call ggiBltSetImage...");
	rc = ggiBltSetImage(bob, vis, 50,50, NULL);
	if (rc != GALLOC_OK) {
		printf("failed\n");
	}	/* if */
	printf("passed!\n");

	for (;;) {
		int dx, dy;
		int stretch_width,stretch_height;
		static int stretch = 0;

		ggi_event ev;
		struct timeval timeout={0,1000};

		ggiEventPoll(vis, emAll, &timeout);
		usleep(timeout.tv_usec);

		while (ggiEventsQueued(vis, emAll)) {
			ggiEventRead(vis, &ev, emAll);

			switch(ev.any.type) {
			case evKeyPress:
			case evKeyRepeat:

				switch(ev.key.sym) {
				case GIIUC_Space:
					stretch ^= 1;
					break;

				case GIIK_Enter:
					dx = random() % width;
					dy = random() % height;

					stretch_width = random() % (width/2);
					stretch_height = random() % (height/2);
					if (stretch) {
						ggiBltBlit2Vis(bob,
							dx, dy,
							stretch_width,
							stretch_height,
							ROP_NOP);
					} else {
						ggiBltBlit2Vis(bob,
							dx, dy, 0,0,
							ROP_NOP);
					}	/* if */
					break;

				case GIIUC_Escape:
					goto cleanup;

				}	/* switch */
			}	/* switch */	
		}	/* while */

		ggiFlush(vis);
	}	/* for */

cleanup:

	printf("%s:%i: Check-Point C\n",
			__FILE__,__LINE__);

	printf("call ggiBltUntie...");
	rc = ggiBltUntie(&bob);
	printf("ret-value: %i\n", rc);

	printf("%s:%i: Check-Point D\n",
			__FILE__,__LINE__);

#if 1
	rc = ggiGAReleaseList(vis, &reqlist);
	printf("ret-value from ggiGAReleaseList: %i\n", rc);
	printf("reqlist.....\n");
	ggiGAanprintf(vis, reqlist, 1024, NULL, &pr);
	printf("%s", pr);
	free(pr);

	printf("Final current resource list.....\n");
	ggiGAEmptyList(&reqlist);
	ggiGAGet(vis, &reqlist);
	ggiGAanprintf(vis, reqlist, 1024, NULL, &pr);
	printf("%s", pr);
	free(pr);
#else

	rc = ggiGAReleaseList(vis, &reslist);
	printf("ret-value from ggiGAReleaseList: %i\n", rc);
	printf("reslist.....\n");
	ggiGAanprintf(vis, reslist, 1024, NULL, &pr);
	printf("%s", pr);
	free(pr);

	printf("Final current resource list.....\n");
	ggiGAEmptyList(&reslist);
	ggiGAGet(vis, &reslist);
	ggiGAanprintf(vis, reslist, 1024, NULL, &pr);
	printf("%s", pr);
	free(pr);
#endif

	ggiGAEmptyList(&reqlist);
	ggiGAEmptyList(&reslist);

	printf("%s:%i: Check-Point E\n",
			__FILE__,__LINE__);

	return 0;
}	/* do_demo */



int main(void)
{
	ggi_visual_t vis;

	/* Initialize LibGGI */
	if (ggiInit() != 0) {
		fprintf(stderr, "Unable to initialize LibGGI\n");
		exit(1);
	}
	
	/* Initialize BLT extension */
	if (ggiBltInit() != 0) {
		ggiPanic("Unable to initialize LibBLT extension\n");
	}

	/* Open the default visual */
	if ((vis = ggiOpen(NULL)) == NULL) {
		ggiPanic("Unable to open default visual\n");
	}
	
	/* Turn on asynchronous mode (which should always be used) */
	ggiSetFlags(vis, GGIFLAG_ASYNC);
	

	/* Attach the BLT extension to the visual */
	if (ggiBltAttach(vis, NULL) < 0) {
		ggiPanic("Unable to attach BLT extension to visual\n");
	}


	/* Try the API functions */
	do_demo(vis);


	/* Detach extension from visual */
	ggiBltDetach(vis);


	/* It seems to me that there is an endless loop in ggiClose()
	 */

	/* Close visual */
	ggiClose(vis);

	/* Deinitialize BLT extension */
	ggiBltExit();

	/* Deinitialize LibGGI */
	ggiExit();

	return 0;
}
