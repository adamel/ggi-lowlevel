/* $Id: stubs-a8-lib.h,v 1.5 2003/04/23 05:37:47 cegger Exp $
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

static inline void do_alpha_over_div(ggi_visual *vis,
				     ggi_pixel srcp, ggi_bufval srca,
				     ggi_pixel *dstp_p, uint8 *dsta_p)
{
	uint32_t term1, term2, term3;
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (0xFF - srca) * *dsta_p;

	term2 = srca * 0xFF + term1;  /* == 0xFFFF * resultant alpha */

	if (term2 == 0) return;	     /* Punt! Both transparent. */

	term3 = 	             /* == 0xFFFF * unadjusted resultant r */
	  (uint32)dst.r * term1 + (uint32)srca * src.r * 0xFF;
	dst.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 0xFFFF * unadjusted resultant g */
	  (uint32)dst.g * term1 + (uint32)srca * src.g * 0xFF;
	dst.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 0xFFFF * unadjusted resultant b */
	  (uint32)dst.b * term1 + (uint32)srca * src.b * 0xFF;
	dst.b = term3/term2;         /* == adjusted resultant red */

	*dsta_p = term2/0xFF;

	*dstp_p = ggiMapColor(vis, &dst);
}

static inline void do_alpha_over(ggi_visual *vis,
				 ggi_pixel srcp, ggi_bufval srca,
				 ggi_pixel *dstp_p, uint8 *dsta_p)
{
	uint32_t term1, term2;
	ggi_color src, dst;


	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (0xFF - srca) * *dsta_p;

	term2 = srca * 0xFF + term1;  /* == 0xFFFF * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	dst.r = ((uint32)dst.r * term1 + (uint32)srca * src.r * 0xFF)/0xFFFF;
	dst.g = ((uint32)dst.g * term1 + (uint32)srca * src.g * 0xFF)/0xFFFF;
	dst.b = ((uint32)dst.b * term1 + (uint32)srca * src.b * 0xFF)/0xFFFF;

	*dsta_p = term2/0xFF;
	
	*dstp_p = ggiMapColor(vis, &dst);
}


static inline void do_alpha_under_div(ggi_visual *vis,
				      ggi_pixel srcp, ggi_bufval srca,
				      ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int dsta;
	uint32_t term1, term2, term3;
	ggi_color src, dst;

	dsta = *dsta_p;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (0xFF - dsta) * srca;

	term2 = dsta * 0xFF + term1;  /* == 0xFFFF * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	term3 = 	             /* == 0xFFFF * unadjusted resultant red */
	  (uint32)src.r * term1 + (uint32)dsta * dst.r * 0xFF;
	src.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 0xFFFF * unadjusted resultant red */
	  (uint32)src.g * term1 + (uint32)dsta * dst.g * 0xFF;
	src.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 0xFFFF * unadjusted resultant red */
	  (uint32)src.b * term1 + (uint32)dsta * dst.b * 0xFF;
	src.b = term3/term2;         /* == adjusted resultant red */

	*dsta_p = term2/0xFF;

	*dstp_p = ggiMapColor(vis, &src);
}


static inline void do_alpha_under(ggi_visual *vis,
				  ggi_pixel srcp, ggi_bufval srca,
				  ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int dsta;
	uint32_t term1, term2;
	ggi_color src, dst;

	dsta = *dsta_p;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (0xFF - dsta) * srca;

	term2 = dsta * 0xFF + term1;  /* == 0xFFFF * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	src.r = ((uint32)src.r * term1 + (uint32)dsta * dst.r * 0xFF)/0xFFFF;
	src.g = ((uint32)src.g * term1 + (uint32)dsta * dst.g * 0xFF)/0xFFFF;
	src.b = ((uint32)src.b * term1 + (uint32)dsta * dst.b * 0xFF)/0xFFFF;

	*dsta_p = term2/0xFF;

	*dstp_p = ggiMapColor(vis, &src);
}

static inline void do_alpha_in_div(ggi_visual *vis,
				   ggi_pixel srcp, ggi_bufval srca,
				   ggi_pixel *dstp_p, uint8 *dsta_p)
{
	uint32 term1;
	ggi_color src;

	ggiUnmapPixel(vis, srcp, &src);

	term1 = *dsta_p * srca;	     /* == 0xFFFF * resultant alpha */
	if (!term1) {
	  src.r = src.g = src.b = 0;
	  *dsta_p = 0;
	} else {
	  *dsta_p = term1/0xFF;
	}

	*dstp_p = ggiMapColor(vis, &src);
}

