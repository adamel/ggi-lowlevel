/* $Id: crossblit.c,v 1.5 2003/07/05 22:13:42 cegger Exp $
******************************************************************************

   Graphics library for GGI.

   Copyright (C) 1997 Jason McMullan	[jmcc@ggi-project.org]
   Copyright (C) 1998 Andrew Apted	[andrew.apted@ggi-project.org]
   Copyright (C) 1998 Andreas Beck	[becka@ggi-project.org]
   Copyright (C) 1999 Marcus Sundberg	[marcus@ggi-project.org]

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

#include "stubs-a8-lib.h"
#include <ggi/internal/buf.h>

int GGI_stubs_a8_copybox(ggi_visual *vis, int sx, int sy, int w, int h, 
			 int dx, int dy)
{
  ggi_pixel spix, dpix;
  int x, y;

  if (sx == dx && sy == dy) return 0;

  LIBGGICLIP_COPYBOX(vis,sx,sy,w,h,dx,dy);

  /* take care of overlaps */
  if (sy < dy)
    for (y = 0; y < h; y++)
      for (x = 0; x < w; x++) {
	LIBGGI_BUFEXT(vis)->old_opdraw->getpixel(vis, sx+x, sy+h-y-1, &spix);
	LIBGGI_BUFEXT(vis)->old_opdraw->getpixel(vis, dx+x, dy+h-y-1, &dpix);
	LIBGGI_BUFEXT(vis)->old_opdraw->putpixel_nc
	  (vis, dx+x, dy+h-y-1, calc_pixel2(vis, sx+x, sy+h-y-1,
					    vis, dx+x, dy+h-y-1,
					    spix, dpix));
      }
  else if (sx < dx)
    for (y = 0; y < h; y++)
      for (x = 0; x < w; x++) {
	LIBGGI_BUFEXT(vis)->old_opdraw->getpixel(vis, sx+w-x-1, sy+y, &spix);
	LIBGGI_BUFEXT(vis)->old_opdraw->getpixel(vis, dx+w-x-1, dy+y, &dpix);
	LIBGGI_BUFEXT(vis)->old_opdraw->putpixel_nc
	  (vis, dx+w-x-1, dy+y, calc_pixel2(vis, sx+w-x-1, sy+y,
					    vis, dx+w-x-1, dy+y,
					    spix, dpix));
      }
  else
    for (y = 0; y < h; y++)
      for (x = 0; x < w; x++) {
	LIBGGI_BUFEXT(vis)->old_opdraw->getpixel(vis, sx+x, sy+y, &spix);
	LIBGGI_BUFEXT(vis)->old_opdraw->getpixel(vis, dx+x, dy+y, &dpix);
	LIBGGI_BUFEXT(vis)->old_opdraw->putpixel_nc
	  (vis, dx+x, dy+y, calc_pixel2(vis, sx+x, sy+y,
					vis, dx+x, dy+y,
					spix, dpix));
      }
  return 0;
}
