/* $Id: buf.h,v 1.31 2007/12/07 12:37:57 cegger Exp $
******************************************************************************

   LibGGIBUF: internals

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

#ifndef _GGI_INTERNAL_BUF_H
#define _GGI_INTERNAL_BUF_H

#include <ggi/internal/ggi.h>
#include <ggi/galloc.h>

#define HAVE_STRUCT_BUF
#include <ggi/buf.h>

struct _buf_def_llobj {
GGI_LL_OBJ(6)
	struct ggi_ll_stops	stops;
	struct ggi_ll_ststate	ststate;
	struct ggi_ll_fgbg_gc	gc, gc2;
	struct ggi_ll_math_gc	mathgc;
	ggiGA_resource_handle	ga[4];
};

/* Internal functions provided in alloc.c */
GGIBUFAPIFUNC ggiBuf_t _buf_alloc_def_llobj(void);
GGIBUFAPIFUNC void _buf_free_def_llobj(ggiBuf_t buf);


/* Internal function */
GGIBUFAPIFUNC const void *_ggiBufGetConfigHandle(void);

/* This struct should never be alloced or sizeof() taken.   It is 
 * defined for the sake of bounds checkers.  Well, OK, to deceive bounds
 * checkers really.  :-) 
 */
struct ggiBuf {
	GGI_LL_OBJ(16)
};

/* These are per-visual overloads but not visible in public API */
int ggiBuf_untie(struct ggi_visual *vis, ggiBuf_t *buf);
int ggiBuf_clad(struct ggi_visual *vis, int flags, int numbufs,
		ggiBuf_t *bufs, ggiBuf_t *res);

/* Values for ggiBuf_clad's flags parameter */
#define BUF_CLAD_VISUAL		0x0001


__END_DECLS

#define BUF_CONTEXTFLAG_PUBLIC  0x0000ffff
#define BUF_CONTEXTFLAG_PRIVATE 0xffff0000

#define BUF_CONTEXTFLAG_OPENING 0x00010000
#define BUF_CONTEXTFLAG_CLOSING 0x00020000

/*-* Data types for the API functions */
typedef int (buffunc_strip)(struct ggi_visual *vis);
typedef int (buffunc_untie)(struct ggi_visual *vis,
				   ggiBuf_t *buf,
				   ggiGA_resource_handle carb_h,
				   ggiGA_resource_handle tank_h
				   );
typedef int (buffunc_clad)(struct ggi_visual *vis,
				  int flags, int numbufs,
				  ggiBuf_t *bufs, ggiBuf_t *res);
typedef ggiBuf_t (buffunc_tie)(ggi_visual_t vis, 
				      ggiGA_resource_handle motor_h,
				      ggiGA_resource_handle carb_h,
				      ggiGA_resource_handle tank_h,
				      int narg, void *args);

struct buf_ops {
	buffunc_strip	*strip;
	buffunc_untie	*untie;
	buffunc_clad	*clad;
	buffunc_tie	*tie;
};

struct buf_context {
        struct gg_plugin plugin;

        uint32_t flags;

        /* The visual that we manage */
        struct ggi_visual *vis;

        /* */
        struct buf_ops *ops;

	/* pointer is needed to override libggi's getapi function */
	ggifunc_getapi		*getapi;
	void 			*cfghand; /* Hack for storage sublibs */

	struct ggi_ll_stops def_ops;

	/*-* Other structure members */
	int is_clad;
	struct ggi_visual_opdraw * old_opdraw;

	/* We are clad with this Alpha buffer */
	ggiBuf_t abuf;
	int achannel;			/* In-channel Alpha if true  */
	struct ggi_ll_fgbg_gc agc;	/* hw state shadowed here.   */
	struct ggi_ll_fgbg_gc agc2;	/* hw state shadowed here.   */
	struct ggi_ll_math_gc amathgc;	/* hw state shadowed here.   */

	/* We are clad with this Z buffer */
	ggiBuf_t zbuf;
	struct ggi_ll_fgbg_gc zgc;      /* hw state shadowed here. */
	struct ggi_ll_fgbg_gc zgc2;     /* hw state shadowed here. */
	struct ggi_ll_math_gc zmathgc;  /* hw state shadowed here. */

	ggiGA_resource_list *reqlist;  /* Pointer to application provided
					* "global" request list for lazy API
					*/

	void *priv;
};

/*
 *  MODULE
 *
 * A buf_module_context is a module that defines an initializer for a
 * buf_context.
 */
typedef int (buffunc_context_init)(struct buf_context *,
                                        const char *,
                                        const char *,
                                        void *);
typedef int (buffunc_context_exit)(struct buf_context *);

#define BUF_MODULE_CONTEXT      0
struct buf_module_context {

        struct gg_module module;
        buffunc_context_init *init; /* alloc priv and set up resource->ops */
        buffunc_context_exit *exit; /* free priv */
};

#define BUF_PRIV(stem) STEM_API_PRIV(stem, libggibuf)
#define BUF_CONTEXT(stem) STEM_API_DATA(stem, libggibuf, struct buf_context *)

#endif /* _GGI_INTERNAL_BUF_H */
