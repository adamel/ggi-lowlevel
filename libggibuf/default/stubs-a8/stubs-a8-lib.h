/* $Id: stubs-a8-lib.h,v 1.16 2004/01/25 14:52:50 cegger Exp $
******************************************************************************

   Inlines and typedefs for stubs version of emulated alpha/z support.

   Copyright (C) 2001 Brian S. Julin [bri@tull.umassp.edu]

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

#include "config.h"
#include <ggi/internal/buf.h>
#include <ggi/internal/ggi-dl.h>

#include "../common/a8-lib.h"


/* For pixel.c and pixela.c */

#define A8_COMMON_DECLS \
bufpriv			*priv;	 \
ggi_ll_stops_t		stops;	 \
ggi_ll_ststate_t	ststate; \
enum ggiBuf_flags	aflags;	 \
ggiBuf_t abuf

#define A_COMMON_INIT \
priv = LIBGGI_BUFEXT(vis);		\
abuf = priv->abuf;			\
aflags = (GGI_LL_MATHGC(abuf))->math;	\
stops = GGI_LL_STOPS(abuf);		\
ststate = GGI_LL_STSTATE(abuf);


static inline ggi_pixel calc_pixel(ggi_visual * vis, int x, int y,
				   ggi_pixel s, ggi_pixel d)
{
	A8_COMMON_DECLS;
	uint8_t sa, da;

	A_COMMON_INIT;

	stops->storage2mem(ststate, (size_t) (x), (size_t) (y),
			   (size_t)(0), &da, (size_t)(1),
			   (size_t)(1), (size_t)(1));
	sa = (GGI_LL_GC(abuf))->fgsrc;

	if (!(aflags & BUF_BLEND_POSTDIV))
		goto switch2;

	switch (aflags & BUF_BLENDTYPE_MASK) {
	case BUF_BLEND_OVER:
		dopix_alpha_over_div(vis, s, sa, &d, &da);
		break;
	case BUF_BLEND_UNDER:
		dopix_alpha_under_div(vis, s, sa, &d, &da);
		break;
	case BUF_BLEND_SRC_IN:
		dopix_alpha_in_div(vis, s, sa, &d, &da);
		break;
	case BUF_BLEND_DST_IN:
		dopix_alpha_dst_in_div(vis, s, sa, &d, &da);
		break;
	case BUF_BLEND_SRC_OUT:
		dopix_alpha_out_div(vis, s, sa, &d, &da);
		break;
	case BUF_BLEND_DST_OUT:
		dopix_alpha_dst_out_div(vis, s, sa, &d, &da);
		break;
	case BUF_BLEND_TOP:
		dopix_alpha_top_div(vis, s, sa, &d, &da);
		break;
	case BUF_BLEND_BOTTOM:
		dopix_alpha_bottom_div(vis, s, sa, &d, &da);
		break;
	case BUF_BLEND_XOR:
		dopix_alpha_xor_div(vis, s, sa, &d, &da);
		break;
	case BUF_BLEND_PLUS:
		dopix_alpha_plus_div(vis, s, sa, &d, &da);
		break;
	default:
		d = s;
		da = sa;
		break;
	}

	goto finish;

      switch2:

	switch (aflags & BUF_BLENDTYPE_MASK) {
	case BUF_BLEND_OVER:
		dopix_alpha_over(vis, s, sa, &d, &da);
		break;
	case BUF_BLEND_UNDER:
		dopix_alpha_under(vis, s, sa, &d, &da);
		break;
	case BUF_BLEND_SRC_IN:
		dopix_alpha_in(vis, s, sa, &d, &da);
		break;
	case BUF_BLEND_DST_IN:
		dopix_alpha_dst_in(vis, s, sa, &d, &da);
		break;
	case BUF_BLEND_SRC_OUT:
		dopix_alpha_out(vis, s, sa, &d, &da);
		break;
	case BUF_BLEND_DST_OUT:
		dopix_alpha_dst_out(vis, s, sa, &d, &da);
		break;
	case BUF_BLEND_TOP:
		dopix_alpha_top(vis, s, sa, &d, &da);
		break;
	case BUF_BLEND_BOTTOM:
		dopix_alpha_bottom(vis, s, sa, &d, &da);
		break;
	case BUF_BLEND_XOR:
		dopix_alpha_xor(vis, s, sa, &d, &da);
		break;
	case BUF_BLEND_PLUS:
		dopix_alpha_plus(vis, s, sa, &d, &da);
		break;
	default:
		d = s;
		da = sa;
		break;
	}

      finish:
	if (!(aflags & BUF_DISPOSE)) {
		stops->mem2storage(ststate, (size_t) (x), (size_t) (y),
				   (size_t)(0), &da, (size_t)(1),
				   (size_t)(1), (size_t)(1));
	}
	return d;
}

/* For copybox.c and crossblit.c */

