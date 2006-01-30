/* $Id: init.c,v 1.12 2005/09/07 20:12:39 cegger Exp $
******************************************************************************

   LibGGIBUF: "stubs" target -- initialization

   Copyright (C) 2001 Brian S. Julin
   Copyright (C) 2001 Christoph Egger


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

#include "stubsbuf.h"

static int GGIopen(ggi_visual *vis, struct ggi_dlhandle *dlh,
		   const char *args, void *argptr, uint32_t *dlret)
{

	/*-* Initialize target-private data structure */

	/*-* Hook in target functions */

	LIBGGI_BUFEXT(vis)->_tie   = BUF_Stubs_ggiBuf_tie;
	LIBGGI_BUFEXT(vis)->_untie = BUF_Stubs_ggiBuf_untie;
	LIBGGI_BUFEXT(vis)->strip  = BUF_Stubs_ggiBufStrip;
	LIBGGI_BUFEXT(vis)->_clad  = BUF_Stubs_ggiBuf_clad;

	vis->opdisplay->getapi = BUF_Stubs_getapi;

        /*-* Apply initial values */

	*dlret = GGI_DL_EXTENSION;
	return 0;
}

static int GGIclose(ggi_visual *vis, struct ggi_dlhandle *dlh)
{

	/*-* Free target-private structure */

	return 0;
}


EXPORTFUNC
int BUFdl_stubs_buf(int func, void **funcptr);

int BUFdl_stubs_buf(int func, void **funcptr)
{
	ggifunc_open **openptr;
	ggifunc_close **closeptr;

	switch (func) {
	case GGIFUNC_open:
		openptr = (ggifunc_open **)funcptr;
		*openptr = GGIopen;
		return 0;
	case GGIFUNC_exit:
		*funcptr = NULL;
		return 0;
	case GGIFUNC_close:
		closeptr = (ggifunc_close **)funcptr;
		*closeptr = GGIclose;
		return 0;
	default:
		*funcptr = NULL;
	}
      
	return GGI_ENOTFOUND;
}

/* This should be included by exactly _one_ file in each sublib. */
#include <ggi/internal/ggidlinit.h>
