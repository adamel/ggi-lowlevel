/* $Id: ovl.c,v 1.31 2004/12/14 16:48:58 cegger Exp $
******************************************************************************

   LibOVL: misc API functions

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

#include "config.h"
#include <ggi/internal/ovl.h>
#include <ggi/internal/ovl_debug.h>
#include <ggi/internal/galloc_ops.h>


ggiGA_resource_handle ggiOvlGetMotorHandle(ggiOvl_t ovl)
{
	ggiGA_resource_handle *hand;

	APP_ASSERT(ovl != NULL, "ovl == NULL");

	hand = GA_LL(ovl);
	if (hand == NULL) return NULL;

	while (*hand != NULL) {
		if (ggiGAIsMotor(*hand)) break;
		hand++;
	}

	return *hand;
}	/* ggiOvlGetMotorHandle */


ggiGA_resource_handle ggiOvlGetTankHandle(ggiOvl_t ovl, int which)
{
	ggiGA_resource_handle *hand;

	APP_ASSERT(ovl != NULL, "ovl == NULL");

	hand = GA_LL(ovl);
	if (hand == NULL) return NULL;

	while (*hand != NULL) {
		if (ggiGAIsTank(*hand) && !(which--)) break;
		hand++;
	}

	return *hand;
}	/* ggiOvlGetTankHandle */


ggiGA_resource_handle ggiOvlGetCarbHandle(ggiOvl_t ovl)
{
	ggiGA_resource_handle *hand;

	APP_ASSERT(ovl != NULL, "ovl == NULL");

	hand = GA_LL(ovl);
	if (hand == NULL) return NULL;

	while (*hand != NULL) {
		if (ggiGAIsCarb(*hand)) break;
		hand++;
	}

	return *hand;
}	/* ggiOvlGetCarbHandle */


/* Fills properties with useful default values */
int ggiOvlClearMotorProperties(struct ggiGA_resource_props *prop)
{
	int rc = GALLOC_OK;
	APP_ASSERT(prop != NULL, "prop == NULL");

	rc = ggiGAClearMotorProperties(prop);
	LIB_ASSERT(rc == GALLOC_OK, "ggiGAClearMotorProperties() failed");

	/* Add Ovl-specific massaging here */

	return rc;
}	/* ggiOvlClearMotorProperties */


int ggiOvlClearCarbProperties(struct ggiGA_resource_props *prop)
{
	int rc = GALLOC_OK;
	APP_ASSERT(prop != NULL, "prop == NULL");

	rc = ggiGAClearCarbProperties(prop);
	LIB_ASSERT(rc == GALLOC_OK, "ggiGAClearCarbProperties() failed");

	/* Add Ovl-specific massaging here */

	return rc;
}	/* ggiOvlClearCarbProperties */


int ggiOvlClearTankProperties(struct ggiGA_resource_props *prop)
{
	int rc = GALLOC_OK;
	APP_ASSERT(prop != NULL, "prop == NULL");

	rc = ggiGAClearTankProperties(prop);
	LIB_ASSERT(rc == GALLOC_OK, "ggiGAClearTankProperties() failed");

	/* Add Ovl-specific massaging here */

	return rc;
}	/* ggiOvlClearTankProperties */


int ggiOvlGetPos(ggiOvl_t ovl, long *x, long *y)
{
	ggi_ll_pos_t	pos;
	ggi_ll_cb_t	cb;

	APP_ASSERT(ovl != NULL, "ovl == NULL");
	
	pos = GGI_LL_POS(ovl);
	cb  = GGI_LL_CB(ovl);
	if (cb == NULL) { /* No coordbase modification */
		if (pos == NULL) { /* Positionless */
#warning deduce 0,0 position from snap grid.
			*x = *y = 0;
		} else {
			*x = pos->x;
			*y = pos->y;
		}
	} else {
		if (pos == NULL) _ovl_xy2cb(cb, 0, 0, x, y);
		else _ovl_xy2cb(cb, pos->x, pos->y, x, y);
	}	/* if */

	return GGI_OK;
}	/* ggiOvlGetPos */


int ggiOvlGetSize(ggiOvl_t ovl, long *w, long *h)
{

	ggi_ll_pos_t	pos;
	ggi_ll_cb_t	cb;

	APP_ASSERT(ovl != NULL, "ovl == NULL");
	APP_ASSERT(w != NULL, "w == NULL");
	APP_ASSERT(h != NULL, "h == NULL");
	
	pos = GGI_LL_POS(ovl);
	cb  = GGI_LL_CB(ovl);
	if (cb == NULL) { /* No coordbase modification */
		if (pos == NULL) { /* Sizeless */
#warning deduce smallest size from snap grid.
			*w = *h = 0;
		} else {
			*w = pos->w;
			*h = pos->h;
		}
	} else {
		if (pos == NULL) _ovl_wh2cb(cb, 0, 0, w, h);
		else _ovl_wh2cb(cb, pos->x, pos->y, w, h);
	}	/* if */

	return GALLOC_OK;
}	/* ggiOvlGetSize */


int ggiOvlGetLense(ggiOvl_t ovl, long *x, long *y, long *w, long *h)
{
	ggi_ll_lense_t	lense;
	ggi_ll_cb_t	cb;

	APP_ASSERT(ovl != NULL, "ovl == NULL");
	APP_ASSERT(x != NULL, "x == NULL");
	APP_ASSERT(y != NULL, "y == NULL");
	APP_ASSERT(w != NULL, "w == NULL");
	APP_ASSERT(h != NULL, "h == NULL");
	
	lense = GGI_LL_LENSE(ovl);
	cb  = GGI_LL_CB(ovl);

	if (lense == NULL) { /* No lense */
		ggiOvlGetPos(ovl, x, y);
		ggiOvlGetSize(ovl, w, h);
	}
	else if (cb == NULL) { /* No coordbase modification */
		*x = lense->x;
		*y = lense->y;
		*w = lense->w;
		*h = lense->h;
	} else {
		_ovl_xywh2cb(cb, lense->x, lense->y, lense->w, lense->h, 
			     x, y, w, h);
	}	/* if */

	return GGI_OK;
}	/* ggiOvlGetZoom */


int ggiOvlGetPriority(ggiOvl_t ovl, uint32_t *slot)
{
	ggiOvl_llpriv_t	ovlext;

	APP_ASSERT(ovl != NULL, "ovl == NULL");

	ovlext = OVL_LL(ovl);

	LIB_ASSERT(ovlext, "ovlext == NULL");

	*slot = ovlext->slot;

	return GGI_OK;
}	/* ggiOvlGetPriority */


enum ggiOvl_flags ggiOvlGetFlags(ggiOvl_t ovl)
{
	APP_ASSERT(ovl != NULL, "ovl == NULL");

#warning TODO

	return 0;
}	/* ggiOvlGetFlags */


int _ggiOvlSync(ggiOvl_t ovl)
{
	APP_ASSERT(ovl != NULL, "ovl == NULL");

#warning TODO

	return GALLOC_OK;
}	/* _ggiOvlSync */
