/* $Id: a8-lib.h,v 1.3 2003/12/09 18:27:19 cegger Exp $
******************************************************************************

   Graphics library for GGI.  Handy macros and inlines for 8-bit A buffer.

   Copyright (C) 2001 Brian S. Julin [bri@tull.umassp.edu]
   Copyright (C) 2003 Christoph Egger [Christoph_Egger@gmx.de]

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


/* alpha blending functions for 8bit alpha buffers
 *
 * below versions expect ggi_color values
 */


static inline void docol_alpha_over_div(ggi_visual *vis,
				     ggi_color src, ggi_bufval srca,
				     ggi_color *dst_p, uint8_t *dsta_p)
{
	uint32_t term1, term2, term3;
	ggi_color dst;

	dst = *dst_p;

	term1 = (255 - srca) * *dsta_p;

	term2 = srca * 255 + term1;  /* == 65025 * resultant alpha */

	if (term2 == 0) return;	     /* Punt! Both transparent. */

	term3 = 	             /* == 65025 * unadjusted resultant r */
	  (uint32_t)dst.r * term1 + (uint32_t)srca * src.r * 255;
	dst.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant g */
	  (uint32_t)dst.g * term1 + (uint32_t)srca * src.g * 255;
	dst.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant b */
	  (uint32_t)dst.b * term1 + (uint32_t)srca * src.b * 255;
	dst.b = term3/term2;         /* == adjusted resultant red */

	*dsta_p = term2/255;

	*dst_p = dst;
}	/* docol_alpha_over_div */


static inline void docol_alpha_over(ggi_visual *vis,
				 ggi_color src, ggi_bufval srca,
				 ggi_color *dst_p, uint8_t *dsta_p)
{
	uint32_t term1, term2;
	ggi_color dst;

	dst = *dst_p;
	term1 = (255 - srca) * *dsta_p;

	term2 = srca * 255 + term1;  /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	dst.r = ((uint32_t)dst.r * term1 + (uint32_t)srca * src.r * 255)/65025;
	dst.g = ((uint32_t)dst.g * term1 + (uint32_t)srca * src.g * 255)/65025;
	dst.b = ((uint32_t)dst.b * term1 + (uint32_t)srca * src.b * 255)/65025;

	*dsta_p = term2/255;

	*dst_p = dst;
}	/* docol_alpha_over */


static inline void docol_alpha_under_div(ggi_visual *vis,
				      ggi_color src, ggi_bufval srca,
				      ggi_color *dst_p, uint8_t *dsta_p)
{
	int dsta;
	uint32_t term1, term2, term3;
	ggi_color dst;

	dst = *dst_p;
	dsta = *dsta_p;

	term1 = (255 - dsta) * srca;

	term2 = dsta * 255 + term1;  /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32_t)src.r * term1 + (uint32_t)dsta * dst.r * 255;
	src.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32_t)src.g * term1 + (uint32_t)dsta * dst.g * 255;
	src.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32_t)src.b * term1 + (uint32_t)dsta * dst.b * 255;
	src.b = term3/term2;         /* == adjusted resultant red */

	*dsta_p = term2/255;

	*dst_p = src;
}	/* docol_alpha_under_div */


static inline void docol_alpha_under(ggi_visual *vis,
				  ggi_color src, ggi_bufval srca,
				  ggi_color *dst_p, uint8_t *dsta_p)
{
	int dsta;
	uint32_t term1, term2;
	ggi_color dst;

	dsta = *dsta_p;
	dst = *dst_p;

	term1 = (255 - dsta) * srca;

	term2 = dsta * 255 + term1;  /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	src.r = ((uint32_t)src.r * term1 + (uint32_t)dsta * dst.r * 255)/65025;
	src.g = ((uint32_t)src.g * term1 + (uint32_t)dsta * dst.g * 255)/65025;
	src.b = ((uint32_t)src.b * term1 + (uint32_t)dsta * dst.b * 255)/65025;

	*dsta_p = term2/255;

	*dst_p = src;
}	/* docol_alpha_under */


