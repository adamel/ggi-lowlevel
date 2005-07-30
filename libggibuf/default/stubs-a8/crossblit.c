/* $Id: crossblit.c,v 1.14 2004/01/25 15:15:37 cegger Exp $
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

int
GGI_stubs_a8_crossblit(ggi_visual * src, int sx, int sy, int w, int h,
		       ggi_visual * dst, int dx, int dy)
{
	void *spix = NULL, *dpix = NULL;
	ggi_color *scol = NULL, *dcol = NULL;
	uint8_t sa1, *sa = NULL, *da = NULL;
	int y;
	bufpriv *spriv = LIBGGI_EXT_CHECK(src, _BufID), *dpriv =
	    LIBGGI_BUFEXT(dst);
	ggiBuf_t sabuf = spriv ? spriv->abuf : NULL, dabuf = dpriv->abuf;
	ggi_ll_stops_t sstops =
	    sabuf ? (GGI_LL_STOPS(sabuf)) : NULL, dstops =
	    GGI_LL_STOPS(dabuf);
	ggi_ll_ststate_t sststate =
	    sabuf ? (GGI_LL_STSTATE(sabuf)) : NULL, dststate =
	    GGI_LL_STSTATE(dabuf);
	enum ggiBuf_flags saflags =
	    sabuf ? ((GGI_LL_MATHGC(sabuf))->math) : 0, daflags =
	    (GGI_LL_MATHGC(dabuf))->math;

	LIBGGICLIP_COPYBOX(dst, sx, sy, w, h, dx, dy);

	if (w <= 0 || h <= 0)
		return 0;

	/* allocate temp buffers */
	if (!(spix = calloc((size_t) w, pack_size(src, w))) ||
	    !(dpix = calloc((size_t) w, pack_size(dst, w))) ||
	    !(scol = calloc((size_t) w, sizeof(ggi_color))) ||
	    !(dcol = calloc((size_t) w, sizeof(ggi_color)))
	    || !(sa = calloc((size_t) w, (size_t) (1)))
	    || !(da = calloc((size_t) w, (size_t) (1)))) {
		if (spix)
			free(spix);
		if (dpix)
			free(dpix);
		if (scol)
			free(scol);
		if (dcol)
			free(dcol);
		if (sa)
			free(sa);
		if (da)
			free(da);
		return -1;
	}

	if (saflags & BUF_PUTGET)
		for (y = 0; y < h; y++) {
			/* get pixels */
			LIBGGI_BUFEXT(src)->old_opdraw->gethline(src, sx,
								 sy + y, w,
								 spix);
			LIBGGI_BUFEXT(dst)->old_opdraw->gethline(dst, dx,
								 dy + y, w,
								 dpix);
			/* unpack */
			src->opcolor->unpackpixels(src, spix, scol, w);
			dst->opcolor->unpackpixels(dst, dpix, dcol, w);
			/* get the alpha values */
			sstops->storage2mem(sststate, (size_t) sx,
					    (size_t) (sy + y),
					    (size_t) (0), sa, (size_t) (1),
					    (size_t) (w), (size_t) (1));
			dstops->storage2mem(dststate, (size_t) dx,
					    (size_t) (dy + y),
					    (size_t) (0), da, (size_t) (1),
					    (size_t) (w), (size_t) (1));
			/* blend */
			blend(dst, daflags, scol, dcol, sa, da, w);
			/* pack */
			dst->opcolor->packcolors(dst, dpix, dcol, w);
			/* put back the pixels */
			LIBGGI_BUFEXT(dst)->old_opdraw->puthline(dst, dx,
								 dy + y, w,
								 dpix);
			/* put back the alpha values */
			if (!(daflags & BUF_DISPOSE))
				dstops->mem2storage(dststate, (size_t) dx,
						    (size_t) (dy + y),
						    (size_t) (0), da,
						    (size_t) (1),
						    (size_t) (w),
						    (size_t) (1));
	} else {
		/* same for the case that src has no alpha buffer or the BUF_PUTGET
		   flag is not set (use foreground alpha value of the target visual) */
		sa1 = (GGI_LL_GC(dabuf))->fgsrc;
		for (y = 0; y < h; y++) {
			src->opdraw->gethline(src, sx, sy + y, w, spix);
			LIBGGI_BUFEXT(dst)->old_opdraw->gethline(dst, dx,
								 dy + y, w,
								 dpix);
			src->opcolor->unpackpixels(src, spix, scol, w);
			dst->opcolor->unpackpixels(dst, dpix, dcol, w);
			dstops->storage2mem(dststate, (size_t) dx,
					    (size_t) (dy + y),
					    (size_t) (0), da, (size_t) (1),
					    (size_t) (w), (size_t) (1));
			blend1(dst, daflags, scol, dcol, sa1, da, w);
			dst->opcolor->packcolors(dst, dpix, dcol, w);
			LIBGGI_BUFEXT(dst)->old_opdraw->puthline(dst, dx,
								 dy + y, w,
								 dpix);
			if (!(daflags & BUF_DISPOSE))
				dstops->mem2storage(dststate, (size_t) dx,
						    (size_t) (dy + y),
						    (size_t) (0), da,
						    (size_t) (1),
						    (size_t) (w),
						    (size_t) (1));
		}
	}

	free(spix);
	free(dpix);
	free(scol);
	free(dcol);
	free(sa);
	free(da);
	return 0;
}
