/* $Id: crossblit.c,v 1.5 2003/12/12 20:25:20 cegger Exp $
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

int GGI_stubs_a8_crossblit(ggi_visual * src, int sx, int sy, int w, int h,
			   ggi_visual * dst, int dx, int dy)
{
	void *spix = NULL, *dpix = NULL;
	ggi_color *scol = NULL, *dcol = NULL;
	int x, y;

	/* check whether src visual has an alpha buffer attached to it */
	bufpriv *spriv = LIBGGI_EXT_CHECK(src, _BufID);
	int have_src_alpha = spriv ? (spriv->abuf != NULL) : 0;

	LIBGGICLIP_COPYBOX(dst, sx, sy, w, h, dx, dy);

	if (w <= 0 || h <= 0)
		return 0;

	/* allocate line buffers */
	if (!(spix = calloc((size_t)(w), pack_size(src, w))) ||
	    !(dpix = calloc((size_t)(w), pack_size(dst, w))) ||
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

	if (have_src_alpha)
		for (y = 0; y < h; y++) {
			/* get a line of pixels */
			LIBGGI_BUFEXT(src)->old_opdraw->gethline(src, sx,
								 sy + y, w,
								 spix);
			LIBGGI_BUFEXT(dst)->old_opdraw->gethline(dst, dx,
								 dy + y, w,
								 dpix);
			/* unpack */
			src->opcolor->unpackpixels(src, spix, scol, w);
			dst->opcolor->unpackpixels(dst, dpix, dcol, w);
			/* blend */
			for (x = 0; x < w; x++)
				calc_pixel2(src, sx + x, sy + y, dst,
					    dx + x, dy + y, scol[x],
					    &dcol[x]);
			/* pack */
			dst->opcolor->packcolors(dst, dpix, dcol, w);
			/* put back the pixel line */
			LIBGGI_BUFEXT(dst)->old_opdraw->puthline(dst, dx,
								 dy + y, w,
								 dpix);
	} else
		/* same for the case that src has no alpha buffer (use default 0xff
		   value) */
		for (y = 0; y < h; y++) {
			src->opdraw->gethline(src, sx, sy + y, w, spix);
			LIBGGI_BUFEXT(dst)->old_opdraw->gethline(dst, dx,
								 dy + y, w,
								 dpix);
			src->opcolor->unpackpixels(src, spix, scol, w);
			dst->opcolor->unpackpixels(dst, dpix, dcol, w);
			for (x = 0; x < w; x++)
				calc_pixel1(dst, dx + x, dy + y, scol[x],
					    &dcol[x], 0xff);
			dst->opcolor->packcolors(dst, dpix, dcol, w);
			LIBGGI_BUFEXT(dst)->old_opdraw->puthline(dst, dx,
								 dy + y, w,
								 dpix);
		}

	free(spix);
	free(dpix);
	free(scol);
	free(dcol);
	return 0;
}
