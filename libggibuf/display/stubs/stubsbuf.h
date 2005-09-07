/* $Id: funcs.c,v 1.17 2004/12/10 13:11:35 cegger Exp $
******************************************************************************

   LibGGIBUF: "stubs" target -- header

   Copyright (C) 2001 Brian S. Julin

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
#include <ggi/internal/buf_debug.h>


/*-* Function prototypes */

Buffunc_ggiBuf_tie	BUF_Stubs_ggiBuf_tie;
Buffunc_ggiBuf_untie	BUF_Stubs_ggiBuf_untie;
Buffunc_ggiBufStrip	BUF_Stubs_ggiBufStrip;
Buffunc_ggiBuf_clad	BUF_Stubs_ggiBuf_clad;

ggifunc_getapi		BUF_Stubs_getapi;


/*-* Structure holding private data. */