static inline void do_alpha_in(ggi_visual *vis,
			       ggi_pixel srcp, ggi_bufval srca,
			       ggi_pixel *dstp_p, uint8 *dsta_p)
{
	uint32 term1;
	ggi_color src;

	ggiUnmapPixel(vis, srcp, &src);

	term1 = *dsta_p * srca;	     /* == 0xFFFF * resultant alpha */
	src.r = term1 * src.r / 0xFFFF;
	src.g = term1 * src.g / 0xFFFF;
	src.b = term1 * src.b / 0xFFFF;
	*dsta_p = term1/0xFF;

	*dstp_p = ggiMapColor(vis, &src);
}

static inline void do_alpha_dst_in_div(ggi_visual *vis,
				   ggi_pixel srcp, ggi_bufval srca,
				   ggi_pixel *dstp_p, uint8 *dsta_p)
{
	uint32 term1;
	ggi_color dst;

	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = srca * *dsta_p;	     /* == 0xFFFF * resultant alpha */
	if (!term1) {
	  dst.r = dst.g = dst.b = 0;
	  *dsta_p = 0;
	} else {
	  *dsta_p = term1/0xFF;
	}


	*dstp_p = ggiMapColor(vis, &dst);

}

static inline void do_alpha_dst_in(ggi_visual *vis,
				   ggi_pixel srcp, ggi_bufval srca,
				   ggi_pixel *dstp_p, uint8 *dsta_p)
{
	uint32 term1;
	ggi_color dst;

	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = srca * *dsta_p;	     /* == 0xFFFF * resultant alpha */
	dst.r = term1 * dst.r / 0xFFFF;
	dst.g = term1 * dst.g / 0xFFFF;
	dst.b = term1 * dst.b / 0xFFFF;
	*dsta_p = term1/0xFF;

	*dstp_p = ggiMapColor(vis, &dst);
}

static inline void do_alpha_out_div(ggi_visual *vis,
				    ggi_pixel srcp, ggi_bufval srca,
				    ggi_pixel *dstp_p, uint8 *dsta_p)
{
	uint32 term1;
	ggi_color src;

	ggiUnmapPixel(vis, srcp, &src);

	term1 = (0xFF - *dsta_p) * srca;	     /* == 0xFFFF * resultant alpha */
	if (!term1) {
	  src.r = src.g = src.b = 0;
	  *dsta_p = 0;
	} else {
	  *dsta_p = term1/0xFF;
	}

	*dstp_p = ggiMapColor(vis, &src);
}

static inline void do_alpha_out(ggi_visual *vis,
				ggi_pixel srcp, ggi_bufval srca,
				ggi_pixel *dstp_p, uint8 *dsta_p)
{
	uint32 term1;
	ggi_color src;

	ggiUnmapPixel(vis, srcp, &src);

	term1 = (0xFF - *dsta_p) * srca;	     /* == 0xFFFF * resultant alpha */
	src.r = term1 * src.r / 0xFFFF;
	src.g = term1 * src.g / 0xFFFF;
	src.b = term1 * src.b / 0xFFFF;
	*dsta_p = term1/0xFF;

	*dstp_p = ggiMapColor(vis, &src);
}

static inline void do_alpha_dst_out_div(ggi_visual *vis,
					ggi_pixel srcp, ggi_bufval srca,
					ggi_pixel *dstp_p, uint8 *dsta_p)
{
	uint32 term1;
	ggi_color dst;

	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (0xFF - srca) * *dsta_p;	     /* == 0xFFFF * resultant alpha */
	if (!term1) {
	  dst.r = dst.g = dst.b = 0;
	  *dsta_p = 0;
	} else {
	  *dsta_p = term1/0xFF;
	}

	*dstp_p = ggiMapColor(vis, &dst);
}

