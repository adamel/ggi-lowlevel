/* $Id: copybox.c,v 1.5 2003/12/12 20:36:24 cegger Exp $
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

static size_t pack_size(ggi_visual * vis, int n)
{
	unsigned int bpp, r;
	bpp = GT_SIZE(LIBGGI_MODE(vis)->graphtype);
	r = ((bpp * n) % 8 > 0) ? 1 : 0;
	return (bpp * n) / 8 + r;
}

int GGI_stubs_a8_copybox(ggi_visual * vis, int sx, int sy, int w, int h,
			 int dx, int dy)
{
	void *spix = NULL, *dpix = NULL;
	ggi_color *scol = NULL, *dcol = NULL;
	int x, y;

	LIBGGICLIP_COPYBOX(vis, sx, sy, w, h, dx, dy);

	if ((sx == dx && sy == dy) || (w <= 0) || (h <= 0))
		return 0;

	/* allocate line buffers */
	if (!(spix = calloc((size_t)(w), (size_t)pack_size(vis, w))) ||
	    !(dpix = calloc((size_t)(w), (size_t)pack_size(vis, w))) ||
	    !(scol = calloc((size_t)(w), sizeof(ggi_color))) ||
	    !(dcol = calloc((size_t)(w), sizeof(ggi_color)))) {
		if (spix)
			free(spix);
		if (dpix)
			free(dpix);
		if (scol)
			free(scol);
		if (dcol)
			free(dcol);
		return -1;
	}

	/* take care of overlaps */
	if (sy < dy)
		for (y = 0; y < h; y++) {
			LIBGGI_BUFEXT(vis)->old_opdraw->gethline(vis, sx,
								 sy + h -
								 y - 1, w,
								 spix);
			LIBGGI_BUFEXT(vis)->old_opdraw->gethline(vis, dx,
								 dy + h -
								 y - 1, w,
								 dpix);
			vis->opcolor->unpackpixels(vis, spix, scol, w);
			vis->opcolor->unpackpixels(vis, dpix, dcol, w);
			for (x = 0; x < w; x++)
				calc_pixel2(vis, sx + x, sy + h - y - 1,
					    vis, dx + x, dy + h - y - 1,
					    scol[x], &dcol[x]);
			vis->opcolor->packcolors(vis, dpix, dcol, w);
			LIBGGI_BUFEXT(vis)->old_opdraw->puthline(vis, dx,
								 dy + h -
								 y - 1, w,
								 dpix);
	} else if (sx < dx)
		for (y = 0; y < h; y++) {
			LIBGGI_BUFEXT(vis)->old_opdraw->gethline(vis, sx,
								 sy + y, w,
								 spix);
			LIBGGI_BUFEXT(vis)->old_opdraw->gethline(vis, dx,
								 dy + y, w,
								 dpix);
			vis->opcolor->unpackpixels(vis, spix, scol, w);
			vis->opcolor->unpackpixels(vis, dpix, dcol, w);
			for (x = 0; x < w; x++)
				calc_pixel2(vis, sx + w - x - 1, sy + y,
					    vis, dx + w - x - 1, dy + y,
					    scol[w - x - 1],
					    &dcol[w - x - 1]);
			vis->opcolor->packcolors(vis, dpix, dcol, w);
			LIBGGI_BUFEXT(vis)->old_opdraw->puthline(vis, dx,
								 dy + y, w,
								 dpix);
	} else
		for (y = 0; y < h; y++) {
			LIBGGI_BUFEXT(vis)->old_opdraw->gethline(vis, sx,
								 sy + y, w,
								 spix);
			LIBGGI_BUFEXT(vis)->old_opdraw->gethline(vis, dx,
								 dy + y, w,
								 dpix);
			vis->opcolor->unpackpixels(vis, spix, scol, w);
			vis->opcolor->unpackpixels(vis, dpix, dcol, w);
			for (x = 0; x < w; x++)
				calc_pixel2(vis, sx + x, sy + y, vis,
					    dx + x, dy + y, scol[x],
					    &dcol[x]);
			vis->opcolor->packcolors(vis, dpix, dcol, w);
			LIBGGI_BUFEXT(vis)->old_opdraw->puthline(vis, dx,
								 dy + y, w,
								 dpix);
		}

	free(spix);
	free(dpix);
	free(scol);
	free(dcol);
	return 0;
}
