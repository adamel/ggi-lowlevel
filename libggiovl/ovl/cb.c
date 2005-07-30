/* $Id: cb.c,v 1.10 2004/12/14 16:48:58 cegger Exp $
******************************************************************************

   LibOVL: Coordinate Base functions

   Copyright (C) 2002 Brian S. Julin    [bri@tull.umassp.edu]
   Copyright (C) 2001 Christoph Egger   [Christoph_Egger@t-online.de]

   Permission is hereby granted, free of charge, to any person obtaining a
   copy of this software and associated documentation files (the "Software"),
   to deal in the Software without restriction, including without limitation
   the rights to use, copy, modify, merge, publish, distribute, sublicense,
   and/or sell copies of the Software, and to permit persons to whom the
   Software is furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies of substantial portions of the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

******************************************************************************
*/

#include "config.h"
#include <ggi/internal/ovl.h>
#include <ggi/internal/ovl_debug.h>
#include <ggi/internal/galloc_ops.h>

#include <string.h>

/* Define some read-only default coordinate bases for simple objects.  
 * Save space when coordinate bases are not used. 
 */ 
struct ggi_ll_cb _ovl_defcb_pixels = {
	0, 0,			/* no position offset  */
        0, 0,			/* no sizing offset    */
        LL_COORDBASE_PIXEL | LL_COORDBASE_UNIT | /* discrete pixels */
	LL_COORDBASE_COW,	/* don't overwrite or free() this structure. */
        {1,1}, {1,1}		/* no coordinate scaling */
};

/* TODO: more like above. */

ggi_ll_cb_t _ovl_match_cb(ggiGA_resource_handle motor, ggi_ll_cb_t cb) {
	/* TODO: see if any of the above prefabricated structures will do. */
	return NULL;
}

/* Create a new ggi_ll_cb structure and attach it to the existing object.
 *
 * If cb is not NULL, the values in cb are copied from it, including 
 * the LL_COORDBASE_COW flag, which must be deleted if not desired.
 * Otherwise, reasonable default values are placed in the new structure.
 *
 * The calling function must be sure that the llobj has space for the 
 * new ggi_ll_cb_t pointer.
 *
 * A pointer to the new ggi_ll_cb structure is returned as a convenience.
 */
ggi_ll_cb_t _ovl_new_cb(ggiOvl_t ovl, ggi_ll_cb_t cb) {
	ggi_ll_cb_t result;

	LIB_ASSERT(ovl != NULL, "ovl == NULL");

	/* Create the new structure. */
	result = malloc(sizeof(struct ggi_ll_cb));
	if (result == NULL) return NULL;

	/* Fill the structure with desired values. */
	if (cb) memcpy(result, cb, sizeof(struct ggi_ll_cb));
	else {
		ggiGA_resource_handle motor;
		
		motor = ggiOvlGetMotorHandle(ovl);

		memcpy(result, &_ovl_defcb_pixels, sizeof(struct ggi_ll_cb));
		result->cb &= ~LL_COORDBASE_COW;

		if (motor == NULL) goto splice;

		result->cb = (ggiGAGetProperties(motor)->flags >> 
			      GA_FLAGSHIFT_COORDBASE) & 
		             (GA_FLAG_UNIT_MASK | GA_FLAG_COORDBASE_MASK);
	}

 splice:
	/* Attach the structure to the llobj */
	GGI_LL_FIT(ovl, GGI_LL_POS_SHIFT, GGI_LL_POS_NUMPTRS);
	GGI_LL_CB_SET(ovl) = result;
	return result;
}

/* Helper math function: Euclidian Reduce a ratio. */
void _ovl_reduce_ratio(int16_t *n, int16_t *p) {
	long v1, v2;
	if (*n > *p) { v1 = *n; v2 = *p; }
	else { v2 = *n; v1 = *p; }

	while (v2) {
	  long tmp;
	  tmp = v1 % v2;
	  v1 = v2;
	  v2 = tmp;
	}

	*n /= v1;
	*p /= v1;

	return;

}	/* _ovl_reduce_ratio */

/* Translate between user's cooordbase and snap grid positions.
 *
 * The values stored in the objects are positions on the snap grid.
 * The object's ggi_ll_cb contains multipliers/dividers/offsets that can
 * be used to convert the units in a straightforward way, because any 
 * change in the unit type will modify the multipliers/dividers 
 * appropriately.  So, except for bounds checking, the snap grid and 
 * true units are not needed, and the only challenge is to give 
 * precision while avoiding overflow.  This wouldn't be so hard if 
 * we didn't have to avoid using 64-bit values for portability.
 */

#warning These functions should not use 64-bit integers.  For now we cheat.

/* From snap grid positions to user units. */

void _ovl_xy2cb (ggi_ll_cb_t cb, long x, long y, long *xcb, long *ycb) {
	*xcb = (long)((long long)x * cb->mul.x / cb->div.x);
	x += cb->xoff;
	*ycb = (long)((long long)y * cb->mul.y / cb->div.y);
	y += cb->yoff;
}

