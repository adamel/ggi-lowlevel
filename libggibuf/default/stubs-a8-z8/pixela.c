/* $Id: pixela.c,v 1.1 2001/09/01 05:32:25 skids Exp $
******************************************************************************

   Graphics library for GGI. Pixels.

   Copyright (C) 1997 Jason McMullan [jmcc@ggi-project.org]
   Copyright (C) 1995 Andreas Beck [becka@ggi-project.org]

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


#include "stubs-a8-z8-lib.h"
#include <ggi/internal/buf.h>

/*******************************/
/* draw/get/put a single pixel */
/*******************************/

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

        defz = priv->zbuf->fg_val;

        /* should check sign/flags */
        if (defz < z) {  /* Swap source and dest to generate UNDER blend */
	  dsta = priv->abuf->fg_val;
	  srca = *((uint8 *) ((uint8 *)priv->abuf->read + 
			      y*priv->abuf->stride + x*sizeof(uint8)));
	  ggiUnmapPixel(vis, tmp, &dst);
	  ggiGetPixel(vis, x, y, &tmp);
	  ggiUnmapPixel(vis, tmp, &src);
	}
	else {
	  srca = priv->abuf->fg_val;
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

int GGI_stubs_a8_z8_drawpixela(ggi_visual *vis,int x,int y)
{
	ggi_pixel curr;
	CHECKXY(vis,x,y);
	PREPARE_FB(vis);
	ggiGetGCForeground(vis, &curr);
	return LIBGGI_BUFEXT(vis)->old_opdraw->putpixel_nc(
	        vis, x, y, calc_pixel(vis, x, y, curr));
}

int GGI_stubs_a8_z8_drawpixel_nca(ggi_visual *vis,int x,int y)
{
	ggi_pixel curr;
	PREPARE_FB(vis);
	ggiGetGCForeground(vis, &curr);
	return LIBGGI_BUFEXT(vis)->old_opdraw->putpixel_nc(
	        vis, x, y, calc_pixel(vis, x, y, curr));
}

int GGI_stubs_a8_z8_putpixel_nca(ggi_visual *vis,int x,int y,ggi_pixel col)
{ 
	ggi_pixel curr;
	PREPARE_FB(vis);
	LIBGGI_BUFEXT(vis)->old_opdraw->getpixel(vis, x, y, &curr);
	return LIBGGI_BUFEXT(vis)->old_opdraw->putpixel_nc(
	        vis, x, y, calc_pixel(vis, x, y, curr));
}

int GGI_stubs_a8_z8_putpixela(ggi_visual *vis,int x,int y,ggi_pixel col)
{ 
	ggi_pixel curr;
	CHECKXY(vis,x,y);
	PREPARE_FB(vis);
	LIBGGI_BUFEXT(vis)->old_opdraw->getpixel(vis, x, y, &curr);
	return LIBGGI_BUFEXT(vis)->old_opdraw->putpixel_nc(
	        vis, x, y, calc_pixel(vis, x, y, curr));
}
