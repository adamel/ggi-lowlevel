/* $Id: stubs.c,v 1.7 1998/11/19 01:06:30 marcus Exp $
******************************************************************************

   Misc extension stubs.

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

#include "misc_int.h"

int ggiSetSplitline(ggi_visual_t vis,int y)
{	return LIBGGI_MISCEXT(vis)->setsplitline(vis,y); }

int ggiGetRayPos (ggi_visual_t vis,sint32 *x,sint32 *y)
{	return LIBGGI_MISCEXT(vis)->getraypos(vis,x,y); }

int ggiWaitRayPos(ggi_visual_t vis,sint32 *x,sint32 *y)
{	return LIBGGI_MISCEXT(vis)->waitraypos(vis,x,y); }