void _ovl_wh2cb (ggi_ll_cb_t cb, long w, long h, long *wcb, long *hcb) {
	*wcb = (long)((long long)w * cb->mul.x / cb->div.x);
	w += cb->xsoff;
	*hcb = (long)((long long)h * cb->mul.y / cb->div.y);
	h += cb->ysoff;
}

void _ovl_xywh2cb (ggi_ll_cb_t cb, long x, long y, long w, long h, 
		   long *xcb, long *ycb, long *wcb, long *hcb) {
	*xcb = (long)((long long)x * cb->mul.x / cb->div.x);
	x += cb->xoff;
	*ycb = (long)((long long)y * cb->mul.y / cb->div.y);
	y += cb->yoff;
	*wcb = (long)((long long)w * cb->mul.x / cb->div.x);
	w += cb->xsoff;
	*hcb = (long)((long long)h * cb->mul.y / cb->div.y);
	h += cb->ysoff;
}

/* From user units to snap grid units.  Note these functions do not
 * check that the values are not off the sides of the snap grids -- 
 * that is the responsibility of the function that calls these functions.
 */
void _ovl_cb2xy (ggi_ll_cb_t cb, long xcb, long ycb, long *x, long *y) {
	*x -= cb->xoff;
	*x = (long)((long long)xcb * cb->div.x / cb->mul.x);
	*y -= cb->yoff;
	*y = (long)((long long)ycb * cb->div.y / cb->mul.y);
}

void _ovl_cb2wh (ggi_ll_cb_t cb, long wcb, long hcb, long *w, long *h) {
	*w -= cb->xsoff;
	*w = (long)((long long)wcb * cb->div.x / cb->mul.x);
	*h -= cb->ysoff;
	*h = (long)((long long)wcb * cb->div.y / cb->mul.y);
}

void _ovl_cb2xywh (ggi_ll_cb_t cb, long xcb, long ycb, long wcb, long hcb, 
		   long *x, long *y, long *w, long *h) {
	*x -= cb->xoff;
	*x = (long)((long long)xcb * cb->div.x / cb->mul.x);
	*y -= cb->yoff;
	*y = (long)((long long)ycb * cb->div.y / cb->mul.y);
	*w -= cb->xsoff;
	*w = (long)((long long)wcb * cb->div.x / cb->mul.x);
	*h -= cb->ysoff;
	*h = (long)((long long)wcb * cb->div.y / cb->mul.y);
}