static inline void docol_alpha_in_div(ggi_visual *vis,
				   ggi_color src, ggi_bufval srca,
				   ggi_color *dst_p, uint8_t *dsta_p)
{
	uint32_t term1;

	term1 = *dsta_p * srca;	     /* == 65025 * resultant alpha */
	if (!term1) {
		src.r = src.g = src.b = 0;
		*dsta_p = 0;
	} else {
		*dsta_p = term1/255;
	}

	*dst_p = src;
}	/* docol_alpha_in_div */


static inline void docol_alpha_in(ggi_visual *vis,
			       ggi_color src, ggi_bufval srca,
			       ggi_color *dst_p, uint8_t *dsta_p)
{
	uint32_t term1;

	term1 = *dsta_p * srca;	     /* == 65025 * resultant alpha */
	src.r = term1 * src.r / 65025;
	src.g = term1 * src.g / 65025;
	src.b = term1 * src.b / 65025;
	*dsta_p = term1/255;

	*dst_p = src;
}	/* docol_alpha_in */


static inline void docol_alpha_dst_in_div(ggi_visual *vis,
				   ggi_color src, ggi_bufval srca,
				   ggi_color *dst_p, uint8_t *dsta_p)
{
	uint32_t term1;
	ggi_color dst;

	dst = *dst_p;

	term1 = srca * *dsta_p;	     /* == 65025 * resultant alpha */
	if (!term1) {
		dst.r = dst.g = dst.b = 0;
		*dsta_p = 0;
	} else {
		*dsta_p = term1/255;
	}


	*dst_p = dst;
}	/* docol_alpha_dst_in_div */


static inline void docol_alpha_dst_in(ggi_visual *vis,
				   ggi_color src, ggi_bufval srca,
				   ggi_color *dst_p, uint8_t *dsta_p)
{
	uint32_t term1;
	ggi_color dst;

	dst = *dst_p;

	term1 = srca * *dsta_p;	     /* == 65025 * resultant alpha */
	dst.r = term1 * dst.r / 65025;
	dst.g = term1 * dst.g / 65025;
	dst.b = term1 * dst.b / 65025;
	*dsta_p = term1/255;

	*dst_p = dst;
}	/* docol_alpha_dst_in */


static inline void docol_alpha_out_div(ggi_visual *vis,
				    ggi_color src, ggi_bufval srca,
				    ggi_color *dst_p, uint8_t *dsta_p)
{
	uint32_t term1;

	term1 = (255 - *dsta_p) * srca;	     /* == 65025 * resultant alpha */
	if (!term1) {
		src.r = src.g = src.b = 0;
		*dsta_p = 0;
	} else {
		*dsta_p = term1/255;
	}

	*dst_p = src;
}	/* docol_alpha_out_div */


static inline void docol_alpha_out(ggi_visual *vis,
				ggi_color src, ggi_bufval srca,
				ggi_color *dst_p, uint8_t *dsta_p)
{
	uint32_t term1;

	term1 = (255 - *dsta_p) * srca;	     /* == 65025 * resultant alpha */
	src.r = term1 * src.r / 65025;
	src.g = term1 * src.g / 65025;
	src.b = term1 * src.b / 65025;
	*dsta_p = term1/255;

	*dst_p = src;
}	/* docol_alpha_out */


static inline void docol_alpha_dst_out_div(ggi_visual *vis,
					ggi_color src, ggi_bufval srca,
					ggi_color *dst_p, uint8_t *dsta_p)
{
	uint32_t term1;
	ggi_color dst;

	dst = *dst_p;

	term1 = (255 - srca) * *dsta_p;	     /* == 65025 * resultant alpha */
	if (!term1) {
		dst.r = dst.g = dst.b = 0;
		*dsta_p = 0;
	} else {
		*dsta_p = term1/255;
	}

	*dst_p = dst;
}	/* docol_alpha_dst_out_div */


