/* $Id: misctest.c,v 1.5 1998/10/29 21:36:59 becka Exp $
******************************************************************************

   Test program for the "misc" extension.

   Copyright (C) 1997 Uwe Maurer - uwe_maurer@t-online.de
   Copyright (C) 1998 Andreas Beck - becka@ggi-project.org
  
   Permission is hereby granted, free of charge, to any person obtaining a
   copy of this software and associated documentation files (the "Software"),
   to deal in the Software without restriction, including without limitation
   the rights to use, copy, modify, merge, publish, distribute, sublicense,
   and/or sell copies of the Software, and to permit persons to whom the
   Software is furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

******************************************************************************
*/

#include <stdio.h>

#include <ggi/ggi.h>
#include <ggi/ggi_ext.h>
#include "../misc.h"

void main()
{
	ggi_visual_t vis;
	int temp;

	if (ggiInit() != 0) {
		fprintf(stderr, "unable to initialize libggi, exiting.\n");
		exit(1);
	}
	if (ggiMiscInit() != 0) {
		fprintf(stderr, "unable to initialize libggi misc-extension, exiting.\n");
		exit(1);
	}
	if ((vis=ggiOpen(NULL)) == NULL) {
		fprintf(stderr,
			"unable to open default visual, exiting.\n");
		exit(1);
	}

	ggiSetGraphMode(vis,320,200,GGI_AUTO,GGI_AUTO,GGI_AUTO);
	
	ggiMiscAttach(vis);

	ggiSetGCForeground(vis,0xffffffff);

	for(temp=0;temp<200;temp+=3) 
		ggiDrawLine(vis,0,temp,319,199-temp);

	for(temp=0;temp<200;temp++) 
	{ 
		ggiSetSplitline(vis,temp);
	}

	ggiMiscDetach(vis);

	ggiClose(vis);

	temp=ggiMiscExit();printf("MiscExit : %i\n",temp);
	temp=ggiExit();    printf("ggiExit  : %i\n",temp);
}