static inline void do_alpha_dst_out(ggi_visual *vis,
				    ggi_pixel srcp, ggi_bufval srca,
				    ggi_pixel *dstp_p, uint8 *dsta_p)
{
	uint32 term1;
	ggi_color dst;

	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (0xFF - srca) * *dsta_p;	     /* == 0xFFFF * resultant alpha */
	dst.r = term1 * dst.r / 0xFFFF;
	dst.g = term1 * dst.g / 0xFFFF;
	dst.b = term1 * dst.b / 0xFFFF;

	*dsta_p = term1/0xFF;

	*dstp_p = ggiMapColor(vis, &dst);
}

static inline void do_alpha_top_div(ggi_visual *vis,
				    ggi_pixel srcp, ggi_bufval srca,
				    ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int dsta;
	uint32_t term1, term2, term3;
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	dsta = *dsta_p;

	term1 = (0xFF - srca) * dsta;

	term2 = srca * dsta + term1;  /* == 0xFFFF * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	term3 = 	             /* == 0xFFFF * unadjusted resultant red */
	  (uint32)dst.r * term1 + (uint32)srca * src.r * dsta;
	dst.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 0xFFFF * unadjusted resultant red */
	  (uint32)dst.g * term1 + (uint32)srca * src.g * dsta;
	dst.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 0xFFFF * unadjusted resultant red */
	  (uint32)dst.b * term1 + (uint32)srca * src.b * dsta;
	dst.b = term3/term2;         /* == adjusted resultant red */

	*dsta_p = term2/0xFF;

	*dstp_p = ggiMapColor(vis, &dst);
}

static inline void do_alpha_top(ggi_visual *vis,
				ggi_pixel srcp, ggi_bufval srca,
				ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int dsta;
	uint32_t term1, term2;
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);
	
	dsta = *dsta_p;
	
	term1 = (0xFF - srca) * dsta;
	
	term2 = srca * dsta + term1;  /* == 0xFFFF * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */
	
	dst.r = ((uint32)dst.r * term1 + (uint32)srca * src.r * dsta)/0xFFFF;
	dst.g = ((uint32)dst.g * term1 + (uint32)srca * src.g * dsta)/0xFFFF;
	dst.b = ((uint32)dst.b * term1 + (uint32)srca * src.b * dsta)/0xFFFF;
	
	*dsta_p = term2/0xFF;
	
	*dstp_p = ggiMapColor(vis, &dst);
}


static inline void do_alpha_bottom_div(ggi_visual *vis,
				       ggi_pixel srcp, ggi_bufval srca,
				       ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int dsta;
	uint32_t term1, term2, term3;
	ggi_color src, dst;

	dsta = *dsta_p;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (0xFF - dsta) * srca;

	term2 = dsta * srca + term1;  /* == 0xFFFF * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	term3 = 	             /* == 0xFFFF * unadjusted resultant red */
	  (uint32)src.r * term1 + (uint32)dsta * dst.r * srca;
	src.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 0xFFFF * unadjusted resultant red */
	  (uint32)src.g * term1 + (uint32)dsta * dst.g * srca;
	src.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 0xFFFF * unadjusted resultant red */
	  (uint32)src.b * term1 + (uint32)dsta * dst.b * srca;
	src.b = term3/term2;         /* == adjusted resultant red */

	*dsta_p = term2/0xFF;

	*dstp_p = ggiMapColor(vis, &src);
}


