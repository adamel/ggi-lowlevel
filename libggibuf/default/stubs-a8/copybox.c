/* $Id: copybox.c,v 1.9 2003/12/13 09:01:10 agraef Exp $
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
	uint8 *sa = NULL, *da = NULL;
	int x, y;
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
	    || !(sa = calloc((size_t) w, 1))
	    || !(da = calloc((size_t) w, 1))) {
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
			stops->storage2mem(ststate, (size_t) sx,
					   (size_t) (sy + h - y - 1), 0,
					   sa, 1, (size_t)(w), 1);
			stops->storage2mem(ststate, (size_t) dx,
					   (size_t) (dy + h - y - 1), 0,
					   da, 1, (size_t)(w), 1);
			if (aflags & BUF_BLEND_POSTDIV)
				switch (aflags & BUF_BLENDTYPE_MASK) {
				case BUF_BLEND_OVER:
					for (x = 0; x < w; x++)
						docol_alpha_over_div(vis,
								     scol
								     [x],
								     sa[x],
								     dcol +
								     x,
								     da +
								     x);
					break;
				case BUF_BLEND_UNDER:
					for (x = 0; x < w; x++)
						docol_alpha_under_div(vis,
								      scol
								      [x],
								      sa
								      [x],
								      dcol
								      + x,
								      da +
								      x);
					break;
				case BUF_BLEND_SRC_IN:
					for (x = 0; x < w; x++)
						docol_alpha_in_div(vis,
								   scol[x],
								   sa[x],
								   dcol +
								   x,
								   da + x);
					break;
				case BUF_BLEND_DST_IN:
					for (x = 0; x < w; x++)
						docol_alpha_dst_in_div(vis,
								       scol
								       [x],
								       sa
								       [x],
								       dcol
								       + x,
								       da +
								       x);
					break;
				case BUF_BLEND_SRC_OUT:
					for (x = 0; x < w; x++)
						docol_alpha_out_div(vis,
								    scol
								    [x],
								    sa[x],
								    dcol +
								    x,
								    da +
								    x);
					break;
				case BUF_BLEND_DST_OUT:
					for (x = 0; x < w; x++)
						docol_alpha_dst_out_div
						    (vis, scol[x], sa[x],
						     dcol + x, da + x);
					break;
				case BUF_BLEND_TOP:
					for (x = 0; x < w; x++)
						docol_alpha_top_div(vis,
								    scol
								    [x],
								    sa[x],
								    dcol +
								    x,
								    da +
								    x);
					break;
				case BUF_BLEND_BOTTOM:
					for (x = 0; x < w; x++)
						docol_alpha_bottom_div(vis,
								       scol
								       [x],
								       sa
								       [x],
								       dcol
								       + x,
								       da +
								       x);
					break;
				case BUF_BLEND_XOR:
					for (x = 0; x < w; x++)
						docol_alpha_xor_div(vis,
								    scol
								    [x],
								    sa[x],
								    dcol +
								    x,
								    da +
								    x);
					break;
				case BUF_BLEND_PLUS:
					for (x = 0; x < w; x++)
						docol_alpha_plus_div(vis,
								     scol
								     [x],
								     sa[x],
								     dcol +
								     x,
								     da +
								     x);
					break;
				default:
					for (x = 0; x < w; x++) {
						dcol[x] = scol[x];
						da[x] = sa[x];
					}
					break;
			} else
				switch (aflags & BUF_BLENDTYPE_MASK) {
				case BUF_BLEND_OVER:
					for (x = 0; x < w; x++)
						docol_alpha_over(vis,
								 scol[x],
								 sa[x],
								 dcol + x,
								 da + x);
					break;
				case BUF_BLEND_UNDER:
					for (x = 0; x < w; x++)
						docol_alpha_under(vis,
								  scol[x],
								  sa[x],
								  dcol + x,
								  da + x);
					break;
				case BUF_BLEND_SRC_IN:
					for (x = 0; x < w; x++)
						docol_alpha_in(vis,
							       scol[x],
							       sa[x],
							       dcol + x,
							       da + x);
					break;
				case BUF_BLEND_DST_IN:
					for (x = 0; x < w; x++)
						docol_alpha_dst_in(vis,
								   scol[x],
								   sa[x],
								   dcol +
								   x,
								   da + x);
					break;
				case BUF_BLEND_SRC_OUT:
					for (x = 0; x < w; x++)
						docol_alpha_out(vis,
								scol[x],
								sa[x],
								dcol + x,
								da + x);
					break;
				case BUF_BLEND_DST_OUT:
					for (x = 0; x < w; x++)
						docol_alpha_dst_out(vis,
								    scol
								    [x],
								    sa[x],
								    dcol +
								    x,
								    da +
								    x);
					break;
				case BUF_BLEND_TOP:
					for (x = 0; x < w; x++)
						docol_alpha_top(vis,
								scol[x],
								sa[x],
								dcol + x,
								da + x);
					break;
				case BUF_BLEND_BOTTOM:
					for (x = 0; x < w; x++)
						docol_alpha_bottom(vis,
								   scol[x],
								   sa[x],
								   dcol +
								   x,
								   da + x);
					break;
				case BUF_BLEND_XOR:
					for (x = 0; x < w; x++)
						docol_alpha_xor(vis,
								scol[x],
								sa[x],
								dcol + x,
								da + x);
					break;
				case BUF_BLEND_PLUS:
					for (x = 0; x < w; x++)
						docol_alpha_plus(vis,
								 scol[x],
								 sa[x],
								 dcol + x,
								 da + x);
					break;
				default:
					for (x = 0; x < w; x++) {
						dcol[x] = scol[x];
						da[x] = sa[x];
					}
					break;
				}
			vis->opcolor->packcolors(vis, dpix, dcol, w);
			LIBGGI_BUFEXT(vis)->old_opdraw->puthline(vis, dx,
								 dy + h -
								 y - 1, w,
								 dpix);
			if (!(aflags & BUF_DISPOSE))
				stops->mem2storage(ststate, (size_t) dx,
						   (size_t) (dy + h - y -
							     1), 0, da, 1,
						   (size_t)(w), 1);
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
			stops->storage2mem(ststate, (size_t) sx,
					   (size_t) (sy + y), 0, sa, 1,
					   (size_t)(w), 1);
			stops->storage2mem(ststate, (size_t) dx,
					   (size_t) (dy + y), 0, da, 1,
					   (size_t)(w), 1);
			if (aflags & BUF_BLEND_POSTDIV)
				switch (aflags & BUF_BLENDTYPE_MASK) {
				case BUF_BLEND_OVER:
					for (x = 0; x < w; x++)
						docol_alpha_over_div(vis,
								     scol[w
									  -
									  x
									  -
									  1],
								     sa[w -
									x -
									1],
								     dcol +
								     w -
								     x - 1,
								     da +
								     w -
								     x -
								     1);
					break;
				case BUF_BLEND_UNDER:
					for (x = 0; x < w; x++)
						docol_alpha_under_div(vis,
								      scol
								      [w -
								       x -
								       1],
								      sa[w
									 -
									 x
									 -
									 1],
								      dcol
								      + w -
								      x -
								      1,
								      da +
								      w -
								      x -
								      1);
					break;
				case BUF_BLEND_SRC_IN:
					for (x = 0; x < w; x++)
						docol_alpha_in_div(vis,
								   scol[w -
									x -
									1],
								   sa[w -
								      x -
								      1],
								   dcol +
								   w - x -
								   1,
								   da + w -
								   x - 1);
					break;
				case BUF_BLEND_DST_IN:
					for (x = 0; x < w; x++)
						docol_alpha_dst_in_div(vis,
								       scol
								       [w -
									x -
									1],
								       sa[w
									  -
									  x
									  -
									  1],
								       dcol
								       +
								       w -
								       x -
								       1,
								       da +
								       w -
								       x -
								       1);
					break;
				case BUF_BLEND_SRC_OUT:
					for (x = 0; x < w; x++)
						docol_alpha_out_div(vis,
								    scol[w
									 -
									 x
									 -
									 1],
								    sa[w -
								       x -
								       1],
								    dcol +
								    w - x -
								    1,
								    da +
								    w - x -
								    1);
					break;
				case BUF_BLEND_DST_OUT:
					for (x = 0; x < w; x++)
						docol_alpha_dst_out_div
						    (vis, scol[w - x - 1],
						     sa[w - x - 1],
						     dcol + w - x - 1,
						     da + w - x - 1);
					break;
				case BUF_BLEND_TOP:
					for (x = 0; x < w; x++)
						docol_alpha_top_div(vis,
								    scol[w
									 -
									 x
									 -
									 1],
								    sa[w -
								       x -
								       1],
								    dcol +
								    w - x -
								    1,
								    da +
								    w - x -
								    1);
					break;
				case BUF_BLEND_BOTTOM:
					for (x = 0; x < w; x++)
						docol_alpha_bottom_div(vis,
								       scol
								       [w -
									x -
									1],
								       sa[w
									  -
									  x
									  -
									  1],
								       dcol
								       +
								       w -
								       x -
								       1,
								       da +
								       w -
								       x -
								       1);
					break;
				case BUF_BLEND_XOR:
					for (x = 0; x < w; x++)
						docol_alpha_xor_div(vis,
								    scol[w
									 -
									 x
									 -
									 1],
								    sa[w -
								       x -
								       1],
								    dcol +
								    w - x -
								    1,
								    da +
								    w - x -
								    1);
					break;
				case BUF_BLEND_PLUS:
					for (x = 0; x < w; x++)
						docol_alpha_plus_div(vis,
								     scol[w
									  -
									  x
									  -
									  1],
								     sa[w -
									x -
									1],
								     dcol +
								     w -
								     x - 1,
								     da +
								     w -
								     x -
								     1);
					break;
				default:
					for (x = 0; x < w; x++) {
						dcol[w - x - 1] =
						    scol[w - x - 1];
						da[w - x - 1] =
						    sa[w - x - 1];
					}
					break;
			} else
				switch (aflags & BUF_BLENDTYPE_MASK) {
				case BUF_BLEND_OVER:
					for (x = 0; x < w; x++)
						docol_alpha_over(vis,
								 scol[w -
								      x -
								      1],
								 sa[w - x -
								    1],
								 dcol + w -
								 x - 1,
								 da + w -
								 x - 1);
					break;
				case BUF_BLEND_UNDER:
					for (x = 0; x < w; x++)
						docol_alpha_under(vis,
								  scol[w -
								       x -
								       1],
								  sa[w -
								     x -
								     1],
								  dcol +
								  w - x -
								  1,
								  da + w -
								  x - 1);
					break;
				case BUF_BLEND_SRC_IN:
					for (x = 0; x < w; x++)
						docol_alpha_in(vis,
							       scol[w - x -
								    1],
							       sa[w - x -
								  1],
							       dcol + w -
							       x - 1,
							       da + w - x -
							       1);
					break;
				case BUF_BLEND_DST_IN:
					for (x = 0; x < w; x++)
						docol_alpha_dst_in(vis,
								   scol[w -
									x -
									1],
								   sa[w -
								      x -
								      1],
								   dcol +
								   w - x -
								   1,
								   da + w -
								   x - 1);
					break;
				case BUF_BLEND_SRC_OUT:
					for (x = 0; x < w; x++)
						docol_alpha_out(vis,
								scol[w -
								     x -
								     1],
								sa[w - x -
								   1],
								dcol + w -
								x - 1,
								da + w -
								x - 1);
					break;
				case BUF_BLEND_DST_OUT:
					for (x = 0; x < w; x++)
						docol_alpha_dst_out(vis,
								    scol[w
									 -
									 x
									 -
									 1],
								    sa[w -
								       x -
								       1],
								    dcol +
								    w - x -
								    1,
								    da +
								    w - x -
								    1);
					break;
				case BUF_BLEND_TOP:
					for (x = 0; x < w; x++)
						docol_alpha_top(vis,
								scol[w -
								     x -
								     1],
								sa[w - x -
								   1],
								dcol + w -
								x - 1,
								da + w -
								x - 1);
					break;
				case BUF_BLEND_BOTTOM:
					for (x = 0; x < w; x++)
						docol_alpha_bottom(vis,
								   scol[w -
									x -
									1],
								   sa[w -
								      x -
								      1],
								   dcol +
								   w - x -
								   1,
								   da + w -
								   x - 1);
					break;
				case BUF_BLEND_XOR:
					for (x = 0; x < w; x++)
						docol_alpha_xor(vis,
								scol[w -
								     x -
								     1],
								sa[w - x -
								   1],
								dcol + w -
								x - 1,
								da + w -
								x - 1);
					break;
				case BUF_BLEND_PLUS:
					for (x = 0; x < w; x++)
						docol_alpha_plus(vis,
								 scol[w -
								      x -
								      1],
								 sa[w - x -
								    1],
								 dcol + w -
								 x - 1,
								 da + w -
								 x - 1);
					break;
				default:
					for (x = 0; x < w; x++) {
						dcol[w - x - 1] =
						    scol[w - x - 1];
						da[w - x - 1] =
						    sa[w - x - 1];
					}
					break;
				}
			vis->opcolor->packcolors(vis, dpix, dcol, w);
			LIBGGI_BUFEXT(vis)->old_opdraw->puthline(vis, dx,
								 dy + y, w,
								 dpix);
			if (!(aflags & BUF_DISPOSE))
				stops->mem2storage(ststate, (size_t) dx,
						   (size_t) (dy + y), 0,
						   da, 1, (size_t)(w), 1);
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
			stops->storage2mem(ststate, (size_t) sx,
					   (size_t) (sy + y), 0, sa, 1,
					   (size_t)(w), 1);
			stops->storage2mem(ststate, (size_t) dx,
					   (size_t) (dy + y), 0, da, 1,
					   (size_t)(w), 1);
			if (aflags & BUF_BLEND_POSTDIV)
				switch (aflags & BUF_BLENDTYPE_MASK) {
				case BUF_BLEND_OVER:
					for (x = 0; x < w; x++)
						docol_alpha_over_div(vis,
								     scol
								     [x],
								     sa[x],
								     dcol +
								     x,
								     da +
								     x);
					break;
				case BUF_BLEND_UNDER:
					for (x = 0; x < w; x++)
						docol_alpha_under_div(vis,
								      scol
								      [x],
								      sa
								      [x],
								      dcol
								      + x,
								      da +
								      x);
					break;
				case BUF_BLEND_SRC_IN:
					for (x = 0; x < w; x++)
						docol_alpha_in_div(vis,
								   scol[x],
								   sa[x],
								   dcol +
								   x,
								   da + x);
					break;
				case BUF_BLEND_DST_IN:
					for (x = 0; x < w; x++)
						docol_alpha_dst_in_div(vis,
								       scol
								       [x],
								       sa
								       [x],
								       dcol
								       + x,
								       da +
								       x);
					break;
				case BUF_BLEND_SRC_OUT:
					for (x = 0; x < w; x++)
						docol_alpha_out_div(vis,
								    scol
								    [x],
								    sa[x],
								    dcol +
								    x,
								    da +
								    x);
					break;
				case BUF_BLEND_DST_OUT:
					for (x = 0; x < w; x++)
						docol_alpha_dst_out_div
						    (vis, scol[x], sa[x],
						     dcol + x, da + x);
					break;
				case BUF_BLEND_TOP:
					for (x = 0; x < w; x++)
						docol_alpha_top_div(vis,
								    scol
								    [x],
								    sa[x],
								    dcol +
								    x,
								    da +
								    x);
					break;
				case BUF_BLEND_BOTTOM:
					for (x = 0; x < w; x++)
						docol_alpha_bottom_div(vis,
								       scol
								       [x],
								       sa
								       [x],
								       dcol
								       + x,
								       da +
								       x);
					break;
				case BUF_BLEND_XOR:
					for (x = 0; x < w; x++)
						docol_alpha_xor_div(vis,
								    scol
								    [x],
								    sa[x],
								    dcol +
								    x,
								    da +
								    x);
					break;
				case BUF_BLEND_PLUS:
					for (x = 0; x < w; x++)
						docol_alpha_plus_div(vis,
								     scol
								     [x],
								     sa[x],
								     dcol +
								     x,
								     da +
								     x);
					break;
				default:
					for (x = 0; x < w; x++) {
						dcol[x] = scol[x];
						da[x] = sa[x];
					}
					break;
			} else
				switch (aflags & BUF_BLENDTYPE_MASK) {
				case BUF_BLEND_OVER:
					for (x = 0; x < w; x++)
						docol_alpha_over(vis,
								 scol[x],
								 sa[x],
								 dcol + x,
								 da + x);
					break;
				case BUF_BLEND_UNDER:
					for (x = 0; x < w; x++)
						docol_alpha_under(vis,
								  scol[x],
								  sa[x],
								  dcol + x,
								  da + x);
					break;
				case BUF_BLEND_SRC_IN:
					for (x = 0; x < w; x++)
						docol_alpha_in(vis,
							       scol[x],
							       sa[x],
							       dcol + x,
							       da + x);
					break;
				case BUF_BLEND_DST_IN:
					for (x = 0; x < w; x++)
						docol_alpha_dst_in(vis,
								   scol[x],
								   sa[x],
								   dcol +
								   x,
								   da + x);
					break;
				case BUF_BLEND_SRC_OUT:
					for (x = 0; x < w; x++)
						docol_alpha_out(vis,
								scol[x],
								sa[x],
								dcol + x,
								da + x);
					break;
				case BUF_BLEND_DST_OUT:
					for (x = 0; x < w; x++)
						docol_alpha_dst_out(vis,
								    scol
								    [x],
								    sa[x],
								    dcol +
								    x,
								    da +
								    x);
					break;
				case BUF_BLEND_TOP:
					for (x = 0; x < w; x++)
						docol_alpha_top(vis,
								scol[x],
								sa[x],
								dcol + x,
								da + x);
					break;
				case BUF_BLEND_BOTTOM:
					for (x = 0; x < w; x++)
						docol_alpha_bottom(vis,
								   scol[x],
								   sa[x],
								   dcol +
								   x,
								   da + x);
					break;
				case BUF_BLEND_XOR:
					for (x = 0; x < w; x++)
						docol_alpha_xor(vis,
								scol[x],
								sa[x],
								dcol + x,
								da + x);
					break;
				case BUF_BLEND_PLUS:
					for (x = 0; x < w; x++)
						docol_alpha_plus(vis,
								 scol[x],
								 sa[x],
								 dcol + x,
								 da + x);
					break;
				default:
					for (x = 0; x < w; x++) {
						dcol[x] = scol[x];
						da[x] = sa[x];
					}
					break;
				}
			vis->opcolor->packcolors(vis, dpix, dcol, w);
			LIBGGI_BUFEXT(vis)->old_opdraw->puthline(vis, dx,
								 dy + y, w,
								 dpix);
			if (!(aflags & BUF_DISPOSE))
				stops->mem2storage(ststate, (size_t) dx,
						   (size_t) (dy + y), 0,
						   da, 1, (size_t)(w), 1);
		}

	free(spix);
	free(dpix);
	free(scol);
	free(dcol);
	free(sa);
	free(da);
	return 0;
}