/* Here's the tough one.  We have to adjust the multipliers. */
int ggiOvlSetCoordBase(ggiOvl_t ovl, enum ggi_ll_coordbase units,
		       long x, long y, long w, long h)
{
	ggi_ll_cb_t cb;
	ggi_coord mul1, mul2, mul3, div1, div2, div3;
	int mul4, div4;
	ggi_mode *mode;

	APP_ASSERT(ovl != NULL, "ovl == NULL");

	/* LibOvl's API doesn't honor a LL_COORDBASE_COW flag sent from the 
	 * user.  GGI_LL_CB_COW is used only internally by LibOvl.
	 * (other libs like LibBlt may allow it.)
	 */
	if (units & LL_COORDBASE_COW) return GGI_EARGINVAL;

	cb = GGI_LL_CB(ovl);

	if (cb == NULL || (cb->cb & LL_COORDBASE_COW)) {
		cb = _ovl_new_cb(ovl, cb);
	}
	if (cb == NULL) return GGI_ENOMEM;

	/* TODO: LL_COORDBASE_RESET */

	mul1.x = mul1.y = div1.x = div1.y = 1;
	mul2.x = mul2.y = div2.x = div2.y = 1;
	mul3.x = mul3.y = div3.x = div3.y = 1;
	mul4 = div4 = 1;

	if ((cb->cb ^ units) & LL_COORDBASE_SUBUNITS) {
		ggiGA_resource_handle motor;
		struct ggiGA_resource_props *motorp;

		motor = ggiOvlGetMotorHandle(ovl);
		LIB_ASSERT(motor, "ggiOvlGetMotorHandle() failed");
		motorp = ggiGAGetProperties(motor);

		if (units & LL_COORDBASE_SUBUNITS) {
			/* Changing from units to subunits */
			mul1.x = motorp->sub.motor.div_max.x;
			mul1.y = motorp->sub.motor.div_max.y;
		}
		else {
			/* Changing from subunits to units */
			div1.x = motorp->sub.motor.div_max.x;
			div1.y = motorp->sub.motor.div_max.y;
		}
	}

	/* Do trivial cases now to simplify flow logic. */
        if ((cb->cb & LL_COORDBASE_MASK) == (units & LL_COORDBASE_MASK))
		goto finish;

	APP_ASSERT(OVL_LL(ovl) != NULL, "OVL_LL(ovl) == NULL");
	mode = (OVL_LL(ovl))->vis->mode;

	if ((cb->cb & LL_COORDBASE_MASK) == LL_COORDBASE_PIXELS ||
	    (cb->cb & LL_COORDBASE_MASK) == LL_COORDBASE_DOTS) {
	  	if ((units & LL_COORDBASE_MASK) == LL_COORDBASE_PIXELS) {
			/* Changing from dots to pixels */
			div2.x = mode->dpp.x;
			div2.y = mode->dpp.y;
			goto finish;
		}
		if ((units & LL_COORDBASE_MASK) == LL_COORDBASE_DOTS) {
			/* Changing from pixels to dots */
			mul2.x = mode->dpp.x;
			mul2.y = mode->dpp.y;
			goto finish;
		}
		/* Changing from pixels or dots to physical units. */
		if ((cb->cb & LL_COORDBASE_MASK) == LL_COORDBASE_DOTS) {
			div2.x = mode->dpp.x;
			div2.y = mode->dpp.y;
		}
		mul3.x = mode->size.x;
		mul3.y = mode->size.y;
		div3.x = mode->visible.x;
		div3.y = mode->visible.y;
		switch (units & LL_COORDBASE_MASK) {
		case LL_COORDBASE_1_64_INCH:
			mul4 = 10000;
			div4 = 15875;
			break;
		case LL_COORDBASE_MICROMETER:
			mul4 = 1000;
			break;
		case LL_COORDBASE_MILLIMETER:
		default:
			break;
		}
		goto finish;
	}
	if ((units & LL_COORDBASE_MASK) == LL_COORDBASE_PIXELS ||
	    (units & LL_COORDBASE_MASK) == LL_COORDBASE_DOTS) {
	  
		/* Changing from physical units to dots or pixels */

		if ((units & LL_COORDBASE_MASK) == LL_COORDBASE_DOTS) {
			mul2.x = mode->dpp.x;
			mul2.y = mode->dpp.y;
		}
		div3.x = mode->size.x;
		div3.y = mode->size.y;
		mul3.x = mode->visible.x;
		mul3.y = mode->visible.y;
		switch (units & LL_COORDBASE_MASK) {
		case LL_COORDBASE_1_64_INCH:
			div4 = 10000;
			mul4 = 15875;
			break;
		case LL_COORDBASE_MICROMETER:
			div4 = 1000;
			break;
		case LL_COORDBASE_MILLIMETER:
		default:
			break;
		}
		goto finish;
	}
	/* Changing between physical units */
	switch (units & LL_COORDBASE_MASK) {
	case LL_COORDBASE_1_64_INCH:
		div4 = 10000;
		mul4 = 15875;
		break;
	case LL_COORDBASE_MICROMETER:
		div4 = 1000;
		break;
	case LL_COORDBASE_MILLIMETER:
	default:
		break;
	}
	switch (cb->cb & LL_COORDBASE_MASK) {
	case LL_COORDBASE_1_64_INCH:
		mul4 *= 10000;
		div4 *= 15875;
		break;
	case LL_COORDBASE_MICROMETER:
		mul4 *= 1000;
		break;
	case LL_COORDBASE_MILLIMETER:
	default:
		break;
	}

 finish:
	/* Find the new offsets as expressed in the old units. */
	x -= cb->xoff; y -= cb->yoff; w -= cb->xsoff; h -= cb->ysoff;

	/* Convert them to the new units.  Since this function isn't
	 * going to be called very often, we can get away with floats.
	 */
	x = (float)x * mul4 * mul3.x * mul2.x * mul1.x 
	  / div4 / div3.x / div2.x / div1.x;
	y = (float)y * mul4 * mul3.y * mul2.y * mul1.y 
	  / div4 / div3.y / div2.y / div1.y;
	w = (float)w * mul4 * mul3.x * mul2.x * mul1.x 
	  / div4 / div3.x / div2.x / div1.x;
	h = (float)h * mul4 * mul3.y * mul2.y * mul1.y 
	  / div4 / div3.y / div2.y / div1.y;

	/* Convert the multipliers/dividers to the new units.
	 * With the current supported units, overflow isn't going
	 * to happen here under normal use.  TODO: address overflow.
	 */
	cb->mul.x *= div4 * div3.x * div2.x * div1.x;
	cb->mul.y *= div4 * div3.y * div2.y * div1.y;
	cb->div.x *= mul4 * mul3.x * mul2.x * mul1.x;
	cb->div.y *= mul4 * mul3.y * mul2.y * mul1.y;

	/* We need to keep the ratios simplified.  Note the ratios
	 * are built from various common constant factors so reduction 
	 * should always work.
	 */
	_ovl_reduce_ratio(&cb->mul.x, &cb->div.x);
	_ovl_reduce_ratio(&cb->mul.y, &cb->div.y);

	return GALLOC_OK;
}	/* ggiOvlSetCoordBase */