static inline void do_alpha_bottom(ggi_visual *vis,
				   ggi_pixel srcp, ggi_bufval srca,
				   ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int dsta;
	uint32_t term1, term2;
	ggi_color src, dst;

	dsta = *dsta_p;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (0xFF - dsta) * srca;

	term2 = dsta * srca + term1;  /* == 0xFFFF * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	src.r = ((uint32)src.r * term1 + (uint32)dsta * dst.r * srca)/0xFFFF;
	src.g = ((uint32)src.g * term1 + (uint32)dsta * dst.g * srca)/0xFFFF;
	src.b = ((uint32)src.b * term1 + (uint32)dsta * dst.b * srca)/0xFFFF;

	*dsta_p = term2/0xFF;

	*dstp_p = ggiMapColor(vis, &src);
}

static inline void do_alpha_xor_div(ggi_visual *vis,
				    ggi_pixel srcp, ggi_bufval srca,
				    ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int _dsta;
	uint32_t term1, term2, term3;
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (0xFF - srca) * *dsta_p;
	_dsta = (0xFF - *dsta_p);

	term2 = srca * _dsta + term1; /* == 0xFFFF * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	term3 = 	             /* == 0xFFFF * unadjusted resultant red */
	  (uint32)dst.r * term1 + (uint32)srca * src.r * _dsta;
	dst.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 0xFFFF * unadjusted resultant red */
	  (uint32)dst.g * term1 + (uint32)srca * src.g * _dsta;
	dst.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 0xFFFF * unadjusted resultant red */
	  (uint32)dst.b * term1 + (uint32)srca * src.b * _dsta;
	dst.b = term3/term2;         /* == adjusted resultant red */

	*dsta_p = term2/0xFF;

	*dstp_p = ggiMapColor(vis, &dst);
}

static inline void do_alpha_xor(ggi_visual *vis,
				ggi_pixel srcp, ggi_bufval srca,
				ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int _dsta;
	uint32_t term1, term2;
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (0xFF - srca) * *dsta_p;
	_dsta = (0xFF - *dsta_p);

	term2 = srca * _dsta + term1; /* == 0xFFFF * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	dst.r = ((uint32)dst.r * term1 + (uint32)srca * src.r * _dsta)/0xFFFF;
	dst.g = ((uint32)dst.g * term1 + (uint32)srca * src.g * _dsta)/0xFFFF;
	dst.b = ((uint32)dst.b * term1 + (uint32)srca * src.b * _dsta)/0xFFFF;

	*dsta_p = term2/0xFF;
	
	*dstp_p = ggiMapColor(vis, &dst);
}

static inline void do_alpha_plus_div(ggi_visual *vis,
				     ggi_pixel srcp, ggi_bufval srca,
				     ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int _dsta;
	uint32_t term1, term2, term3;
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (0xFF - srca) * *dsta_p;
	_dsta = (0xFF - *dsta_p);

	term2 = srca * _dsta + term1; /* == 0xFFFF * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	term3 = 	             /* == 0xFFFF * unadjusted resultant red */
	  (uint32)dst.r * term1 + (uint32)srca * src.r * _dsta;
	dst.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 0xFFFF * unadjusted resultant red */
	  (uint32)dst.g * term1 + (uint32)srca * src.g * _dsta;
	dst.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 0xFFFF * unadjusted resultant red */
	  (uint32)dst.b * term1 + (uint32)srca * src.b * _dsta;
	dst.b = term3/term2;         /* == adjusted resultant red */

	*dsta_p = term2/0xFF;

	*dstp_p = ggiMapColor(vis, &dst);
}


static inline void do_alpha_plus(ggi_visual *vis,
				 ggi_pixel srcp, ggi_bufval srca,
				 ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int dsta;
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	dsta = *dsta_p;
	*dsta_p = dsta * srca / 0xFFFF;

	dst.r = ((uint32)dst.r * dsta + (uint32)src.r * srca)/0xFFFF;
	dst.g = ((uint32)dst.g * dsta + (uint32)src.g * srca)/0xFFFF;
	dst.b = ((uint32)dst.b * dsta + (uint32)src.b * srca)/0xFFFF;
	
	*dstp_p = ggiMapColor(vis, &dst);
}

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


