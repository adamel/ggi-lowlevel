/* $Id: init.c,v 1.7 1998/12/18 21:36:24 marcus Exp $
******************************************************************************

   Misc extension implementation for X target

   Copyright (C) 1998 Steve Cheng	[steve@ggi-project.org]
   Copyright (C) 1998 Andreas Beck	[becka@ggi-project.org]
   Copyright (C) 1999 Marcus Sundberg	[marcus@ggi-project.org]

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

#include <stdio.h>
#include <stdlib.h>

#include <ggi/internal/ggi-dl.h>
#include "misc_int.h"
#include <ggi/display/x.h>


static int
GGI_x_setsplitline(ggi_visual *vis, int y)
{
	struct Xhooks *priv;

	GGIDPRINT("X setting splitline %d !\n", y);

	if (y < 0 || y > LIBGGI_MODE(vis)->visible.y) return -1;

	priv = LIBGGI_PRIVATE(vis);

	if (priv->yoff > LIBGGI_MODE(vis)->virt.y - y) {
		priv->yoff = LIBGGI_MODE(vis)->virt.y - y;
	}

	priv->ysplit = y;

	return 0;
}

int GGIdlinit(ggi_visual *vis, const char *args, void *argptr)
{
	miscext *me = LIBGGI_MISCEXT(vis);

	me->setsplitline = GGI_x_setsplitline;
	
	return GGI_DL_EXTENSION;
}

int GGIdlcleanup(ggi_visual *vis)
{
	return 0;
}

#include <ggi/internal/ggidlinit.h>
