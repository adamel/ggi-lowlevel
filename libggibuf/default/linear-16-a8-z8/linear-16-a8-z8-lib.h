/* $Id: linear-16-a8-z8-lib.h,v 1.7 2003/12/09 18:41:50 cegger Exp $
******************************************************************************

   Inlines and typedefs for linear version of emulated alpha/z support.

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

#warning not sure how to make this work
#if 0
/* color maping/unmaping stolen from libggi/default/color/color.c */

#define DOSHIFT(val, shift)  \
	(((shift) >= 0) ? (val) << (shift) : (val) >> -(shift))

ggi_pixel
mapcolor(ggi_visual *vis, ggi_color *col)
{
	ggi_pixel ret;
	color_truepriv *priv = vis->colorpriv;

	ret =  (DOSHIFT(col->r, priv->red_map) & 
		 priv->red_mask) |
		(DOSHIFT(col->g, priv->green_map) & 
		 priv->green_mask) |
		(DOSHIFT(col->b, priv->blue_map) & 
		 priv->blue_mask);

	return ret;
}


int unmappixel(ggi_visual *vis, ggi_pixel pixel, 
				   ggi_color *col)
{
	color_truepriv *priv = vis->colorpriv;

	col->r = DOSHIFT(pixel & priv->red_mask,
			 priv->red_unmap);
	col->r |= col->r >> priv->red_nbits;
	col->r |= col->r >> (priv->red_nbits << 1);
	col->g = DOSHIFT(pixel & priv->green_mask,
			 priv->green_unmap);
	col->g |= col->g >> priv->green_nbits;
	col->g |= col->g >> (priv->green_nbits << 1);
	col->b = DOSHIFT(pixel & priv->blue_mask,
			 priv->blue_unmap);
	col->b |= col->b >> priv->blue_nbits;
	col->b |= col->b >> (priv->blue_nbits << 1);

	return 0;
}
#endif /* 0 */



/* For pixel.c and pixela.c */

static inline ggi_pixel
calc_pixel(ggi_visual *vis, int x, int y, 
           ggi_pixel s, ggi_pixel d)
{
	bufpriv *priv;
	uint8_t z, defz, sa, da, dstz;
	enum ggiBuf_flags aflags, zflags;
	ggiBuf_t zbuf, abuf;
        ggi_ll_stops_t   zstops, astops;
        ggi_ll_ststate_t zststate, aststate;

	priv = LIBGGI_BUFEXT(vis);
	abuf = priv->abuf;
	zbuf = priv->zbuf;

	zstops = GGI_LL_STOPS(zbuf);
        zststate = GGI_LL_STSTATE(zbuf);
        zflags = (GGI_LL_MATHGC(zbuf))->math;

        astops = GGI_LL_STOPS(abuf);
        aststate = GGI_LL_STSTATE(abuf);

#warning functioncall overhead - take out and do own indexing
        zstops->storage2mem(zststate, (size_t)(x), (size_t)(y),
			0, &z, 1, 1, 1);
	defz = (GGI_LL_GC(zbuf))->fgsrc;

	dstz = z;
	switch (zflags & BUF_CMP_MASK) {
	case BUF_CMP_EQ:
	  z = (defz == z);
	  break;
	case BUF_CMP_LT:
	  z = (defz < z);
	  break;
	case BUF_CMP_GT:
	  z = (defz > z);
	  break;
	case BUF_CMP_LTE:
	  z = (defz <= z);
	  break;
	case BUF_CMP_GTE:
	  z = (defz >= z);
	  break;
	default:
	  z = 1;
	  break;
	}

	aflags = (GGI_LL_MATHGC(abuf))->math;
	if (!z) { 
	  if (!(aflags & BUF_BLEND_ALT)) {
	    return d;
	  }
	  aflags >>= BUF_ALTBLEND_SHIFT;
	} else {
	  dstz = defz;
	}
	if (!(aflags & BUF_BLEND_POSTDIV)) goto switch2;

#warning functioncall overhead - take out and do own indexing
        astops->storage2mem(aststate, (size_t)(x), (size_t)(y),
			0, &da, 1, 1, 1);
	sa = (GGI_LL_GC(abuf))->fgsrc;

	switch(aflags & BUF_BLENDTYPE_MASK) {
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

        astops->storage2mem(aststate, (size_t)(x), (size_t)(y),
			0, &da, 1, 1, 1);
	sa = (GGI_LL_GC(abuf))->fgsrc;

	switch(aflags & BUF_BLENDTYPE_MASK) {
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
		astops->mem2storage(aststate, (size_t)(x), (size_t)(y),
				0, &da, 1, 1, 1);
	}
	if (!(zflags & BUF_DISPOSE)) {
		zstops->mem2storage(zststate, (size_t)(x), (size_t)(y),
				0, &dstz, 1, 1, 1);
	}
	return d;
}


ggifunc_drawpixel_nc    GGI_linear_16_a8_z8_drawpixel_nc;
ggifunc_drawpixel       GGI_linear_16_a8_z8_drawpixel;
ggifunc_putpixel_nc     GGI_linear_16_a8_z8_putpixel_nc;
ggifunc_putpixel        GGI_linear_16_a8_z8_putpixel;

ggifunc_drawpixel_nc    GGI_linear_16_a8_z8_drawpixel_nca;
ggifunc_drawpixel       GGI_linear_16_a8_z8_drawpixela;
ggifunc_putpixel_nc     GGI_linear_16_a8_z8_putpixel_nca;
ggifunc_putpixel        GGI_linear_16_a8_z8_putpixela;

ggifunc_drawhline_nc    GGI_linear_16_a8_z8_drawhline_nc;
ggifunc_drawhline       GGI_linear_16_a8_z8_drawhline;
ggifunc_puthline        GGI_linear_16_a8_z8_puthline;
ggifunc_gethline        GGI_linear_16_a8_z8_gethline;

ggifunc_drawvline_nc    GGI_linear_16_a8_z8_drawvline_nc;
ggifunc_drawvline       GGI_linear_16_a8_z8_drawvline;
ggifunc_putvline        GGI_linear_16_a8_z8_putvline;
ggifunc_getvline        GGI_linear_16_a8_z8_getvline;

ggifunc_drawbox         GGI_linear_16_a8_z8_drawbox;
ggifunc_putbox          GGI_linear_16_a8_z8_putbox;
ggifunc_copybox         GGI_linear_16_a8_z8_copybox;

