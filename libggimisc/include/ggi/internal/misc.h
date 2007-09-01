/* $Id: misc.h,v 1.6 2007/03/21 15:37:26 cegger Exp $
******************************************************************************

   LibGGIMisc extension internals.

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

#ifndef _GGI_INTERNAL_MISC_H
#define _GGI_INTERNAL_MISC_H

#include <ggi/internal/ggi.h>
#include <ggi/misc.h>


struct misc_context;

typedef int (miscfunc_waitraypos)(struct misc_context *ctxt, int32_t *x, int32_t *y);
typedef int (miscfunc_getraypos)(struct misc_context *ctxt, int32_t *x, int32_t *y);
typedef int (miscfunc_setsplitline)(struct misc_context *ctxt, int y);

struct misc_context_ops {
	miscfunc_waitraypos *waitraypos;
	miscfunc_getraypos *getraypos;
	miscfunc_setsplitline *setsplitline;
};

#define MISC_CONTEXTFLAG_PUBLIC		0x0000ffff
#define MISC_CONTEXTFLAG_PRIVATE	0xffff0000

#define MISC_CONTEXTFLAG_OPENING	0x00010000
#define MISC_CONTEXTFLAG_CLOSING	0x00020000

/*
 * A context is a visual augmented with the misc API.
 */
struct misc_context {

	struct gg_plugin plugin;

	uint32_t flags;

	/* The visual that we manage */
	struct ggi_visual *vis;

        /*
         * I choosed to let the modules handle the ops structure
         * itself (usualy as a static struct), since it will probably
         * not be really necessary to set up a stack of functions
         * implemented in different modules (as in libggi).  - eric
         */
	struct misc_context_ops  *ops;

	/* plugin private data */
	void *priv;
};


/*
 * MODULE
 *
 * A misc_module_window is a module that defines an initializer fro a
 * misc_context.
 */
typedef int (miscfunc_context_init)(struct misc_context *, const char *,
				const char *, void *);
typedef int (miscfunc_context_exit)(struct misc_context *);


#define MISC_MODULE_CONTEXT	0
struct misc_module_context {

	struct gg_module module;

	miscfunc_context_init *init; /* alloc priv and set up misc->ops */
	miscfunc_context_exit *exit; /* free priv */
};

#define MISC_PRIV(stem) STEM_API_PRIV(stem, libggimisc)
#define MISC_CONTEXT(stem) STEM_API_DATA(stem, libggimisc, struct misc_context *)

/*
******************************************************************************
 Mirror API as macros for use within targets
 The difference is, they expect a misc_context instead a stem as argument
******************************************************************************
*/

#define _ggiMiscWaitRayPos(ctxt, x, y)	(ctxt)->ops->waitraypos(ctxt, x, y)
#define _ggiMiscGetRayPos(ctxt, x, y)	(ctxt)->ops->getraypos(ctxt, x, y)
#define _ggiMiscSetSplitline(ctxt, y)	(ctxt)->ops->setsplitline(ctxt, y)

#endif /* _GGI_INTERNAL_MISC_H */