static inline void docol_alpha_dst_out(ggi_visual *vis,
				    ggi_color src, ggi_bufval srca,
				    ggi_color *dst_p, uint8_t *dsta_p)
{
	uint32_t term1;
	ggi_color dst;

	dst = *dst_p;

	term1 = (255 - srca) * *dsta_p;	     /* == 65025 * resultant alpha */
	dst.r = term1 * dst.r / 65025;
	dst.g = term1 * dst.g / 65025;
	dst.b = term1 * dst.b / 65025;

	*dsta_p = term1/255;

	*dst_p = dst;
}	/* docol_alpha_dst_out */


static inline void docol_alpha_top_div(ggi_visual *vis,
				    ggi_color src, ggi_bufval srca,
				    ggi_color *dst_p, uint8_t *dsta_p)
{
	int dsta;
	uint32_t term1, term2, term3;
	ggi_color dst;

	dsta = *dsta_p;
	dst = *dst_p;

	term1 = (255 - srca) * dsta;

	term2 = srca * dsta + term1;  /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32_t)dst.r * term1 + (uint32_t)srca * src.r * dsta;
	dst.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32_t)dst.g * term1 + (uint32_t)srca * src.g * dsta;
	dst.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32_t)dst.b * term1 + (uint32_t)srca * src.b * dsta;
	dst.b = term3/term2;         /* == adjusted resultant red */

	*dsta_p = term2/255;

	*dst_p = dst;
}	/* docol_alpha_top_div */


static inline void docol_alpha_top(ggi_visual *vis,
				ggi_color src, ggi_bufval srca,
				ggi_color *dst_p, uint8_t *dsta_p)
{
	int dsta;
	uint32_t term1, term2;
	ggi_color dst;

	dsta = *dsta_p;
	dst = *dst_p;
	
	term1 = (255 - srca) * dsta;
	
	term2 = srca * dsta + term1;  /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */
	
	dst.r = ((uint32_t)dst.r * term1 + (uint32_t)srca * src.r * dsta)/65025;
	dst.g = ((uint32_t)dst.g * term1 + (uint32_t)srca * src.g * dsta)/65025;
	dst.b = ((uint32_t)dst.b * term1 + (uint32_t)srca * src.b * dsta)/65025;
	
	*dsta_p = term2/255;
	
	*dst_p = dst;
}	/* docol_alpha_top */


static inline void docol_alpha_bottom_div(ggi_visual *vis,
				       ggi_color src, ggi_bufval srca,
				       ggi_color *dst_p, uint8_t *dsta_p)
{
	int dsta;
	uint32_t term1, term2, term3;
	ggi_color dst;

	dsta = *dsta_p;
	dst = *dst_p;

	term1 = (255 - dsta) * srca;

	term2 = dsta * srca + term1;  /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32_t)src.r * term1 + (uint32_t)dsta * dst.r * srca;
	src.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32_t)src.g * term1 + (uint32_t)dsta * dst.g * srca;
	src.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32_t)src.b * term1 + (uint32_t)dsta * dst.b * srca;
	src.b = term3/term2;         /* == adjusted resultant red */

	*dsta_p = term2/255;

	*dst_p = src;
}	/* docol_alpha_bottom_div */


static inline void docol_alpha_bottom(ggi_visual *vis,
				   ggi_color src, ggi_bufval srca,
				   ggi_color *dst_p, uint8_t *dsta_p)
{
	int dsta;
	uint32_t term1, term2;
	ggi_color dst;

	dsta = *dsta_p;
	dst = *dst_p;

	term1 = (255 - dsta) * srca;

	term2 = dsta * srca + term1;  /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	src.r = ((uint32_t)src.r * term1 + (uint32_t)dsta * dst.r * srca)/65025;
	src.g = ((uint32_t)src.g * term1 + (uint32_t)dsta * dst.g * srca)/65025;
	src.b = ((uint32_t)src.b * term1 + (uint32_t)dsta * dst.b * srca)/65025;

	*dsta_p = term2/255;

	*dst_p = src;
}	/* docol_alpha_bottom */


