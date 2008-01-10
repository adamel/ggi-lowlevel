/* $Id: init.c,v 1.10 2006/02/04 22:21:07 soyt Exp $
******************************************************************************

   LibGGIMisc implementation for "X" target -- Initialization.

   
  
   Copyright (c) Fri Mar  2 2001 by: 
	Brian S. Julin		bri@calyx.com

  
   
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

#include "config.h"
#include "xggimisc.h"
#include <string.h>
#include <ggi/gii-module.h>
#include <ggi/internal/misc_debug.h>


static struct misc_context_ops misc_x_ops = {
	GGIMISC_X_WaitRayPos,
	GGIMISC_X_GetRayPos,
	GGIMISC_X_SetSplitLine
};


static int
MISC_x_init(struct misc_context *ctxt,
		const char *tgt,
		const char *args,
		void *argptr)
{
	DPRINT_LIBS("MISC_x_init(%p, \"%s\", %p) called\n",
		ctxt->vis, args, argptr);

	ctxt->ops = &misc_x_ops;

	return GGI_OK;
}


struct misc_module_context MISC_x = {
	GG_MODULE_INIT("display-x-ggimisc", 0, 1, MISC_MODULE_CONTEXT),
	MISC_x_init,
	NULL
};

static struct misc_module_context *_MISCdl_x[] = {
	&MISC_x,
	NULL
};


EXPORTFUNC int MISCdl_x(int item, void **itemptr);

int MISCdl_x(int item, void **itemptr)
{
	struct misc_module_context ***modulesptr;

	switch (item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct misc_module_context ***)itemptr;
		*modulesptr = _MISCdl_x;
		return GGI_OK;
	default:
		*itemptr = NULL;
	}

	return GGI_ENOTFOUND;
}
