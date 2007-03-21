/* $Id: ggimisctest.c,v 1.11 2005/07/30 12:48:48 cegger Exp $
******************************************************************************

   Demo of the LibGGIMisc extension.

   Copyright (c) 2001 Brian S. Julin		bri@calyx.com
   Copyright (C) 1998 Andreas Beck              becka@ggi-project.org
   Copyright (C) 1997 Uwe Maurer                uwe_maurer@t-online.de
   
   Permission is hereby granted, free of charge, to any person obtaining a
   copy of this software and associated documentation files (the "Software"),
   to deal in the Software without restriction, including without limitation
   the rights to use, copy, modify, merge, publish, distribute, sublicense,
   and/or sell copies of the Software, and to permit persons to whom the
   Software is furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.

   The above copyright notice applies to all files in this package, unless 
   explicitly stated otherwise in the file itself or in a file named COPYING 
   in the same directory as the file.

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

#include <ggi/gii.h>
#include <ggi/gii-keyboard.h>
#include <ggi/ggi.h>
#include <ggi/misc.h>
#include <ggi/internal/gg_replace.h>	/* for snprintf() */


static int
myKbhit(ggi_visual_t vis)
{
	struct timeval t={0,0};

	return (giiEventPoll((gii_input)vis, emKeyPress | emKeyRepeat, &t)
		!= emZero);
}

static int
myGetc(ggi_visual_t vis)
{
	gii_event ev;

	/* Block until we get a key. */
	giiEventRead(vis, &ev, emKeyPress | emKeyRepeat);

	return ev.key.sym;
}


int main(int argc, const char *argv[])
{
	ggi_visual_t vis;
	ggi_color col;
	ggi_mode mode;
	int temp, inc, incy, width, height;
	int32_t x,y;
	int cx, cy;
	char *str;
	int rc;

	/* Initialize LibGG */
	if (ggInit() != 0) {
		fprintf(stderr, "Unable to initialize LibGG\n");
		exit(1);
	}
	
	vis = ggNewStem(libgii, libggi, libggimisc, NULL);
	if (!vis) {
		fprintf(stderr, "%s: unable to create new stem.\n",
			argv[0]);
		exit(1);
	}

	/* Open the default visual */
	rc = ggiOpen(vis, NULL);
	if (rc < 0) {
		ggiPanic("Unable to open default visual\n");
	}
	
	/* Turn on asynchronous mode (which should always be used) */
	ggiSetFlags(vis, GGIFLAG_ASYNC);
	
	/* Set the default mode */
	ggiCheckSimpleMode(vis, GGI_AUTO, GGI_AUTO, GGI_AUTO, GT_AUTO, &mode);
	rc = ggiSetMode(vis, &mode);
	if (rc < 0) {
		ggiPanic("Unable to set default mode\n");
	}
	
	/* Try the API functions */

	/*-* Edit and uncomment the calls to test */

	/* Set foreground color to white */
	col.r = 0xffff;
	col.g = 0xffff;
	col.b = 0xffff;
	ggiSetGCForeground(vis, ggiMapColor(vis, &col));

	col.r = 0x8888;
	col.g = 0;
	col.b = 0;
	ggiSetGCBackground(vis, ggiMapColor(vis, &col));

	/* Check what mode we actually got */
	ggiGetMode(vis, &mode);
	width = mode.visible.x;
	height = mode.visible.y;
	
	/* Draw a bunch of lines... */
	inc = height/66;
	for (temp = 0; temp <= (height-inc); temp += inc) {
		ggiDrawLine(vis, 0, temp, width-1, height-temp);
	}

	/* ...and flush the screen */
	ggiFlush(vis);

	/* Now test the splitline feature */
	for (temp = 0; temp < height; temp++) { 
		if (ggiMiscSetSplitline(vis, temp) < 0) break;
		ggiFlush(vis);
		if (myKbhit(vis)) {
			int c = myGetc(vis);
			if (c == 'q' || c == 'Q' || c == GIIUC_Escape) break;
		}
		ggUSleep(10000);
	}

	x = y = cx = cy = 0;
	ggiGetCharSize(vis, &inc, &incy);
	inc *= 36;
	str = calloc(46, sizeof(char));
	while (cx < width - inc) {
	  const char *strx, *stry;
	  if (ggiMiscGetRayPos(vis, &x, &y)) {
	    printf("GetRayPos Failed.  Won't run WaitRayPos tests.\n");
	    break;
	  }
	  switch(x) {
	  case GGI_RP_BORDER:
	    strx = "GGI_RP_BORDER";
	    break;
	  case GGI_RP_BLANK:
	    strx = " GGI_RP_BLANK";
	    break;
	  case GGI_RP_SYNC:
	    strx = "  GGI_RP_SYNC";
	    break;
	  case GGI_RP_DONTCARE:
	    strx = "  GGI_RP_NONE";
	    break;
	  default:
	    strx = NULL;
	  }
	  switch(y) {
	  case GGI_RP_BORDER:
	    stry = "GGI_RP_BORDER";
	    break;
	  case GGI_RP_BLANK:
	    stry = " GGI_RP_BLANK";
	    break;
	  case GGI_RP_SYNC:
	    stry = "  GGI_RP_SYNC";
	    break;
	  case GGI_RP_DONTCARE:
	    stry = "  GGI_RP_NONE";
	    break;
	  default:
	    stry = NULL;
	  }

	  if (strx != NULL) {
	    if (stry != NULL) snprintf(str, 45, "RayPos %s, %s", strx, stry);
	    else snprintf(str, 45, "RayPos %s, %13d", strx, y);
	  }
	  else if (stry != NULL) snprintf(str, 45, "RayPos %13d, %s", x, stry);
	  else snprintf(str, 45, "RayPos %13d, %13d", x, y);

	  ggiPuts(vis, cx, cy, str);
	  cy += incy;
	  if (cy > height - incy) {
	    cy = 0; 
	    cx += inc;
	    ggiFlush(vis);
	  }
	  ggUSleep(100);
	}
	myGetc(vis);
	free(str);

	/* Close visual */
	ggiClose(vis);

	ggDelStem(vis);

	/* Deinitialize LibGG */
	ggExit();

	return 0;
}
