/* $Id: stubs-a8-z8-lib.h,v 1.1 2001/09/01 06:11:23 skids Exp $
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

#include <ggi/internal/buf.h>
#include <ggi/internal/ggi-dl.h>

static inline ggi_pixel calc_pixel(ggi_visual *vis, int x, int y, 
				   ggi_pixel tmp)
{
	int srca, dsta;
	int z, defz;
	u_int32_t term1, term2, term3;
	bufpriv *priv;
	ggi_color src, dst;

	priv = LIBGGI_BUFEXT(vis);

        /* this should use buffer access methods, skipped as I'm rushed */
        z = *((uint8 *) ((uint8 *)priv->zbuf->read + 
                         y*priv->zbuf->stride + x*sizeof(uint8)));

        defz = priv->zbuf->gc.fg_val;

        /* should check sign/flags */
        if (defz < z) {  /* Swap source and dest to generate UNDER blend */
	  dsta = priv->abuf->gc.fg_val;
	  srca = *((uint8 *) ((uint8 *)priv->abuf->read + 
			      y*priv->abuf->stride + x*sizeof(uint8)));
	  ggiUnmapPixel(vis, tmp, &dst);
	  ggiGetPixel(vis, x, y, &tmp);
	  ggiUnmapPixel(vis, tmp, &src);
	}
	else {
	  srca = priv->abuf->gc.fg_val;
	  dsta = *((uint8 *) ((uint8 *)priv->abuf->read + 
			      y*priv->abuf->stride + x*sizeof(uint8)));
	  ggiUnmapPixel(vis, tmp, &src);
	  ggiGetPixel(vis, x, y, &tmp);
	  ggiUnmapPixel(vis, tmp, &dst);
	  z = *((uint8 *) ((uint8 *)priv->zbuf->read + 
			   y*priv->zbuf->stride + x*sizeof(uint8))) = defz;
	}

	/* Using OVER blend */
	/* this should use buffer access methods */
	term1 = (255 - srca) * dsta;

	term2 = srca * 255 + term1;  /* == 65025 * resultant alpha */
	if (term2 == 0) return tmp;  /* Punt! Both transparent. */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)dst.r * term1 + (uint32)srca * src.r * 255;
	dst.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)dst.g * term1 + (uint32)srca * src.g * 255;
	dst.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)dst.b * term1 + (uint32)srca * src.b * 255;
	dst.b = term3/term2;         /* == adjusted resultant red */

	*((uint8 *) ((uint8 *)priv->abuf->read + 
		     y*priv->abuf->stride + x*sizeof(uint8)))
		= term2/255;

	return(ggiMapColor(vis, &dst));
}


#if 0
static inline void do_alpha_over_div(ggi_visual *vis,
				     ggi_pixel srcp, ggi_bufval srca,
				     ggi_pixel *dstp_p, uint8 *dsta_p)
{
	u_int32_t term1, term2, term3;
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (255 - srca) * *dsta_p;

	term2 = srca * 255 + term1;  /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)dst.r * term1 + (uint32)srca * src.r * 255;
	dst.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)dst.g * term1 + (uint32)srca * src.g * 255;
	dst.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)dst.b * term1 + (uint32)srca * src.b * 255;
	dst.b = term3/term2;         /* == adjusted resultant red */

	*dsta_p = term2/65025;

	*dstp_p = ggiMapColor(vis, dst);
}

static inline void do_alpha_over(ggi_visual *vis,
				 ggi_pixel srcp, ggi_bufval srca,
				 ggi_pixel *dstp_p, uint8 *dsta_p)
{
	u_int32_t term1, term2, term3;
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (255 - srca) * *dsta_p;

	term2 = srca * 255 + term1;  /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	dst.r = ((uint32)dst.r * term1 + (uint32)srca * src.r * 255)/65025;
	dst.g = ((uint32)dst.g * term1 + (uint32)srca * src.g * 255)/65025;
	dst.b = ((uint32)dst.b * term1 + (uint32)srca * src.b * 255)/65025;

	*dsta_p = term2/65025;
	
	*dstp_p = ggiMapColor(vis, dst);
}


static inline void do_alpha_under_div(ggi_visual *vis,
				      ggi_pixel srcp, ggi_bufval srca,
				      ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int dsta;
	u_int32_t term1, term2, term3;
	ggi_color src, dst;

	dsta = *dsta_p;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (255 - dsta) * srca;

	term2 = dsta * 255 + term1;  /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)src.r * term1 + (uint32)dsta * dst.r * 255;
	src.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)src.g * term1 + (uint32)dsta * dst.g * 255;
	src.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)src.b * term1 + (uint32)dsta * dst.b * 255;
	src.b = term3/term2;         /* == adjusted resultant red */

	*dsta_p = term2/65025;

	*dstp_p = ggiMapColor(vis, src);
}


