/* $Id: pixela.c,v 1.2 2001/08/31 21:53:05 cegger Exp $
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


#include "stubs-z8-lib.h"
#include <ggi/internal/buf.h>

/*******************************/
/* draw/get/put a single pixel */
/*******************************/


int GGI_stubs_z8_drawpixela(ggi_visual *vis,int x,int y)
{
	ggi_bufval z, defz;
	bufpriv *priv;
	CHECKXY(vis,x,y);
	PREPARE_FB(vis);

	priv = LIBGGI_BUFEXT(vis);

	/* this should use buffer access methods, skipped as I'm rushed */
	z = *((uint8 *) ((uint8 *)priv->zbuf->read + 
			 y*priv->zbuf->stride + x*sizeof(uint8)));

	defz = priv->zbuf->gc.fg_val;

	/* should check sign/flags */
	if (defz >= z) {
	  *((uint8 *) ((uint8 *)priv->zbuf->read + 
		       y*priv->zbuf->stride + x*sizeof(uint8))) = defz ; 
	  return(priv->old_opdraw->drawpixel_nc(vis, x, y));
	}

	return 0;
}

int GGI_stubs_z8_drawpixel_nca(ggi_visual *vis,int x,int y)
{
	ggi_bufval z, defz;
	bufpriv *priv;
	PREPARE_FB(vis);

	priv = LIBGGI_BUFEXT(vis);

	/* this should use buffer access methods, skipped as I'm rushed */
	z = *((uint8 *) ((uint8 *)priv->zbuf->read + 
			 y*priv->zbuf->stride + x*sizeof(uint8)));

	defz = priv->zbuf->gc.fg_val;

	/* should check sign/flags */
	if (defz >= z) {
	  *((uint8 *) ((uint8 *)priv->zbuf->read + 
		       y*priv->zbuf->stride + x*sizeof(uint8))) = defz ; 
	  return(priv->old_opdraw->drawpixel_nc(vis, x, y));
	}

	return 0;
}

int GGI_stubs_z8_putpixel_nca(ggi_visual *vis,int x,int y,ggi_pixel col)
{ 
	ggi_bufval z, defz;
	bufpriv *priv;
	PREPARE_FB(vis);

	priv = LIBGGI_BUFEXT(vis);

	/* this should use buffer access methods, skipped as I'm rushed */
	z = *((uint8 *) ((uint8 *)priv->zbuf->read + 
			 y*priv->zbuf->stride + x*sizeof(uint8)));

	defz = priv->zbuf->gc.fg_val;

	/* should check sign/flags */
	if (defz >= z) {
	  *((uint8 *) ((uint8 *)priv->zbuf->read + 
		       y*priv->zbuf->stride + x*sizeof(uint8))) = defz ; 
	  return(priv->old_opdraw->putpixel_nc(vis, x, y, col));
	}

	return 0;
}

int GGI_stubs_z8_putpixela(ggi_visual *vis,int x,int y,ggi_pixel col)
{ 
	ggi_bufval z, defz;
	bufpriv *priv;

	CHECKXY(vis,x,y);
	PREPARE_FB(vis);

	priv = LIBGGI_BUFEXT(vis);

	/* this should use buffer access methods, skipped as I'm rushed */
	z = *((uint8 *) ((uint8 *)priv->zbuf->read + 
			 y*priv->zbuf->stride + x*sizeof(uint8)));

	defz = priv->zbuf->gc.fg_val;

	/* should check sign/flags */
	if (defz >= z) {
	  *((uint8 *) ((uint8 *)priv->zbuf->read + 
		       y*priv->zbuf->stride + x*sizeof(uint8))) = defz ; 
	  return(priv->old_opdraw->drawpixel_nc(vis, x, y));
	}

	return 0;
}
