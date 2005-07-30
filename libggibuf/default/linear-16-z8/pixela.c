/* $Id: pixela.c,v 1.3 2001/10/06 04:26:39 skids Exp $
******************************************************************************

   Graphics library for GGI. Pixels.

   Copyright (C) 1997 Jason McMullan [jmcc@ggi-project.org]
   Copyright (C) 1995 Andreas Beck [becka@ggi-project.org]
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

#include "lin16-z8-lib.h"
#include <ggi/internal/buf.h>

/*******************************/
/* draw/get/put a single pixel */
/*******************************/

int GGI_lin16_z8_drawpixela(ggi_visual *vis,int x,int y)
{
	/* Gutted, will backport better code from stubs-a8-z8 */
	return 0;
}

int GGI_lin16_z8_drawpixel_nca(ggi_visual *vis,int x,int y)
{
	/* Gutted, will backport better code from stubs-a8-z8 */
	return 0;
}

int GGI_lin16_z8_putpixel_nca(ggi_visual *vis,int x,int y,ggi_pixel col)
{ 
	/* Gutted, will backport better code from stubs-a8-z8 */
	return 0;
}

int GGI_lin16_z8_putpixela(ggi_visual *vis,int x,int y,ggi_pixel col)
{ 
	/* Gutted, will backport better code from stubs-a8-z8 */
  return 0;
}

int GGI_lin16_z8_getpixela(ggi_visual *vis,int x,int y,ggi_pixel *pixel)
{ 
	PREPARE_FB(vis);

	  *pixel = 
	    *((uint16_t *) ((uint8_t *)LIBGGI_CURREAD(vis)
			  + y*LIBGGI_FB_R_STRIDE(vis)+x*sizeof(uint16_t)));

	return 0;
}
