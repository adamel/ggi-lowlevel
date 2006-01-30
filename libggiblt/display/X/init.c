/* $Id: init.c,v 1.4 2005/07/30 12:35:08 cegger Exp $
******************************************************************************

   BLT implementation for X target - initialization.

   Display-X: initialization

   Copyright (C) 2001	Christoph Egger	[Christoph_Egger@t-online.de]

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

#include "xblt.h"


static int GGIopen(ggi_visual *vis, struct ggi_dlhandle *dlh,
		   const char *args, void *argptr, uint32_t *dlret)
{
	printf("LibBLT: GGIopen(%p, %p, %s, %p, %p) called for X_blt sublib\n",
		vis, dlh, args ? args : "(NULL)", argptr, dlret);


	XBLT_PRIV(vis) = NULL;
#if 0
	XBLT_PRIV(vis) = malloc(sizeof(struct xblt_priv));
	if (XBLT_PRIV(vis) == NULL) return GGI_ENOMEM;
#endif
	LIBGGI_BLTEXT(vis)->tie = BLT_X_tie;
	LIBGGI_BLTEXT(vis)->setimage = BLT_X_setimage;

	LIBGGI_BLTEXT(vis)->crossblit = BLT_X_crossblit;
	LIBGGI_BLTEXT(vis)->multicrossblit = BLT_X_multicrossblit;
	LIBGGI_BLTEXT(vis)->polycrossblit = BLT_X_polycrossblit;

	LIBGGI_BLTEXT(vis)->crossvis2vis = BLT_X_crossvis2vis;
	LIBGGI_BLTEXT(vis)->crossblit2vis = BLT_X_crossblit2vis;
	LIBGGI_BLTEXT(vis)->blit2vis = BLT_X_blit2vis;

	*dlret = (GGI_DL_EXTENSION | GGI_DL_OPDISPLAY);
	return 0;
}


static int GGIclose(ggi_visual *vis, struct ggi_dlhandle *dlh)
{
	printf("LibBLT: GGIclose(%p, %p) called for X_blt sublib\n",
	       vis, dlh);

#if 0
	free(XBLT_PRIV(vis));
	XBLT_PRIV(vis) = NULL;
#endif

	return 0;
}


EXPORTFUNC
int BLTdl_X_blt(int func, void **funcptr);

int BLTdl_X_blt(int func, void **funcptr)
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
