/*
******************************************************************************

   LibGGIMisc extension stubs.

   Copyright (c) Fri Mar  2 2001 by: 
	Brian S. Julin		bri@calyx.com

  
   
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

#include <ggi/internal/misc.h>


int ggiWaitRayPos(ggi_visual_t vis, sint32 *x, sint32 *y)
{
	return ggiMiscWaitRayPos(vis, x, y);
}


int ggiGetRayPos(ggi_visual_t vis, sint32 *x, sint32 *y)
{
	return ggiMiscGetRayPos(vis, x, y);
}


int ggiSetSplitline(ggi_visual_t vis, int y)
{
	return ggiMiscSetSplitline(vis, y);
}




int ggiMiscWaitRayPos(ggi_visual_t vis, sint32 *x, sint32 *y)
{
	return LIBGGI_GGIMISCEXT(vis)->waitraypos(vis, x, y);
}


int ggiMiscGetRayPos(ggi_visual_t vis, sint32 *x, sint32 *y)
{
	return LIBGGI_GGIMISCEXT(vis)->getraypos(vis, x, y);
}


int ggiMiscSetSplitline(ggi_visual_t vis, int y)
{
	return LIBGGI_GGIMISCEXT(vis)->setsplitline(vis, y);
}

