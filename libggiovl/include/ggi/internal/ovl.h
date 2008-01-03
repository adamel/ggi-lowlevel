/* $Id: ovl.h,v 1.17 2007/12/07 12:37:57 cegger Exp $
******************************************************************************

   LibOVL: extension internals

   Copyright (C) 2002 Brian S. Julin    [bri@tull.umassp.edu]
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

#ifndef _GGI_INTERNAL_OVL_H
#define _GGI_INTERNAL_OVL_H

#include <ggi/internal/ggi.h>
#include <ggi/galloc.h>

#define HAVE_STRUCT_OVL
#include <ggi/ovl.h>

__BEGIN_DECLS

extern struct ggi_ll_cb _ovl_defcb_pixels;

__END_DECLS

#define OVL_CONTEXTFLAG_PUBLIC  0x0000ffff
#define OVL_CONTEXTFLAG_PRIVATE 0xffff0000

#define OVL_CONTEXTFLAG_OPENING 0x00010000
#define OVL_CONTEXTFLAG_CLOSING 0x00020000


/* Internal data types */

/* This struct should never be alloced or sizeof() taken.   It is 
 * defined for the sake of bounds checkers.  Well, OK, to deceive bounds
 * checkers really.  :-) 
 */
#define GGI_LL_MAX_NUM_PTRS 16
struct ggiOvl {
	GGI_LL_OBJ(GGI_LL_MAX_NUM_PTRS)
};

struct ggiOvl_llpriv {
	struct ggi_visual *vis;	/* Visual that owns this overlay. */
	int32_t slot;   /* Hidden flag/priority vs others in group */
};

#define OVL_LL_SET(obj) \
(obj)->ptrs[((obj)->map>>GGI_LL_EXTPRIV_SHIFT)&GGI_LL_ATTRIB_MASK]
#define OVL_LL(obj)	(struct ggiOvl_llpriv *)OVL_LL_SET(obj)


/* Internal functions provided in alloc.c */
ggiOvl_t _ovl_newovl(struct ggi_visual *vis);

/* Internal functions provided in cb.c */
ggi_ll_cb_t _ovl_match_cb(ggiGA_resource_handle motor, ggi_ll_cb_t cb);
ggi_ll_cb_t _ovl_new_cb(ggiOvl_t ovl, ggi_ll_cb_t cb);
void _ovl_reduce_ratio(int16_t *n, int16_t *p);
void _ovl_xy2cb (ggi_ll_cb_t cb, long x, long y, long *xcb, long *ycb);
void _ovl_wh2cb (ggi_ll_cb_t cb, long w, long h, long *wcb, long *hcb);
void _ovl_xywh2cb (ggi_ll_cb_t cb, long x, long y, long w, long h, 
		   long *xcb, long *ycb, long *wcb, long *hcb);
void _ovl_cb2xy (ggi_ll_cb_t cb, long xcb, long ycb, long *x, long *y);
void _ovl_cb2wh (ggi_ll_cb_t cb, long wcb, long hcb, long *w, long *h);
void _ovl_cb2xywh (ggi_ll_cb_t cb, long xcb, long ycb, long wcb, long hcb, 
		   long *x, long *y, long *w, long *h);


/* Data types for the API functions */
typedef int (ovlfunc_tie)(struct gg_stem *stem, ggiOvl_t ovl);

typedef int (ovlfunc_setimage)(ggiOvl_t ovl, struct gg_stem *stem,
			long x, long y, unsigned char *alpha);


typedef int (ovlfunc_setpos)(ggiOvl_t ovl, long x, long y, 
			ggi_ll_cb_t cb, 
			ggi_ll_pos_t pos, 
			ggi_ll_lense_t lense, 
			struct ggiOvl_llpriv *priv,
			ggiGA_resource_handle motor, 
			struct ggiGA_resource_props *motorp);

typedef int (ovlfunc_setsize)(ggiOvl_t ovl, long w, long h,
			ggi_ll_cb_t cb, 
			ggi_ll_pos_t pos, 
			struct ggiOvl_llpriv *priv,
			ggiGA_resource_handle motor, 
			struct ggiGA_resource_props *motorp);

typedef int (ovlfunc_setlense)(ggiOvl_t ovl, long lx, long ly, long lw, long lh,
			  ggi_ll_cb_t cb, 
			  ggi_ll_pos_t pos, 
			  ggi_ll_lense_t lense, 
			  struct ggiOvl_llpriv *priv,
			  ggiGA_resource_handle motor, 
			  struct ggiGA_resource_props *motorp);

typedef int (ovlfunc_setvals)(ggiOvl_t ovl, long x, long y, long w, long h,
			 long lx, long ly, long lw, long lh,
			 ggi_ll_cb_t cb, 
			 ggi_ll_pos_t pos, 
			 ggi_ll_lense_t lense, 
			 struct ggiOvl_llpriv *priv,
			 ggiGA_resource_handle motor, 
			 struct ggiGA_resource_props *motorp);

typedef int (ovlfunc_setpriority)(ggiOvl_t ovl, uint32_t slot, int swap, 
			     struct ggiOvl_llpriv *priv);
typedef int (ovlfunc_setflags)(ggiOvl_t ovl, enum ggiOvl_flags flags,
			  struct ggiOvl_llpriv *priv);

typedef int (ovlfunc_show)(ggiOvl_t ovl, struct ggiOvl_llpriv *priv);
typedef int (ovlfunc_hide)(ggiOvl_t ovl, struct ggiOvl_llpriv *priv);

typedef int (ovlfunc_enable)(ggiOvl_t ovl);
typedef int (ovlfunc_disable)(ggiOvl_t ovl);


struct ovl_ops {
	ovlfunc_tie *tie;

	ovlfunc_setimage *setimage;

	ovlfunc_setpos *setpos;
	ovlfunc_setsize *setsize;
	ovlfunc_setlense *setlense;
	ovlfunc_setvals *setvals;

	ovlfunc_setpriority *setpriority;
	ovlfunc_setflags *setflags;

	ovlfunc_show *show;
	ovlfunc_hide *hide;

	ovlfunc_enable *enable;
	ovlfunc_disable *disable;
};


struct ovl_context {
	struct gg_plugin plugin;

	uint32_t flags;

	/* The visual that we manage */
	struct ggi_visual *vis;

	/* */
	struct ovl_ops *ops;

	ggiGA_resource_list *reqlist;  /* Pointer to application provided 
					  "global" request list for lazy API */
	void *priv;
};

/*
 *  MODULE
 *
 * A ovl_module_context is a module that defines an initializer for a
 * ovl_context.
 */
typedef int (ovlfunc_context_init)(struct ovl_context *,
                                        const char *,
                                        const char *,
                                        void *);
typedef int (ovlfunc_context_exit)(struct ovl_context *);

#define OVL_MODULE_CONTEXT      0
struct ovl_module_context {

        struct gg_module module;
        ovlfunc_context_init *init; /* alloc priv and set up resource->ops */
        ovlfunc_context_exit *exit; /* freee priv */
};

/* Used to access the ovlpriv structure for a particular visual. */
#define OVL_PRIV(stem) STEM_API_PRIV(stem, libggiovl)
#define OVL_CONTEXT(stem) STEM_API_DATA(stem, libggiovl, struct ovl_context *)

int _ggiOvlSync(ggiOvl_t ovl);

#endif /* _GGI_INTERNAL_OVL_H */