static inline void docol_alpha_xor_div(ggi_visual *vis,
				    ggi_color src, ggi_bufval srca,
				    ggi_color *dst_p, uint8_t *dsta_p)
{
	int _dsta;
	uint32_t term1, term2, term3;
	ggi_color dst;

	term1 = (255 - srca) * *dsta_p;
	_dsta = (255 - *dsta_p);
	dst = *dst_p;

	term2 = srca * _dsta + term1; /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32_t)dst.r * term1 + (uint32_t)srca * src.r * _dsta;
	dst.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32_t)dst.g * term1 + (uint32_t)srca * src.g * _dsta;
	dst.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32_t)dst.b * term1 + (uint32_t)srca * src.b * _dsta;
	dst.b = term3/term2;         /* == adjusted resultant red */

	*dsta_p = term2/255;

	*dst_p = dst;
}	/* docol_alpha_xor_div */


static inline void docol_alpha_xor(ggi_visual *vis,
				ggi_color src, ggi_bufval srca,
				ggi_color *dst_p, uint8_t *dsta_p)
{
	int _dsta;
	uint32_t term1, term2;
	ggi_color dst;

	term1 = (255 - srca) * *dsta_p;
	_dsta = (255 - *dsta_p);
	dst = *dst_p;

	term2 = srca * _dsta + term1; /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	dst.r = ((uint32_t)dst.r * term1 + (uint32_t)srca * src.r * _dsta)/65025;
	dst.g = ((uint32_t)dst.g * term1 + (uint32_t)srca * src.g * _dsta)/65025;
	dst.b = ((uint32_t)dst.b * term1 + (uint32_t)srca * src.b * _dsta)/65025;

	*dsta_p = term2/255;
	
	*dst_p = dst;
}	/* docol_alpha_xor */


static inline void docol_alpha_plus_div(ggi_visual *vis,
				     ggi_color src, ggi_bufval srca,
				     ggi_color *dst_p, uint8_t *dsta_p)
{
	int _dsta;
	uint32_t term1, term2, term3;
	ggi_color dst;

	term1 = (255 - srca) * *dsta_p;
	_dsta = (255 - *dsta_p);
	dst = *dst_p;

	term2 = srca * _dsta + term1; /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32_t)dst.r * term1 + (uint32_t)srca * src.r * _dsta;
	dst.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32_t)dst.g * term1 + (uint32_t)srca * src.g * _dsta;
	dst.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32_t)dst.b * term1 + (uint32_t)srca * src.b * _dsta;
	dst.b = term3/term2;         /* == adjusted resultant red */

	*dsta_p = term2/255;

	*dst_p = dst;
}	/* docol_alpha_plus_div */


static inline void docol_alpha_plus(ggi_visual *vis,
				 ggi_color src, ggi_bufval srca,
				 ggi_color *dst_p, uint8_t *dsta_p)
{
	int dsta;
	ggi_color dst;

	dsta = *dsta_p;
	*dsta_p = dsta * srca / 65025;
	dst = *dst_p;

	dst.r = ((uint32_t)dst.r * dsta + (uint32_t)src.r * srca)/65025;
	dst.g = ((uint32_t)dst.g * dsta + (uint32_t)src.g * srca)/65025;
	dst.b = ((uint32_t)dst.b * dsta + (uint32_t)src.b * srca)/65025;
	
	*dst_p = dst;
}	/* docol_alpha_plus */



/* alpha blending functions for 8bit alpha buffers
 *
 * versions expecting ggi_pixel values as params
 * 
 */


