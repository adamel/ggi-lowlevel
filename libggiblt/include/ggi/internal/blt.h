/* $Id: blt.h,v 1.12 2007/12/07 12:37:57 cegger Exp $
******************************************************************************

   LibBLT: extension internals

   Copyright (C) 2001 Christoph Egger   [Christoph_Egger@t-online.de]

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

#ifndef _GGI_INTERNAL_BLT_H
#define _GGI_INTERNAL_BLT_H

#include <ggi/internal/ggi.h>
#include <ggi/galloc.h>
#include <ggi/internal/galloc_ops.h>
#include <ggi/mmutil.h>

#define HAVE_STRUCT_BLT
#include <ggi/blt.h>

#define BLT_CONTEXTFLAG_PUBLIC	0x0000ffff
#define BLT_CONTEXTFLAG_PRIVATE	0xffff0000

#define BLT_CONTEXTFLAG_OPENING	0x00010000
#define BLT_CONTEXTFLAG_CLOSING	0x00020000


/* Data types for the API functions */
typedef ggiBlt_t (bltfunc_tie)(ggiGA_resource_handle *handles, int numhandles);
typedef int (bltfunc_untie)(ggiBlt_t *blt);

struct blt_ops {
	bltfunc_tie *tie;
	bltfunc_untie *untie;

	void *priv;	/* Here sublibs can store visual specific private data.
			   If you have more than one sublib (for each visual)
			   that needs private data, just add more pointers or
			   add the data fields directly in this structure. */
};

struct ggiBlt_bob {
	ggi_pixel keyval, keymask;
	enum ggi_ll_rop rop;
	enum ggi_ll_math math;
	enum ggiBlt_bob_flags flags;
	ggiGA_resource_handle tank_h, carb_h;
	void *read, *write;
};

struct blt_context {

	struct gg_plugin plugin;

	uint32_t flags;

	/* The visual that we manage */
	struct ggi_visual *vis;

	/* */
	struct blt_ops *ops;

	ggiGA_resource_list *reqlist;  /* Pointer to application provided 
					  "global" request list for lazy API */

        /*
         * I choosed to let the modules handle the ops structure
         * itself (usualy as a static struct), since it will probably
         * not be really necessary to set up a stack of functions
         * implemented in different modules (as in libggi).  - eric
         */

	batchop_t trans, sink;

	struct ggiGA_resource_props *req_carb_props;

	ggiGA_resource_handle *handles, def_carb_h;
	int numhandles;

	void *priv;
};

/*
 *  MODULE
 *
 * A blt_module_context is a module that defines an initializer for a
 * blt_context.
 */
typedef int (bltfunc_context_init)(struct blt_context *,
					const char *,
					const char *,
					void *);
typedef int (bltfunc_context_exit)(struct blt_context *);

#define BLT_MODULE_CONTEXT	0
struct blt_module_context {

	struct gg_module module;
	bltfunc_context_init *init; /* alloc priv and set up resource->ops */
	bltfunc_context_exit *exit; /* freee priv */
};

/* Used to access the bltpriv structure for a particular visual. */
#define BLT_PRIV(stem) STEM_API_PRIV(stem, libggiblt)
#define BLT_CONTEXT(stem) STEM_API_DATA(stem, libggiblt, struct blt_context *)


#endif /* _GGI_INTERNAL_BLT_H */
