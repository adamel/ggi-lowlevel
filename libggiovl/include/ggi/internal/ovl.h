/* $Id: ovl.h,v 1.13 2004/11/03 21:48:43 cegger Exp $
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

#include <ggi/internal/internal.h>
#include <ggi/galloc.h>

#define HAVE_STRUCT_OVL
#include <ggi/ovl.h>

__BEGIN_DECLS

/* Exported variables */
#ifdef BUILDING_LIBOVL
extern ggi_extid    _ovlID;
#else
IMPORTVAR ggi_extid _ovlID;
#endif

extern struct ggi_ll_cb _ovl_defcb_pixels;

__END_DECLS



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
	ggi_visual	*vis;	/* Visual that owns this overlay. */
	sint32		slot;   /* Hidden flag/priority vs others in group */
};
typedef struct ggiOvl_llpriv * ggiOvl_llpriv_t;

#define OVL_LL_SET(obj) \
(obj)->ptrs[((obj)->map>>GGI_LL_EXTPRIV_SHIFT)&GGI_LL_ATTRIB_MASK]
#define OVL_LL(obj)	(ggiOvl_llpriv_t)OVL_LL_SET(obj)


/* Internal functions provided in alloc.c */
ggiOvl_t _ovl_newovl(ggi_visual *vis);

/* Internal functions provided in cb.c */
ggi_ll_cb_t _ovl_match_cb(ggiGA_resource_handle motor, ggi_ll_cb_t cb);
ggi_ll_cb_t _ovl_new_cb(ggiOvl_t ovl, ggi_ll_cb_t cb);
void _ovl_reduce_ratio(sint16 *n, sint16 *p);
void _ovl_xy2cb (ggi_ll_cb_t cb, long x, long y, long *xcb, long *ycb);
void _ovl_wh2cb (ggi_ll_cb_t cb, long w, long h, long *wcb, long *hcb);
void _ovl_xywh2cb (ggi_ll_cb_t cb, long x, long y, long w, long h, 
		   long *xcb, long *ycb, long *wcb, long *hcb);
void _ovl_cb2xy (ggi_ll_cb_t cb, long xcb, long ycb, long *x, long *y);
void _ovl_cb2wh (ggi_ll_cb_t cb, long wcb, long hcb, long *w, long *h);
void _ovl_cb2xywh (ggi_ll_cb_t cb, long xcb, long ycb, long wcb, long hcb, 
		   long *x, long *y, long *w, long *h);


/* Data types for the API functions */
typedef int (OvlTie)(ggi_visual_t vis, ggiOvl_t ovl);

typedef int (OvlSetImage)(ggiOvl_t ovl, ggi_visual_t vis,
			long x, long y, unsigned char *alpha);


typedef int (OvlSetPos)(ggiOvl_t ovl, long x, long y, 
			ggi_ll_cb_t cb, 
			ggi_ll_pos_t pos, 
			ggi_ll_lense_t lense, 
			ggiOvl_llpriv_t priv,
			ggiGA_resource_handle motor, 
			struct ggiGA_resource_props *motorp);

typedef int (OvlSetSize)(ggiOvl_t ovl, long w, long h,
			ggi_ll_cb_t cb, 
			ggi_ll_pos_t pos, 
			ggiOvl_llpriv_t priv,
			ggiGA_resource_handle motor, 
			struct ggiGA_resource_props *motorp);

typedef int (OvlSetLense)(ggiOvl_t ovl, long lx, long ly, long lw, long lh,
			  ggi_ll_cb_t cb, 
			  ggi_ll_pos_t pos, 
			  ggi_ll_lense_t lense, 
			  ggiOvl_llpriv_t priv,
			  ggiGA_resource_handle motor, 
			  struct ggiGA_resource_props *motorp);

typedef int (OvlSetVals)(ggiOvl_t ovl, long x, long y, long w, long h,
			 long lx, long ly, long lw, long lh,
			 ggi_ll_cb_t cb, 
			 ggi_ll_pos_t pos, 
			 ggi_ll_lense_t lense, 
			 ggiOvl_llpriv_t priv,
			 ggiGA_resource_handle motor, 
			 struct ggiGA_resource_props *motorp);

typedef int (OvlSetPriority)(ggiOvl_t ovl, uint32 slot, int swap, 
			     ggiOvl_llpriv_t priv);
typedef int (OvlSetFlags)(ggiOvl_t ovl, enum ggiOvl_flags flags,
			  ggiOvl_llpriv_t priv);

typedef int (OvlShow)(ggiOvl_t ovl, ggiOvl_llpriv_t priv);
typedef int (OvlHide)(ggiOvl_t ovl, ggiOvl_llpriv_t priv);

typedef int (OvlEnable)(ggiOvl_t ovl);
typedef int (OvlDisable)(ggiOvl_t ovl);


typedef struct ovlpriv {
	OvlTie		*tie;

	OvlSetImage	*setimage;

	OvlSetPos	*setpos;
	OvlSetSize	*setsize;
	OvlSetLense	*setlense;
	OvlSetVals	*setvals;

	OvlSetPriority	*setpriority;
	OvlSetFlags	*setflags;

	OvlShow		*show;
	OvlHide		*hide;

	OvlEnable	*enable;
	OvlDisable	*disable;

	ggiGA_resource_list *reqlist;  /* Pointer to application provided 
					  "global" request list for lazy API */

	void *priv;	/* Here sublibs can store visual specific private data.
			   If you have more than one sublib (for each visual)
			   that needs private data, just add more pointers or
			   add the data fields directly in this structure. */
} ovlpriv;

/* Used to access the ovlpriv structure for a particular visual. */
#define LIBGGI_OVLEXT(vis) ((ovlpriv *)LIBGGI_EXT((vis),_ovlID))

int _ggiOvlSync(ggiOvl_t ovl);

#endif /* _GGI_INTERNAL_OVL_H */
