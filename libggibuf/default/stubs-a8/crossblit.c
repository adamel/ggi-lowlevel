/* $Id: crossblit.c,v 1.1 2003/12/11 08:03:07 agraef Exp $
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

int GGI_stubs_a8_crossblit(ggi_visual *src, int sx, int sy, int w, int h, 
			   ggi_visual *dst, int dx, int dy)
{
  ggi_pixel spix, dpix;
  ggi_color col;
  int x, y;
  int have_src_alpha;

  LIBGGICLIP_COPYBOX(dst,sx,sy,w,h,dx,dy);

  /* check whether src visual has an alpha buffer attached to it */
  if (ggiExtensionIsAttached2VisByID(src, _BufID) >= 0) {
    bufpriv *priv = LIBGGI_BUFEXT(src);
    have_src_alpha = (priv->abuf != NULL);
  } else
    have_src_alpha = 0;

  /* check to see whether src and dst have the same graph type, so we can
     skip the colorspace conversion -- is this the right way to do this? */
  if (GT_SCHEME(LIBGGI_MODE(src)->graphtype) ==
      GT_SCHEME(LIBGGI_MODE(dst)->graphtype) &&
      GT_SUBSCHEME(LIBGGI_MODE(src)->graphtype) ==
      GT_SUBSCHEME(LIBGGI_MODE(dst)->graphtype) &&
      GT_SIZE(LIBGGI_MODE(src)->graphtype) ==
      GT_SIZE(LIBGGI_MODE(dst)->graphtype) &&
      GT_DEPTH(LIBGGI_MODE(src)->graphtype) ==
      GT_DEPTH(LIBGGI_MODE(dst)->graphtype))
    goto skip;

  if (have_src_alpha)
    for (y = 0; y < h; y++)
      for (x = 0; x < w; x++) {
	LIBGGI_BUFEXT(src)->old_opdraw->getpixel(src, sx+x, sy+y, &spix);
	LIBGGI_BUFEXT(dst)->old_opdraw->getpixel(dst, dx+x, dy+y, &dpix);
	LIBGGIUnmapPixel(src, spix, &col);
	spix = LIBGGIMapColor(dst, &col);
	LIBGGI_BUFEXT(dst)->old_opdraw->putpixel_nc
	  (dst, dx+x, dy+y,
	   calc_pixel2(src, sx+x, sy+y, dst, dx+x, dy+y, spix, dpix));
      }
  else
    for (y = 0; y < h; y++)
      for (x = 0; x < w; x++) {
	LIBGGIGetPixel(src, sx+x, sy+y, &spix);
	LIBGGI_BUFEXT(dst)->old_opdraw->getpixel(dst, dx+x, dy+y, &dpix);
	LIBGGIUnmapPixel(src, spix, &col);
	spix = LIBGGIMapColor(dst, &col);
	LIBGGI_BUFEXT(dst)->old_opdraw->putpixel_nc
	  (dst, dx+x, dy+y,
	   calc_pixel1(dst, dx+x, dy+y, spix, dpix, 0xff));
    }
  return 0;

 skip:
  if (have_src_alpha)
    for (y = 0; y < h; y++)
      for (x = 0; x < w; x++) {
	LIBGGI_BUFEXT(src)->old_opdraw->getpixel(src, sx+x, sy+y, &spix);
	LIBGGI_BUFEXT(dst)->old_opdraw->getpixel(dst, dx+x, dy+y, &dpix);
	LIBGGI_BUFEXT(dst)->old_opdraw->putpixel_nc
	  (dst, dx+x, dy+y,
	   calc_pixel2(src, sx+x, sy+y, dst, dx+x, dy+y, spix, dpix));
      }
  else
    for (y = 0; y < h; y++)
      for (x = 0; x < w; x++) {
	LIBGGIGetPixel(src, sx+x, sy+y, &spix);
	LIBGGI_BUFEXT(dst)->old_opdraw->getpixel(dst, dx+x, dy+y, &dpix);
	LIBGGI_BUFEXT(dst)->old_opdraw->putpixel_nc
	  (dst, dx+x, dy+y,
	   calc_pixel1(dst, dx+x, dy+y, spix, dpix, 0xff));
    }
  return 0;
}
