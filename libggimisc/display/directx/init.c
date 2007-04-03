/* $Id: init.c,v 1.6 2006/02/04 22:21:07 soyt Exp $
******************************************************************************

   LibGGIMisc implementation for "directx" target -- Initialization.

   Copyright (c) 2004      Peter Ekberg         peda@lysator.liu.se
   Copyright (c) 2001      Brian S. Julin	bri@calyx.com
   Copyright (c) 1998-2000 Marcus Sundberg      marcus@ggi-project.org 
   
   Permission is hereby granted, free of charge, to any person obtaining a
   copy of this software and associated documentation files (the "Software"),
   to deal in the Software without restriction, including without limitation
   the rights to use, copy, modify, merge, publish, distribute, sublicense,
   and/or sell copies of the Software, and to permit persons to whom the
   Software is furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.

   The above copyright notice applies to all files in this package, unless 
   explicitly stated otherwise in the file itself or in a file named COPYING 
   in the same directory as the file.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.


******************************************************************************
*/

#include "directxggimisc.h"
#include <ggi/internal/misc_debug.h>

static struct misc_context_ops misc_directx_ops = {
	GGIMISC_directx_WaitRayPos,
	GGIMISC_directx_GetRayPos,
	GGIMISC_directx_SetSplitline,
};

static int
MISC_directx_init(struct misc_context *ctx,
	const char *tgt, const char *args, void *argptr)
{
	DPRINT_LIBS("MISC_directx_init(%p, \"%s\", %p) called\n",
		ctx->vis, args, argptr);

	ctx->ops = &misc_directx_ops;

	return 0;
}


struct misc_module_context MISC_directx = {
	GG_MODULE_INIT("display-directx-ggimisc", 0, 1, MISC_MODULE_CONTEXT),
	MISC_directx_init,
	NULL	
};

static struct misc_module_context *_MISCdl_directx[] = {
	&MISC_directx,
	NULL
};


EXPORTFUNC int
MISCdl_directx(int item, void **itemptr);

int
MISCdl_directx(int item, void **itemptr)
{
	struct misc_module_context ***modulesptr;
	switch(item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct misc_module_context ***)itemptr;
		*modulesptr = _MISCdl_directx;
		return GGI_OK;
	default:
		*itemptr = NULL;
	}
	return GGI_ENOTFOUND;
}