static inline size_t pack_size(ggi_visual * vis, int n)
{
    unsigned int bpp, r;
    bpp = GT_SIZE(LIBGGI_MODE(vis)->graphtype);
    r = ((bpp * n) % 8 > 0) ? 1 : 0;
    return (bpp * n) / 8 + r;
}

static inline void blend1(ggi_visual * vis, enum ggiBuf_flags aflags,
			  ggi_color * scol, ggi_color * dcol,
			  uint8_t sa, uint8_t * da, int w)
{
    int x;
    if (aflags & BUF_BLEND_POSTDIV)
	switch (aflags & BUF_BLENDTYPE_MASK) {
	case BUF_BLEND_OVER:
	    for (x = 0; x < w; x++)
		docol_alpha_over_div(vis, scol[x], sa, dcol + x, da + x);
	    break;
	case BUF_BLEND_UNDER:
	    for (x = 0; x < w; x++)
		docol_alpha_under_div(vis, scol[x], sa, dcol + x, da + x);
	    break;
	case BUF_BLEND_SRC_IN:
	    for (x = 0; x < w; x++)
		docol_alpha_in_div(vis, scol[x], sa, dcol + x, da + x);
	    break;
	case BUF_BLEND_DST_IN:
	    for (x = 0; x < w; x++)
		docol_alpha_dst_in_div(vis, scol[x], sa, dcol + x, da + x);
	    break;
	case BUF_BLEND_SRC_OUT:
	    for (x = 0; x < w; x++)
		docol_alpha_out_div(vis, scol[x], sa, dcol + x, da + x);
	    break;
	case BUF_BLEND_DST_OUT:
	    for (x = 0; x < w; x++)
		docol_alpha_dst_out_div(vis, scol[x], sa,
					dcol + x, da + x);
	    break;
	case BUF_BLEND_TOP:
	    for (x = 0; x < w; x++)
		docol_alpha_top_div(vis, scol[x], sa, dcol + x, da + x);
	    break;
	case BUF_BLEND_BOTTOM:
	    for (x = 0; x < w; x++)
		docol_alpha_bottom_div(vis, scol[x], sa, dcol + x, da + x);
	    break;
	case BUF_BLEND_XOR:
	    for (x = 0; x < w; x++)
		docol_alpha_xor_div(vis, scol[x], sa, dcol + x, da + x);
	    break;
	case BUF_BLEND_PLUS:
	    for (x = 0; x < w; x++)
		docol_alpha_plus_div(vis, scol[x], sa, dcol + x, da + x);
	    break;
	default:
	    for (x = 0; x < w; x++) {
		dcol[x] = scol[x];
		da[x] = sa;
	    }
	    break;
    } else
	switch (aflags & BUF_BLENDTYPE_MASK) {
	case BUF_BLEND_OVER:
	    for (x = 0; x < w; x++)
		docol_alpha_over(vis, scol[x], sa, dcol + x, da + x);
	    break;
	case BUF_BLEND_UNDER:
	    for (x = 0; x < w; x++)
		docol_alpha_under(vis, scol[x], sa, dcol + x, da + x);
	    break;
	case BUF_BLEND_SRC_IN:
	    for (x = 0; x < w; x++)
		docol_alpha_in(vis, scol[x], sa, dcol + x, da + x);
	    break;
	case BUF_BLEND_DST_IN:
	    for (x = 0; x < w; x++)
		docol_alpha_dst_in(vis, scol[x], sa, dcol + x, da + x);
	    break;
	case BUF_BLEND_SRC_OUT:
	    for (x = 0; x < w; x++)
		docol_alpha_out(vis, scol[x], sa, dcol + x, da + x);
	    break;
	case BUF_BLEND_DST_OUT:
	    for (x = 0; x < w; x++)
		docol_alpha_dst_out(vis, scol[x], sa, dcol + x, da + x);
	    break;
	case BUF_BLEND_TOP:
	    for (x = 0; x < w; x++)
		docol_alpha_top(vis, scol[x], sa, dcol + x, da + x);
	    break;
	case BUF_BLEND_BOTTOM:
	    for (x = 0; x < w; x++)
		docol_alpha_bottom(vis, scol[x], sa, dcol + x, da + x);
	    break;
	case BUF_BLEND_XOR:
	    for (x = 0; x < w; x++)
		docol_alpha_xor(vis, scol[x], sa, dcol + x, da + x);
	    break;
	case BUF_BLEND_PLUS:
	    for (x = 0; x < w; x++)
		docol_alpha_plus(vis, scol[x], sa, dcol + x, da + x);
	    break;
	default:
	    for (x = 0; x < w; x++) {
		dcol[x] = scol[x];
		da[x] = sa;
	    }
	    break;
	}
}

