/*
******************************************************************************

   LibOVL: extension API header file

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

#ifndef _GGI_OVL_H
#define _GGI_OVL_H

#ifndef _GGI_INTERNAL_GII_H
#include <ggi/ggi.h>
#endif

__BEGIN_DECLS

#include <ggi/galloc.h>

/* Extension management
 */
int ggiOvlInit(void);
int ggiOvlExit(void);

int ggiOvlAttach(ggi_visual_t vis, ggiGA_resource_list *reqlist);
int ggiOvlDetach(ggi_visual_t vis);


/* Structure
 */

#ifdef HAVE_STRUCT_OVL
typedef struct ggiOvl *ggiOvl_t;
#else
struct ggiOvl { };

typedef struct ggiOvl *ggiOvl_t;
#endif


/* Flags
 */

enum ggiOvl_flags {

	/* autotrack-feature */
	OVL_FLAGS_AUTOTRACK	= GA_FLAG_AUTOTRACK,

	/* priority flag */
	OVL_FLAGS_ALWAYS_ON_TOP	= GA_FLAG_ALWAYS_ON_TOP,
};



/* API functions
 */

/* type is always a subtype of either
 * GA_RT_SPRITE_*, GA_RT_VIDEO_* or GA_RT_WINDOW_*.
 * Otherwise, everything fails.
 */

/* On-the-fly beginners interface */

ggiOvl_t ggiOvlCreateSprite(ggi_visual_t vis,
			    long width, long height,
			    enum ggiGA_resource_type subtype,
			    enum ggiOvl_flags flags);

ggiOvl_t ggiOvlCreateWindow(ggi_visual_t vis,
			    long width, long height,
			    enum ggiGA_resource_type subtype,
			    enum ggiOvl_flags flags);

ggiOvl_t ggiOvlCreateVideo(ggi_visual_t vis,
			   long width, long height,
			   enum ggiGA_resource_type subtype,
			   enum ggiOvl_flags flags);

int ggiOvlClearMotorProperties (struct ggiGA_resource_props *prop);
int ggiOvlClearCarbProperties  (struct ggiGA_resource_props *prop);
int ggiOvlClearTankProperties  (struct ggiGA_resource_props *prop);

ggiOvl_t ggiOvlCreate(ggi_visual_t vis,
		      struct ggiGA_resource_props *prop_motor,
		      struct ggiGA_resource_props *prop_carb,
		      struct ggiGA_resource_props *prop_tank,
		      enum ggiGA_resource_type type);

ggiOvl_t ggiOvlCreateInGroup(ggi_visual_t vis, ggiOvl_t group_leader,
			     struct ggiGA_resource_props *prop_tank);

int ggiOvlDestroyOvl(ggiOvl_t *ovl);


/* Interface for the LibGAlloc adept. */

int ggiOvlAdd(ggiGA_resource_list *reqlist,
	      struct ggiGA_resource_props *prop_motor,
	      struct ggiGA_resource_props *prop_carb,
	      struct ggiGA_resource_props *prop_tank,
	      struct ggiGA_resource_props *prop_tank_cap,
	      enum ggiGA_resource_type type,
	      ggiGA_resource_handle *handle_motor,
	      ggiGA_resource_handle *handle_carb,
	      ggiGA_resource_handle *handle_tank,
	      ggiGA_resource_handle *handle_tank_cap);

int ggiOvlAdd2Group(ggiGA_resource_list *reqlist,
		    struct ggiGA_resource_props *prop_tank,
		    struct ggiGA_resource_props *prop_tank_cap,
		    ggiGA_resource_handle handle_carb,
		    ggiGA_resource_handle *handle_tank,
		    ggiGA_resource_handle *handle_tank_cap);

ggiOvl_t ggiOvlTie(ggi_visual_t vis,
		   ggiGA_resource_handle handle_motor,
		   ggiGA_resource_handle handle_carb,
		   ggiGA_resource_handle handle_tank);

int ggiOvlUntie(ggiOvl_t *ovl);

ggiGA_resource_handle ggiOvlGetMotorHandle	(ggiOvl_t ovl);
ggiGA_resource_handle ggiOvlGetCarbHandle	(ggiOvl_t ovl);
ggiGA_resource_handle ggiOvlGetTankHandle	(ggiOvl_t ovl);