static inline void dopix_alpha_over_div(ggi_visual *vis,
				     ggi_pixel srcp, ggi_bufval srca,
				     ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	docol_alpha_over_div(vis, src, srca, &dst, dsta_p);

	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_over_div */


static inline void dopix_alpha_over(ggi_visual *vis,
				 ggi_pixel srcp, ggi_bufval srca,
				 ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	docol_alpha_over(vis, src, srca, &dst, dsta_p);

	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_over */


static inline void dopix_alpha_under_div(ggi_visual *vis,
				      ggi_pixel srcp, ggi_bufval srca,
				      ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	docol_alpha_under_div(vis, src, srca, &dst, dsta_p);

	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_under_div */


static inline void dopix_alpha_under(ggi_visual *vis,
				  ggi_pixel srcp, ggi_bufval srca,
				  ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	docol_alpha_under(vis, src, srca, &dst, dsta_p);

	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_under */


static inline void dopix_alpha_in_div(ggi_visual *vis,
				   ggi_pixel srcp, ggi_bufval srca,
				   ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);

	docol_alpha_in_div(vis, src, srca, &dst, dsta_p);

	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_in_div */


static inline void dopix_alpha_in(ggi_visual *vis,
			       ggi_pixel srcp, ggi_bufval srca,
			       ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);

	docol_alpha_in(vis, src, srca, &dst, dsta_p);

	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_in */


static inline void dopix_alpha_dst_in_div(ggi_visual *vis,
				   ggi_pixel srcp, ggi_bufval srca,
				   ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, *dstp_p, &dst);

	docol_alpha_dst_in_div(vis, src, srca, &dst, dsta_p);

	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_dst_in_div */


static inline void dopix_alpha_dst_in(ggi_visual *vis,
				   ggi_pixel srcp, ggi_bufval srca,
				   ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, *dstp_p, &dst);

	docol_alpha_dst_in(vis, src, srca, &dst, dsta_p);

	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_dst_in */


static inline void dopix_alpha_out_div(ggi_visual *vis,
				    ggi_pixel srcp, ggi_bufval srca,
				    ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);

	docol_alpha_out_div(vis, src, srca, &dst, dsta_p);

	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_out_div */


static inline void dopix_alpha_out(ggi_visual *vis,
				ggi_pixel srcp, ggi_bufval srca,
				ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);

	docol_alpha_out(vis, src, srca, &dst, dsta_p);

	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_out */


static inline void dopix_alpha_dst_out_div(ggi_visual *vis,
					ggi_pixel srcp, ggi_bufval srca,
					ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, *dstp_p, &dst);

	docol_alpha_dst_out_div(vis, src, srca, &dst, dsta_p);

	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_dst_out_div */


static inline void dopix_alpha_dst_out(ggi_visual *vis,
				    ggi_pixel srcp, ggi_bufval srca,
				    ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, *dstp_p, &dst);

	docol_alpha_dst_out(vis, src, srca, &dst, dsta_p);

	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_dst_out */


static inline void dopix_alpha_top_div(ggi_visual *vis,
				    ggi_pixel srcp, ggi_bufval srca,
				    ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	docol_alpha_top_div(vis, src, srca, &dst, dsta_p);

	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_top_div */


static inline void dopix_alpha_top(ggi_visual *vis,
				ggi_pixel srcp, ggi_bufval srca,
				ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	docol_alpha_top(vis, src, srca, &dst, dsta_p);
	
	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_top */


static inline void dopix_alpha_bottom_div(ggi_visual *vis,
				       ggi_pixel srcp, ggi_bufval srca,
				       ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	docol_alpha_bottom_div(vis, src, srca, &dst, dsta_p);

	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_bottom_div */


static inline void dopix_alpha_bottom(ggi_visual *vis,
				   ggi_pixel srcp, ggi_bufval srca,
				   ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	docol_alpha_bottom(vis, src, srca, &dst, dsta_p);

	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_bottom */


static inline void dopix_alpha_xor_div(ggi_visual *vis,
				    ggi_pixel srcp, ggi_bufval srca,
				    ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	docol_alpha_xor_div(vis, src, srca, &dst, dsta_p);

	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_xor_div */


static inline void dopix_alpha_xor(ggi_visual *vis,
				ggi_pixel srcp, ggi_bufval srca,
				ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	docol_alpha_xor(vis, src, srca, &dst, dsta_p);
	
	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_xor */


static inline void dopix_alpha_plus_div(ggi_visual *vis,
				     ggi_pixel srcp, ggi_bufval srca,
				     ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	docol_alpha_plus_div(vis, src, srca, &dst, dsta_p);

	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_plus_div */


static inline void dopix_alpha_plus(ggi_visual *vis,
				 ggi_pixel srcp, ggi_bufval srca,
				 ggi_pixel *dstp_p, uint8_t *dsta_p)
{
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	docol_alpha_plus(vis, src, srca, &dst, dsta_p);
	
	*dstp_p = ggiMapColor(vis, &dst);
}	/* dopix_alpha_plus */