static inline void blend(ggi_visual * vis, enum ggiBuf_flags aflags,
			 ggi_color * scol, ggi_color * dcol,
			 uint8_t * sa, uint8_t * da, int w)
{
    int x;
    if (aflags & BUF_BLEND_POSTDIV)
	switch (aflags & BUF_BLENDTYPE_MASK) {
	case BUF_BLEND_OVER:
	    for (x = 0; x < w; x++)
		docol_alpha_over_div(vis, scol[x], sa[x],
				     dcol + x, da + x);
	    break;
	case BUF_BLEND_UNDER:
	    for (x = 0; x < w; x++)
		docol_alpha_under_div(vis, scol[x], sa[x],
				      dcol + x, da + x);
	    break;
	case BUF_BLEND_SRC_IN:
	    for (x = 0; x < w; x++)
		docol_alpha_in_div(vis, scol[x], sa[x], dcol + x, da + x);
	    break;
	case BUF_BLEND_DST_IN:
	    for (x = 0; x < w; x++)
		docol_alpha_dst_in_div(vis, scol[x], sa[x],
				       dcol + x, da + x);
	    break;
	case BUF_BLEND_SRC_OUT:
	    for (x = 0; x < w; x++)
		docol_alpha_out_div(vis, scol[x], sa[x], dcol + x, da + x);
	    break;
	case BUF_BLEND_DST_OUT:
	    for (x = 0; x < w; x++)
		docol_alpha_dst_out_div(vis, scol[x],
					sa[x], dcol + x, da + x);
	    break;
	case BUF_BLEND_TOP:
	    for (x = 0; x < w; x++)
		docol_alpha_top_div(vis, scol[x], sa[x], dcol + x, da + x);
	    break;
	case BUF_BLEND_BOTTOM:
	    for (x = 0; x < w; x++)
		docol_alpha_bottom_div(vis, scol[x], sa[x],
				       dcol + x, da + x);
	    break;
	case BUF_BLEND_XOR:
	    for (x = 0; x < w; x++)
		docol_alpha_xor_div(vis, scol[x], sa[x], dcol + x, da + x);
	    break;
	case BUF_BLEND_PLUS:
	    for (x = 0; x < w; x++)
		docol_alpha_plus_div(vis, scol[x], sa[x],
				     dcol + x, da + x);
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
		docol_alpha_over(vis, scol[x], sa[x], dcol + x, da + x);
	    break;
	case BUF_BLEND_UNDER:
	    for (x = 0; x < w; x++)
		docol_alpha_under(vis, scol[x], sa[x], dcol + x, da + x);
	    break;
	case BUF_BLEND_SRC_IN:
	    for (x = 0; x < w; x++)
		docol_alpha_in(vis, scol[x], sa[x], dcol + x, da + x);
	    break;
	case BUF_BLEND_DST_IN:
	    for (x = 0; x < w; x++)
		docol_alpha_dst_in(vis, scol[x], sa[x], dcol + x, da + x);
	    break;
	case BUF_BLEND_SRC_OUT:
	    for (x = 0; x < w; x++)
		docol_alpha_out(vis, scol[x], sa[x], dcol + x, da + x);
	    break;
	case BUF_BLEND_DST_OUT:
	    for (x = 0; x < w; x++)
		docol_alpha_dst_out(vis, scol[x], sa[x], dcol + x, da + x);
	    break;
	case BUF_BLEND_TOP:
	    for (x = 0; x < w; x++)
		docol_alpha_top(vis, scol[x], sa[x], dcol + x, da + x);
	    break;
	case BUF_BLEND_BOTTOM:
	    for (x = 0; x < w; x++)
		docol_alpha_bottom(vis, scol[x], sa[x], dcol + x, da + x);
	    break;
	case BUF_BLEND_XOR:
	    for (x = 0; x < w; x++)
		docol_alpha_xor(vis, scol[x], sa[x], dcol + x, da + x);
	    break;
	case BUF_BLEND_PLUS:
	    for (x = 0; x < w; x++)
		docol_alpha_plus(vis, scol[x], sa[x], dcol + x, da + x);
	    break;
	default:
	    for (x = 0; x < w; x++) {
		dcol[x] = scol[x];
		da[x] = sa[x];
	    }
	    break;
	}
}


ggifunc_drawpixel_nc GGI_stubs_a8_drawpixel_nc;
ggifunc_drawpixel GGI_stubs_a8_drawpixel;
ggifunc_putpixel_nc GGI_stubs_a8_putpixel_nc;
ggifunc_putpixel GGI_stubs_a8_putpixel;

ggifunc_drawpixel_nc GGI_stubs_a8_drawpixel_nca;
ggifunc_drawpixel GGI_stubs_a8_drawpixela;
ggifunc_putpixel_nc GGI_stubs_a8_putpixel_nca;
ggifunc_putpixel GGI_stubs_a8_putpixela;

ggifunc_copybox GGI_stubs_a8_copybox;
ggifunc_crossblit GGI_stubs_a8_crossblit;
