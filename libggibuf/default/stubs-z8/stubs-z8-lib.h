/* $Id: pixel.c,v 1.3 2001/10/06 04:26:39 skids Exp $
******************************************************************************

   Graphics library for GGI. Pixels.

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
#include <ggi/internal/ggi-dl.h>
#include <ggi/internal/buf.h>
#include "../common/z-lib.h"
#include "../common/z8-lib.h"

ggifunc_drawpixel_nc    GGI_stubs_z8_drawpixel_nc;
ggifunc_drawpixel       GGI_stubs_z8_drawpixel;
ggifunc_putpixel_nc     GGI_stubs_z8_putpixel_nc;
ggifunc_putpixel        GGI_stubs_z8_putpixel;

ggifunc_drawhline_nc    GGI_stubs_z8_drawhline_nc;
ggifunc_drawhline       GGI_stubs_z8_drawhline;
ggifunc_puthline        GGI_stubs_z8_puthline;

ggifunc_drawvline_nc    GGI_stubs_z8_drawvline_nc;
ggifunc_drawvline       GGI_stubs_z8_drawvline;
ggifunc_putvline        GGI_stubs_z8_putvline;

ggifunc_drawbox       GGI_stubs_z8_drawbox;
ggifunc_putbox        GGI_stubs_z8_putbox;
