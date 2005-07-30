/* $Id: copybox.c,v 1.14 2004/01/25 15:15:39 cegger Exp $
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
GGI_stubs_a8_copybox(ggi_visual * vis, int sx, int sy, int w, int h,
		     int dx, int dy)
{
	void *spix = NULL, *dpix = NULL;
	ggi_color *scol = NULL, *dcol = NULL;
	uint8_t sa1, *sa = NULL, *da = NULL;
	int y;
	bufpriv *priv = LIBGGI_BUFEXT(vis);
	ggiBuf_t abuf = priv->abuf;
	ggi_ll_stops_t stops = GGI_LL_STOPS(abuf);
	ggi_ll_ststate_t ststate = GGI_LL_STSTATE(abuf);
	enum ggiBuf_flags aflags = (GGI_LL_MATHGC(abuf))->math;

	LIBGGICLIP_COPYBOX(vis, sx, sy, w, h, dx, dy);

	if ((sx == dx && sy == dy) || (w <= 0) || (h <= 0))
		return 0;

	/* allocate line buffers */
	if (!(spix = calloc((size_t) w, pack_size(vis, w))) ||
	    !(dpix = calloc((size_t) w, pack_size(vis, w))) ||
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

	if (aflags & BUF_PUTGET)
		/* take care of overlaps */
		if (sy < dy)
			for (y = 0; y < h; y++) {
				LIBGGI_BUFEXT(vis)->old_opdraw->
				    gethline(vis, sx, sy + h - y - 1, w,
					     spix);
				LIBGGI_BUFEXT(vis)->old_opdraw->
				    gethline(vis, dx, dy + h - y - 1, w,
					     dpix);
				vis->opcolor->unpackpixels(vis, spix, scol,
							   w);
				vis->opcolor->unpackpixels(vis, dpix, dcol,
							   w);
				stops->storage2mem(ststate, (size_t) sx,
						   (size_t) (sy + h - y -
							     1),
						   (size_t) (0), sa,
						   (size_t) (1),
						   (size_t) (w),
						   (size_t) (1));
				stops->storage2mem(ststate, (size_t) dx,
						   (size_t) (dy + h - y -
							     1),
						   (size_t) (0), da,
						   (size_t) (1),
						   (size_t) (w),
						   (size_t) (1));
				blend(vis, aflags, scol, dcol, sa, da, w);
				vis->opcolor->packcolors(vis, dpix, dcol,
							 w);
				LIBGGI_BUFEXT(vis)->old_opdraw->
				    puthline(vis, dx, dy + h - y - 1, w,
					     dpix);
				if (!(aflags & BUF_DISPOSE))
					stops->mem2storage(ststate,
							   (size_t) dx,
							   (size_t) (dy +
								     h -
								     y -
								     1),
							   (size_t) (0),
							   da,
							   (size_t) (1),
							   (size_t) (w),
							   (size_t) (1));
		} else
			for (y = 0; y < h; y++) {
				LIBGGI_BUFEXT(vis)->old_opdraw->
				    gethline(vis, sx, sy + y, w, spix);
				LIBGGI_BUFEXT(vis)->old_opdraw->
				    gethline(vis, dx, dy + y, w, dpix);
				vis->opcolor->unpackpixels(vis, spix, scol,
							   w);
				vis->opcolor->unpackpixels(vis, dpix, dcol,
							   w);
				stops->storage2mem(ststate, (size_t) sx,
						   (size_t) (sy + y),
						   (size_t) (0), sa,
						   (size_t) (1),
						   (size_t) (w),
						   (size_t) (1));
				stops->storage2mem(ststate, (size_t) dx,
						   (size_t) (dy + y),
						   (size_t) (0), da,
						   (size_t) (1),
						   (size_t) (w),
						   (size_t) (1));
				blend(vis, aflags, scol, dcol, sa, da, w);
				vis->opcolor->packcolors(vis, dpix, dcol,
							 w);
				LIBGGI_BUFEXT(vis)->old_opdraw->
				    puthline(vis, dx, dy + y, w, dpix);
				if (!(aflags & BUF_DISPOSE))
					stops->mem2storage(ststate,
							   (size_t) dx,
							   (size_t) (dy +
								     y),
							   (size_t) (0),
							   da,
							   (size_t) (1),
							   (size_t) (w),
							   (size_t) (1));
	} else {
		sa1 = (GGI_LL_GC(abuf))->fgsrc;
		if (sy < dy)
			for (y = 0; y < h; y++) {
				LIBGGI_BUFEXT(vis)->old_opdraw->
				    gethline(vis, sx, sy + h - y - 1, w,
					     spix);
				LIBGGI_BUFEXT(vis)->old_opdraw->
				    gethline(vis, dx, dy + h - y - 1, w,
					     dpix);
				vis->opcolor->unpackpixels(vis, spix, scol,
							   w);
				vis->opcolor->unpackpixels(vis, dpix, dcol,
							   w);
				stops->storage2mem(ststate, (size_t) dx,
						   (size_t) (dy + h - y -
							     1),
						   (size_t) (0), da,
						   (size_t) (1),
						   (size_t) (w),
						   (size_t) (1));
				blend1(vis, aflags, scol, dcol, sa1, da,
				       w);
				vis->opcolor->packcolors(vis, dpix, dcol,
							 w);
				LIBGGI_BUFEXT(vis)->old_opdraw->
				    puthline(vis, dx, dy + h - y - 1, w,
					     dpix);
				if (!(aflags & BUF_DISPOSE))
					stops->mem2storage(ststate,
							   (size_t) dx,
							   (size_t) (dy +
								     h -
								     y -
								     1),
							   (size_t) (0),
							   da,
							   (size_t) (1),
							   (size_t) (w),
							   (size_t) (1));
		} else
			for (y = 0; y < h; y++) {
				LIBGGI_BUFEXT(vis)->old_opdraw->
				    gethline(vis, sx, sy + y, w, spix);
				LIBGGI_BUFEXT(vis)->old_opdraw->
				    gethline(vis, dx, dy + y, w, dpix);
				vis->opcolor->unpackpixels(vis, spix, scol,
							   w);
				vis->opcolor->unpackpixels(vis, dpix, dcol,
							   w);
				stops->storage2mem(ststate, (size_t) dx,
						   (size_t) (dy + y),
						   (size_t) (0), da,
						   (size_t) (1),
						   (size_t) (w),
						   (size_t) (1));
				blend1(vis, aflags, scol, dcol, sa1, da,
				       w);
				vis->opcolor->packcolors(vis, dpix, dcol,
							 w);
				LIBGGI_BUFEXT(vis)->old_opdraw->
				    puthline(vis, dx, dy + y, w, dpix);
				if (!(aflags & BUF_DISPOSE))
					stops->mem2storage(ststate,
							   (size_t) dx,
							   (size_t) (dy +
								     y),
							   (size_t) (0),
							   da,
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