static inline ggi_pixel calc_pixel(ggi_visual *vis, int x, int y, 
				   ggi_pixel s, ggi_pixel d)
{
	A8_COMMON_DECLS;
	uint8 sa, da;

	A_COMMON_INIT;

	stops->storage2mem(ststate, (size_t)(x), (size_t)(y),
			0, &da, 1, 1, 1);
	sa = (GGI_LL_GC(abuf))->fgsrc;
	
	if (!(aflags & BUF_BLEND_POSTDIV)) goto switch2;

	switch(aflags & BUF_BLENDTYPE_MASK) {
	case BUF_BLEND_OVER:
	  do_alpha_over_div(vis, s, sa, &d, &da);
	  break;
	case BUF_BLEND_UNDER:
	  do_alpha_under_div(vis, s, sa, &d, &da);
	  break;
	case BUF_BLEND_SRC_IN:
	  do_alpha_in_div(vis, s, sa, &d, &da);
	  break;
	case BUF_BLEND_DST_IN:
	  do_alpha_dst_in_div(vis, s, sa, &d, &da);
	  break;
	case BUF_BLEND_SRC_OUT:
	  do_alpha_out_div(vis, s, sa, &d, &da);
	  break;
	case BUF_BLEND_DST_OUT:
	  do_alpha_dst_out_div(vis, s, sa, &d, &da);
	  break;
	case BUF_BLEND_TOP:
	  do_alpha_top_div(vis, s, sa, &d, &da);
	  break;
	case BUF_BLEND_BOTTOM:
	  do_alpha_bottom_div(vis, s, sa, &d, &da);
	  break;
	case BUF_BLEND_XOR:
	  do_alpha_xor_div(vis, s, sa, &d, &da);
	  break;
	case BUF_BLEND_PLUS:
	  do_alpha_plus_div(vis, s, sa, &d, &da);
	  break;
	default:
	  d = s;
	  da = sa;
	  break;
	}

	goto finish;

 switch2:

	switch(aflags & BUF_BLENDTYPE_MASK) {
	case BUF_BLEND_OVER:
	  do_alpha_over(vis, s, sa, &d, &da);
	  break;
	case BUF_BLEND_UNDER:
	  do_alpha_under(vis, s, sa, &d, &da);
	  break;
	case BUF_BLEND_SRC_IN:
	  do_alpha_in(vis, s, sa, &d, &da);
	  break;
	case BUF_BLEND_DST_IN:
	  do_alpha_dst_in(vis, s, sa, &d, &da);
	  break;
	case BUF_BLEND_SRC_OUT:
	  do_alpha_out(vis, s, sa, &d, &da);
	  break;
	case BUF_BLEND_DST_OUT:
	  do_alpha_dst_out(vis, s, sa, &d, &da);
	  break;
	case BUF_BLEND_TOP:
	  do_alpha_top(vis, s, sa, &d, &da);
	  break;
	case BUF_BLEND_BOTTOM:
	  do_alpha_bottom(vis, s, sa, &d, &da);
	  break;
	case BUF_BLEND_XOR:
	  do_alpha_xor(vis, s, sa, &d, &da);
	  break;
	case BUF_BLEND_PLUS:
	  do_alpha_plus(vis, s, sa, &d, &da);
	  break;
	default:
	  d = s;
	  da = sa;
	  break;
	}

 finish:
	if (!(aflags & BUF_DISPOSE)) {
		stops->mem2storage(ststate, (size_t)(x), (size_t)(y),
				0, &da, 1, 1, 1);
	}
	return d;
}

/* For copybox.c and crossblit.c */

#define A8_COMMON_DECLS2 \
bufpriv			*spriv, *dpriv;	 \
ggi_ll_stops_t		sstops, dstops;	 \
ggi_ll_ststate_t	sststate, dststate; \
enum ggiBuf_flags	saflags, daflags;	 \
ggiBuf_t sabuf, dabuf

#define A_COMMON_INIT2 \
spriv = LIBGGI_BUFEXT(src);		\
sabuf = spriv->abuf;			\
saflags = (GGI_LL_MATHGC(sabuf))->math;	\
sstops = GGI_LL_STOPS(sabuf);		\
sststate = GGI_LL_STSTATE(sabuf);		\
dpriv = LIBGGI_BUFEXT(dst);		\
dabuf = dpriv->abuf;			\
daflags = (GGI_LL_MATHGC(dabuf))->math;	\
dstops = GGI_LL_STOPS(dabuf);		\
dststate = GGI_LL_STSTATE(dabuf);