int ggiOvlHide(ggiOvl_t ovl);
int ggiOvlIsHidden(ggiOvl_t ovl);
int ggiOvlShow(ggiOvl_t ovl);
int ggiOvlSetPriority(ggiOvl_t ovl, int slot, int swap);
int ggiOvlGetPriority(ggiOvl_t ovl, int *slot);

<<<<<<< ovl.h
int ggiOvlSetPos(ggiOvl_t ovl, long x, long y);
int ggiOvlMove(ggiOvl_t ovl, long x, long y);
int ggiOvlGetPos(ggiOvl_t ovl, long *x, long *y);
int ggiOvlSetSize(ggiOvl_t ovl, long w, long h);
int ggiOvlGetSize(ggiOvl_t ovl, long *x, long *y);
int ggiOvlSetZoom(ggiOvl_t ovl, long x, long y, long w, long h);
int ggiOvlGetZoom(ggiOvl_t ovl, long *x, long *y);
int ggiOvlSetVals(ggiOvl_t ovl, long x, long y, long w, long h,
		  long zx, long zy, long zw, long zh);

int ggiOvlSetCoordBase(ggiOvl_t ovl, unsigned int flags, x, y, sx, sy);

int ggiOvlSetFlags(ggiOvl_t, unsigned int flags);

=======

void *ggiOvl2Buf(ggiOvl_t ovl);

int ggiOvlSetFlags(ggiOvl_t ovl, enum ggiOvl_flags flags);
enum ggiOvl_flags ggiOvlGetFlags(ggiOvl_t ovl);

int ggiOvlSetPriority(ggiOvl_t ovl, uint32 slot, int swap);
int ggiOvlGetPriority(ggiOvl_t ovl, uint32 *slot);



/* Note, this don't change the internal coordbase. It merely tells
 * the overlay resource, which coordbase the params of the following
 * called APIs (i.e. ggiOvlSetPos(), ggiOvlMove(), ...) have.
 * This allows to set some values in dots even the overlay resource
 * only uses pixels internally.
 */
int ggiOvlSetCoordBase(ggiOvl_t ovl, unsigned int val);


>>>>>>> 1.12
/* Set the given image (vis) to the ovl-area with grabbing the image
 * from a visual at pos (x,y)
 */
int ggiOvlSetImage(ggiOvl_t ovl, ggi_visual_t vis,
<<<<<<< ovl.h
		   long x, long y, unsigned char *alpha);


=======
			long x, long y, unsigned char *alpha);


/* set the ovl-area to the position (x,y), where (x,y) is the top-left
 * corner of the ovl-area. If the overlay must be positioned on a
 * "snap to" grid, then the actual coordinates used will be rounded
 * down to nearest coordinates that fit on the grid.
 */
int ggiOvlSetPos(ggiOvl_t ovl, long x, long y);
int ggiOvlGetPos(ggiOvl_t ovl, long *x, long *y);


/* moves the overlay at (x,y) If the overlay must be positioned
 * on a "snap to" grid, then the actual coordinates used will be
 * rounded down to nearest coordinates that fit on the grid.
 */
int ggiOvlMove(ggiOvl_t ovl, long x, long y);





/* set the size of the ovl-area. Note, this doesn't change the
 * storage size. It works for resources, that can do pixel doubling,
 * for example, otherwise it fails. If the overlay must be positioned
 * on a "snap to" grid, then the given size (w,h) will be rounded down
 * to nearest coordinates that fit on the grid.
 */
int ggiOvlSetSize(ggiOvl_t ovl, long w, long h);
int ggiOvlGetSize(ggiOvl_t ovl, long *w, long *h);


int ggiOvlSetZoom(ggiOvl_t ovl, long x, long y, long w, long h, int keep_ratio);
int ggiOvlGetZoom(ggiOvl_t ovl, long *x, long *y, long *w, long *h);



/* shows/hides the ovl-area
 */
int ggiOvlShow(ggiOvl_t ovl);
int ggiOvlHide(ggiOvl_t ovl);
int ggiOvlIsHidden(ggiOvl_t ovl);


/* enables/disables the ovl-area
 */
int ggiOvlEnable(ggiOvl_t ovl);
int ggiOvlDisable(ggiOvl_t ovl);
int ggiOvlIsEnabled(ggiOvl_t ovl);



>>>>>>> 1.12
__END_DECLS

#endif /* _GGI_OVL_H */