static inline void do_alpha_under(ggi_visual *vis,
				  ggi_pixel srcp, ggi_bufval srca,
				  ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int dsta;
	u_int32_t term1, term2;
	ggi_color src, dst;

	dsta = *dsta_p;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (255 - dsta) * srca;

	term2 = dsta * 255 + term1;  /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	src.r = ((uint32)src.r * term1 + (uint32)dsta * dst.r * 255)/65025;
	src.g = ((uint32)src.g * term1 + (uint32)dsta * dst.g * 255)/65025;
	src.b = ((uint32)src.b * term1 + (uint32)dsta * dst.b * 255)/65025;

	*dsta_p = term2/65025;

	*dstp_p = ggiMapColor(vis, src);
}

static inline void do_alpha_in_div(ggi_visual *vis,
				   ggi_pixel srcp, ggi_bufval srca,
				   uint8 *dsta_p)
{
	int dsta;
	uint32 term1;
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);

	term1 = *dsta_p * srca;	     /* == 65025 * resultant alpha */
	if (term1 < 65025) {
	  dst.r = dst.g = dst.b = 0;
	  *dsta_p = 0;
	} else {
	  *dsta_p = term2/65025;
	}

	*dstp_p = ggiMapColor(vis, src);
}

static inline void do_alpha_in(ggi_visual *vis,
			       ggi_pixel srcp, ggi_bufval srca,
			       uint8 *dsta_p)
{
	int dsta;
	uint32 term1;
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);

	term1 = *dsta_p * srca;	     /* == 65025 * resultant alpha */
	if (term1 < 65025) {
	  dst.r = term1 * dst.r / 65025;
	  dst.g = term1 * dst.g / 65025;
	  dst.b = term1 * dst.b / 65025;
	  *dsta_p = 0;
	} else {
	  *dsta_p = term2/65025;
	}

	*dstp_p = ggiMapColor(vis, src);
}

static inline void do_alpha_out_div(ggi_visual *vis,
				   ggi_pixel srcp, ggi_bufval srca,
				   uint8 *dsta_p)
{
	int dsta;
	uint32 term1;
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);

	term1 = (255 - *dsta_p) * srca;	     /* == 65025 * resultant alpha */
	if (term1 < 65025) {
	  dst.r = dst.g = dst.b = 0;
	  *dsta_p = 0;
	} else {
	  *dsta_p = term2/65025;
	}

	*dstp_p = ggiMapColor(vis, src);
}

static inline void do_alpha_out(ggi_visual *vis,
			       ggi_pixel srcp, ggi_bufval srca,
			       uint8 *dsta_p)
{
	int dsta;
	uint32 term1;
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);

	term1 = (255 - *dsta_p) * srca;	     /* == 65025 * resultant alpha */
	if (term1 < 65025) {
	  dst.r = term1 * dst.r / 65025;
	  dst.g = term1 * dst.g / 65025;
	  dst.b = term1 * dst.b / 65025;
	  *dsta_p = 0;
	} else {
	  *dsta_p = term2/65025;
	}

	*dstp_p = ggiMapColor(vis, src);
}

static inline void do_alpha_top_div(ggi_visual *vis,
				    ggi_pixel srcp, ggi_bufval srca,
				    ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int dsta;
	u_int32_t term1, term2, term3;
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	dsta = *dsta_p;

	term1 = (255 - srca) * dsta;

	term2 = srca * dsta + term1;  /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)dst.r * term1 + (uint32)srca * src.r * dsta;
	dst.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)dst.g * term1 + (uint32)srca * src.g * dsta;
	dst.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)dst.b * term1 + (uint32)srca * src.b * dsta;
	dst.b = term3/term2;         /* == adjusted resultant red */

	*dsta_p = term2/65025;

	*dstp_p = ggiMapColor(vis, dst);
}

static inline void do_alpha_top(ggi_visual *vis,
				ggi_pixel srcp, ggi_bufval srca,
				ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int dsta;
	u_int32_t term1, term2, term3;
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);
	
	dsta = *dsta_p;
	
	term1 = (255 - srca) * dsta;
	
	term2 = srca * dsta + term1;  /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */
	
	dst.r = ((uint32)dst.r * term1 + (uint32)srca * src.r * dsta)/65025;
	dst.g = ((uint32)dst.g * term1 + (uint32)srca * src.g * dsta)/65025;
	dst.b = ((uint32)dst.b * term1 + (uint32)srca * src.b * dsta)/65025;
	
	*dsta_p = term2/65025;
	
	*dstp_p = ggiMapColor(vis, dst);
}