static inline ggi_pixel calc_pixel2(ggi_visual *src, int sx, int sy, 
				    ggi_visual *dst, int dx, int dy, 
				    ggi_pixel s, ggi_pixel d)
{
	A8_COMMON_DECLS2;
	uint8 sa, da;

	A_COMMON_INIT2;

	dstops->storage2mem(dststate, (size_t)(dx), (size_t)(dy),
			0, &da, 1, 1, 1);
	if (saflags & BUF_PUTGET)
	  sstops->storage2mem(sststate, (size_t)(sx), (size_t)(sy),
			0, &sa, 1, 1, 1);
	else
	  sa = (GGI_LL_GC(dabuf))->fgsrc;
	
	if (!(daflags & BUF_BLEND_POSTDIV)) goto switch2;

	switch(daflags & BUF_BLENDTYPE_MASK) {
	case BUF_BLEND_OVER:
	  do_alpha_over_div(dst, s, sa, &d, &da);
	  break;
	case BUF_BLEND_UNDER:
	  do_alpha_under_div(dst, s, sa, &d, &da);
	  break;
	case BUF_BLEND_SRC_IN:
	  do_alpha_in_div(dst, s, sa, &d, &da);
	  break;
	case BUF_BLEND_DST_IN:
	  do_alpha_dst_in_div(dst, s, sa, &d, &da);
	  break;
	case BUF_BLEND_SRC_OUT:
	  do_alpha_out_div(dst, s, sa, &d, &da);
	  break;
	case BUF_BLEND_DST_OUT:
	  do_alpha_dst_out_div(dst, s, sa, &d, &da);
	  break;
	case BUF_BLEND_TOP:
	  do_alpha_top_div(dst, s, sa, &d, &da);
	  break;
	case BUF_BLEND_BOTTOM:
	  do_alpha_bottom_div(dst, s, sa, &d, &da);
	  break;
	case BUF_BLEND_XOR:
	  do_alpha_xor_div(dst, s, sa, &d, &da);
	  break;
	case BUF_BLEND_PLUS:
	  do_alpha_plus_div(dst, s, sa, &d, &da);
	  break;
	default:
	  d = s;
	  da = sa;
	  break;
	}

	goto finish;

 switch2:

	switch(daflags & BUF_BLENDTYPE_MASK) {
	case BUF_BLEND_OVER:
	  do_alpha_over(dst, s, sa, &d, &da);
	  break;
	case BUF_BLEND_UNDER:
	  do_alpha_under(dst, s, sa, &d, &da);
	  break;
	case BUF_BLEND_SRC_IN:
	  do_alpha_in(dst, s, sa, &d, &da);
	  break;
	case BUF_BLEND_DST_IN:
	  do_alpha_dst_in(dst, s, sa, &d, &da);
	  break;
	case BUF_BLEND_SRC_OUT:
	  do_alpha_out(dst, s, sa, &d, &da);
	  break;
	case BUF_BLEND_DST_OUT:
	  do_alpha_dst_out(dst, s, sa, &d, &da);
	  break;
	case BUF_BLEND_TOP:
	  do_alpha_top(dst, s, sa, &d, &da);
	  break;
	case BUF_BLEND_BOTTOM:
	  do_alpha_bottom(dst, s, sa, &d, &da);
	  break;
	case BUF_BLEND_XOR:
	  do_alpha_xor(dst, s, sa, &d, &da);
	  break;
	case BUF_BLEND_PLUS:
	  do_alpha_plus(dst, s, sa, &d, &da);
	  break;
	default:
	  d = s;
	  da = sa;
	  break;
	}

 finish:
	if (!(daflags & BUF_DISPOSE)) {
		dstops->mem2storage(dststate, (size_t)(dx), (size_t)(dy),
				0, &da, 1, 1, 1);
	}
	return d;
}


ggifunc_drawpixel_nc    GGI_stubs_a8_drawpixel_nc;
ggifunc_drawpixel       GGI_stubs_a8_drawpixel;
ggifunc_putpixel_nc     GGI_stubs_a8_putpixel_nc;
ggifunc_putpixel        GGI_stubs_a8_putpixel;

ggifunc_drawpixel_nc    GGI_stubs_a8_drawpixel_nca;
ggifunc_drawpixel       GGI_stubs_a8_drawpixela;
ggifunc_putpixel_nc     GGI_stubs_a8_putpixel_nca;
ggifunc_putpixel        GGI_stubs_a8_putpixela;

ggifunc_crossblit       GGI_stubs_a8_crossblit;
