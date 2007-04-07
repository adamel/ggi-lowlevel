/* $Id: init.c,v 1.14 2006/02/04 22:21:07 soyt Exp $
******************************************************************************

   LibGGIMisc implementation for "fbdev" target -- Initialization.

   
  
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
#include "fbdevggimisc.h"
#include <ggi/internal/misc_debug.h>

static struct misc_context_ops misc_fbdev_ops = {
	GGIMISC_fbdev_waitraypos,
	GGIMISC_fbdev_getraypos,
	GGIMISC_fbdev_setsplitline
};


static int
GGIMISC_svga_init(struct misc_context *ctxt,
		const char *target, const char *args, void *argptr)
{
	DPRINT("GGIMISC_svga_init(%p, %s %s, %p) called\n",
		ctxt, target, args ? args : "(NULL)", argptr);

	/*-* Initialize target-private data structure */

	/*-* Hook in target functions */
	ctxt->ops = &misc_fbdev_ops;

	/*-* Apply initial values */

	return 0;
}


static int
GGIMISC_svga_exit(struct misc_context *ctxt)
{
	DPRINT("GGIMISC_svga_exit(%p) called\n", (void *)ctxt);

	/*-* Free target-private structure */


	return 0;
}				/* GGIclose */

struct misc_module_context GGIMISC_fbdev = {
	GG_MODULE_INIT("display-fbdev-ggimisc", 0, 1, MISC_MODULE_CONTEXT),
	GGIMISC_svga_init,
	GGIMISC_svga_exit
};

static struct misc_module_context *_MISCdl_fbdev[] = {
	&GGIMISC_fbdev,
	NULL
};

EXPORTFUNC
int GGIMISCdl_fbdev(int item, void **itemptr);

int GGIMISCdl_fbdev(int item, void **itemptr)
{
	struct misc_module_context ***modulesptr;

	switch (item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct misc_module_context ***)itemptr;
		*modulesptr = _MISCdl_fbdev;
		return GGI_OK;

	default:
		*itemptr = NULL;
	}			/* switch */

	return GGI_ENOTFOUND;
}