static inline void do_alpha_bottom_div(ggi_visual *vis,
				       ggi_pixel srcp, ggi_bufval srca,
				       ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int dsta;
	u_int32_t term1, term2, term3;
	ggi_color src, dst;

	dsta = *dsta_p;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (255 - dsta) * srca;

	term2 = dsta * srca + term1;  /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)src.r * term1 + (uint32)dsta * dst.r * srca;
	src.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)src.g * term1 + (uint32)dsta * dst.g * srca;
	src.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)src.b * term1 + (uint32)dsta * dst.b * srca;
	src.b = term3/term2;         /* == adjusted resultant red */

	*dsta_p = term2/65025;

	*dstp_p = ggiMapColor(vis, src);
}


static inline void do_alpha_bottom(ggi_visual *vis,
				   ggi_pixel srcp, ggi_bufval srca,
				   ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int dsta;
	u_int32_t term1, term2;
	ggi_color src, dst;

	dsta = *dsta_p;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (255 - dsta) * srca;

	term2 = dsta * srca + term1;  /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	src.r = ((uint32)src.r * term1 + (uint32)dsta * dst.r * srca)/65025;
	src.g = ((uint32)src.g * term1 + (uint32)dsta * dst.g * srca)/65025;
	src.b = ((uint32)src.b * term1 + (uint32)dsta * dst.b * srca)/65025;

	*dsta_p = term2/65025;

	*dstp_p = ggiMapColor(vis, src);
}

static inline void do_alpha_xor_div(ggi_visual *vis,
				    ggi_pixel srcp, ggi_bufval srca,
				    ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int _dsta;
	u_int32_t term1, term2, term3;
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (255 - srca) * *dsta_p;
	_dsta = (255 - *dsta_p);

	term2 = srca * _dsta + term1; /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)dst.r * term1 + (uint32)srca * src.r * _dsta;
	dst.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)dst.g * term1 + (uint32)srca * src.g * _dsta;
	dst.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)dst.b * term1 + (uint32)srca * src.b * _dsta;
	dst.b = term3/term2;         /* == adjusted resultant red */

	*dsta_p = term2/65025;

	*dstp_p = ggiMapColor(vis, dst);
}

static inline void do_alpha_xor(ggi_visual *vis,
				ggi_pixel srcp, ggi_bufval srca,
				ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int _dsta;
	u_int32_t term1, term2, term3;
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (255 - srca) * *dsta_p;
	_dsta = (255 - *dsta_p);

	term2 = srca * _dsta + term1; /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	dst.r = ((uint32)dst.r * term1 + (uint32)srca * src.r * _dsta)/65025;
	dst.g = ((uint32)dst.g * term1 + (uint32)srca * src.g * _dsta)/65025;
	dst.b = ((uint32)dst.b * term1 + (uint32)srca * src.b * _dsta)/65025;

	*dsta_p = term2/65025;
	
	*dstp_p = ggiMapColor(vis, dst);
}

static inline void do_alpha_plus_div(ggi_visual *vis,
				     ggi_pixel srcp, ggi_bufval srca,
				     ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int _dsta;
	u_int32_t term1, term2, term3;
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	term1 = (255 - srca) * *dsta_p;
	_dsta = (255 - *dsta_p);

	term2 = srca * _dsta + term1; /* == 65025 * resultant alpha */
	if (term2 == 0) return;	     /* Punt! Both transparent. */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)dst.r * term1 + (uint32)srca * src.r * _dsta;
	dst.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)dst.g * term1 + (uint32)srca * src.g * _dsta;
	dst.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)dst.b * term1 + (uint32)srca * src.b * _dsta;
	dst.b = term3/term2;         /* == adjusted resultant red */

	*dsta_p = term2/65025;

	*dstp_p = ggiMapColor(vis, dst);
}

static inline void do_alpha_plus(ggi_visual *vis,
				 ggi_pixel srcp, ggi_bufval srca,
				 ggi_pixel *dstp_p, uint8 *dsta_p)
{
	int dsta;
	u_int32_t term1, term2, term3;
	ggi_color src, dst;

	ggiUnmapPixel(vis, srcp, &src);
	ggiUnmapPixel(vis, *dstp_p, &dst);

	dsta = *dsta_p;
	*dsta_p = dsta * srca / 65025;

	dst.r = ((uint32)dst.r * dsta + (uint32)src.r * srca)/65025;
	dst.g = ((uint32)dst.g * dsta + (uint32)src.g * srca)/65025;
	dst.b = ((uint32)dst.b * dsta + (uint32)src.b * srca)/65025;
	
	*dstp_p = ggiMapColor(vis, dst);
}

/* For pixel.c and pixela.c */

static inline ggi_pixel calc_pixel(ggi_visual *vis, int x, int y)
{
	int srca, dsta;
	int z, defz;
	u_int32_t term1, term2, term3;
	bufpriv *priv;
	ggi_color src, dst;

	priv = LIBGGI_BUFEXT(vis);

        /* this should use buffer access methods, skipped as I'm rushed */
        z = priv->zbuf->buf2mem(priv->zbuf, x, y, 0, &z, 1, 1, 1)

        defz = priv->zbuf->gc.fg_val;

	if(_buf_test_rule(defz, z, priv->zbuf->fg_rule)) {
	  switch(priv->abuf->fg_rule >> BUF_FLAGSHIFT_ZUNDER) {
	  case BUF_FLAG_ALPHA_OVER:
	  case BUF_FLAG_ALPHA_OVER | BUF_FLAG_ALPHA_DISPOSE:
	  case BUF_FLAG_ALPHA_UNDER:
	  case BUF_FLAG_ALPHA_UNDER | BUF_FLAG_ALPHA_DISPOSE:
	  case BUF_FLAG_ALPHA_TOP:
	  case BUF_FLAG_ALPHA_TOP | BUF_FLAG_ALPHA_DISPOSE:
	  case BUF_FLAG_ALPHA_BOTTOM:
	  case BUF_FLAG_ALPHA_BOTTOM | BUF_FLAG_ALPHA_DISPOSE:
	  case BUF_FLAG_ALPHA_IN:
	  case BUF_FLAG_ALPHA_IN | BUF_FLAG_ALPHA_DISPOSE:
	  case BUF_FLAG_ALPHA_OUT:
	  case BUF_FLAG_ALPHA_OUT | BUF_FLAG_ALPHA_DISPOSE:
	  case BUF_FLAG_ALPHA_XOR:
	  case BUF_FLAG_ALPHA_XOR | BUF_FLAG_ALPHA_DISPOSE:
	  case BUF_FLAG_ALPHA_PLUS:
	  case BUF_FLAG_ALPHA_PLUS | BUF_FLAG_ALPHA_DISPOSE:

	  }
	}
	else {
	}

        /* should check sign/flags */
        if (defz < z) {  /* Swap source and dest to generate UNDER blend */
	  dsta = priv->abuf->gc.fg_val;
	  srca = *((uint8 *) ((uint8 *)priv->abuf->read + 
			      y*priv->abuf->stride + x*sizeof(uint8)));
	  ggiUnmapPixel(vis, tmp, &dst);
	  ggiGetPixel(vis, x, y, &tmp);
	  ggiUnmapPixel(vis, tmp, &src);
	}
	else {
	  srca = priv->abuf->gc.fg_val;
	  dsta = *((uint8 *) ((uint8 *)priv->abuf->read + 
			      y*priv->abuf->stride + x*sizeof(uint8)));
	  ggiUnmapPixel(vis, tmp, &src);
	  ggiGetPixel(vis, x, y, &tmp);
	  ggiUnmapPixel(vis, tmp, &dst);
	  z = *((uint8 *) ((uint8 *)priv->zbuf->read + 
			   y*priv->zbuf->stride + x*sizeof(uint8))) = defz;
	}

	/* Using OVER blend */
	/* this should use buffer access methods */
	term1 = (255 - srca) * dsta;

	term2 = srca * 255 + term1;  /* == 65025 * resultant alpha */
	if (term2 == 0) return tmp;  /* Punt! Both transparent. */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)dst.r * term1 + (uint32)srca * src.r * 255;
	dst.r = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)dst.g * term1 + (uint32)srca * src.g * 255;
	dst.g = term3/term2;         /* == adjusted resultant red */

	term3 = 	             /* == 65025 * unadjusted resultant red */
	  (uint32)dst.b * term1 + (uint32)srca * src.b * 255;
	dst.b = term3/term2;         /* == adjusted resultant red */

	*((uint8 *) ((uint8 *)priv->abuf->read + 
		     y*priv->abuf->stride + x*sizeof(uint8)))
		= term2/255;

	return(ggiMapColor(vis, &dst));
}
#endif

ggifunc_drawpixel_nc    GGI_stubs_a8_z8_drawpixel_nc;
ggifunc_drawpixel       GGI_stubs_a8_z8_drawpixel;
ggifunc_putpixel_nc     GGI_stubs_a8_z8_putpixel_nc;
ggifunc_putpixel        GGI_stubs_a8_z8_putpixel;

ggifunc_drawpixel_nc    GGI_stubs_a8_z8_drawpixel_nca;
ggifunc_drawpixel       GGI_stubs_a8_z8_drawpixela;
ggifunc_putpixel_nc     GGI_stubs_a8_z8_putpixel_nca;
ggifunc_putpixel        GGI_stubs_a8_z8_putpixela;

ggifunc_copybox         GGI_stubs_a8_z8_copybox;
ggifunc_crossblit       GGI_stubs_a8_z8_crossblit;


