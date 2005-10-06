/* $Id: stubs.c,v 1.20 2005/10/06 08:59:37 cegger Exp $
******************************************************************************

   LibOVL: extension stubs

   Copyright (C) 2000 Christoph Egger   [Christoph_Egger@t-online.de]
   Copyright (C) 2002 Brian S. Julin    [bri@tull.umassp.edu]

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

ggiOvl_t ggiOvlTie(ggi_visual_t vis,
		   ggiGA_resource_handle motor,
                   ggiGA_resource_handle carb,
                   ggiGA_resource_handle tank)

{
	int rc = GALLOC_OK;
	struct ggiGA_resource_props *motorp;
	ggiGA_resource_list reslist;
	ggi_ll_cb_t cb;
	ggi_ll_pos_t pos;
	ggi_ll_lense_t lense;
	ggiOvl_t ovl;
	
	if (motor == NULL
	    || tank == NULL
	    || carb == NULL)
	{
		/* invalid argument */
		goto err0;
	}	/* if */

	if (ggiGAIsFailed(motor)
	   || ggiGAIsFailed(tank)
	   || ggiGAIsFailed(carb))
	{
		/* These are not approved/active resources. */
		goto err0;
	}	/* if */


	ovl = _ovl_newovl(ggiGAGetVisual(motor));
	if (!ovl) {
		/* not enough memory */
		goto err0;
	}	/* if */

#if 0
	res = GA_LL(ovl);
	LIB_ASSERT(res != NULL, "no res object found");
#endif
	reslist = ggiGACreateList();
	if (reslist == NULL) goto err0;

	/* Copy resources into the new object.
	 * XXX Note: ggiGAAppend() is black-ops.  We should perhaps
	 * have something in grey-ops if not the external API 
	 * to copy a single resource, minus the ->next.
	 */

	/* Note we know the destination handles have NULL in them
	 * so it's OK to call ggiGAAppend on them.
	 */
	rc = ggiGAAppend(motor, &reslist, 1);
	if (rc != GALLOC_OK) goto err1;
	rc = ggiGAAppend(carb, &reslist, 1);
	if (rc != GALLOC_OK) goto err2;
	rc = ggiGAAppend(tank, &reslist, 1);
	if (rc != GALLOC_OK) goto err3;

	motorp = ggiGAGetProperties(motor);

	switch ((motorp->flags & (GA_FLAG_UNIT_MASK | GA_FLAG_COORDBASE_MASK))
		>> GA_FLAGSHIFT_COORDBASE) {
	case LL_COORDBASE_PIXEL | LL_COORDBASE_UNIT:
		cb = &_ovl_defcb_pixels;
		/* TODO: other defcb's */
	default:
		cb = NULL;
	}
	GGI_LL_CB_SET(ovl) = cb;

	pos = GGI_LL_POS(ovl);
	LIB_ASSERT(pos != NULL, "no position");
	lense = GGI_LL_LENSE(ovl);
	LIB_ASSERT(lense != NULL, "no lense");
	
	pos->x = lense->x = motorp->sub.motor.grid_start.x;
	pos->y = lense->y = motorp->sub.motor.grid_start.y;

	rc = LIBGGI_OVLEXT((OVL_LL(ovl))->vis)->tie(vis, ovl);

	LIB_ASSERT(rc == GALLOC_OK, "tie() hook failed");
	if (rc != GALLOC_OK) goto err4;

	LIB_ASSERT(rc == GALLOC_OK, "we return with an error on the success path");
	return ovl;

err4:
err3:
err2:
	ggiGADestroyList(&reslist);
err1:
	free(ovl);
err0:
	return NULL;
}	/* ggiOvlTie */


int ggiOvlUntie(ggiOvl_t *ovl)
{
	int rc = GALLOC_OK;

	if (ovl == NULL) return GGI_EARGINVAL;
	if (*ovl == NULL) return GGI_EARGINVAL;

	while (!ggiOvlIsHidden(*ovl)) {
		rc = ggiOvlHide(*ovl);
		LIB_ASSERT(rc == GGI_OK, "ggiOvlHide() failed");
		if (rc != GGI_OK) {
			/* something went wrong here */
			return rc;
		}	/* if */
	}	/* while */


#warning TODO

	ovl = NULL;

	LIB_ASSERT(rc == GALLOC_OK, "we return an error on the success path");
	return rc;
}	/* ggiOvlUntie */


/* The following is more than a stub should usually do, and may be
 * moved to helper functions with a more direct call to the target.
 * for now though this keeps target code complexity down.
 */
int ggiOvlSetPos(ggiOvl_t ovl, long x, long y)
{
	ggi_ll_cb_t cb;
	ggi_ll_pos_t pos;
	ggi_ll_lense_t lense;
	ggiOvl_llpriv_t priv;
	struct ggiGA_resource_props *mp;
	ggiGA_resource_handle m;
	APP_ASSERT(ovl != NULL, "ovl == NULL");

	cb = GGI_LL_CB(ovl);
	if (cb != NULL) _ovl_cb2xy(cb, x, y, &x, &y);

	m = ggiOvlGetMotorHandle(ovl);
	LIB_ASSERT(m, "ggiOvlGetMotorHandle() failed");

	mp = ggiGAGetProperties(m);

	pos = GGI_LL_POS(ovl);
	if (pos == NULL) return -1;

	/* Lower bounds to snap grid. */
	if (x < mp->sub.motor.grid_start.x) 
		return -1;
	if (y < mp->sub.motor.grid_start.y) 
		return -1;

	/* Fit to snap point */
	if ((x - mp->sub.motor.grid_start.x) % 
	    mp->sub.motor.pos_snap.x)
		x -= (x - mp->sub.motor.grid_start.x) % 
			mp->sub.motor.pos_snap.x;
	if ((y - mp->sub.motor.grid_start.y) % 
	    mp->sub.motor.pos_snap.y)
		y -= (y - mp->sub.motor.grid_start.y) % 
			mp->sub.motor.pos_snap.y;

	/* Upper bounds check to snap grid */
	if (mp->flags & GA_FLAG_STAY_IN_GRID) {
		if (x + (signed)pos->w > mp->sub.motor.grid_size.x)
			return -1;
		if (y + (signed)pos->h > mp->sub.motor.grid_size.y)
			return -1;
	} else {
		if (x > mp->sub.motor.grid_size.x)
			return -1;
		if (y > mp->sub.motor.grid_size.y)
			return -1;
	}

	/* Look these up, since hook will need them (must be updated). */
	lense = GGI_LL_LENSE(ovl);
	LIB_ASSERT(lense != NULL, "no lense found");
	priv = OVL_LL(ovl);
	LIB_ASSERT(priv != NULL, "no priv object found");

	return LIBGGI_OVLEXT(priv->vis)->setpos(ovl, x, y, 
						cb, pos, lense, priv, m, mp);
}	/* ggiOvlSetPos */


int ggiOvlMove(ggiOvl_t ovl, long x, long y)
{
#warning TODO

	return 0;
}	/* ggiOvlMove */


int ggiOvlSetSize(ggiOvl_t ovl, long w, long h)
{
	ggi_ll_cb_t cb;
	ggi_ll_pos_t pos;
	ggiOvl_llpriv_t priv;
	struct ggiGA_resource_props *mp;
	ggiGA_resource_handle m;
	APP_ASSERT(ovl != NULL, "ovl == NULL");

	cb = GGI_LL_CB(ovl);
	if (cb != NULL) _ovl_cb2wh(cb, w, h, &w, &h);

	m = ggiOvlGetMotorHandle(ovl);
	LIB_ASSERT(m, "ggiOvlGetMotorHandle() failed");

	mp = ggiGAGetProperties(m);

	pos = GGI_LL_POS(ovl);
	if (pos == NULL) return -1;

	/* Lower bounds check. */
	if (w < 0 || h < 0) return -1;

	/* Fit to snap point */
	if (w % mp->sub.motor.size_snap.x)
		w -= w % mp->sub.motor.size_snap.x;
	if (h % mp->sub.motor.size_snap.y)
		h -= h % mp->sub.motor.size_snap.y;

	/* Upper bounds check to snap grid */
	if (mp->flags & GA_FLAG_STAY_IN_GRID) {
		if (pos->x + w > mp->sub.motor.grid_size.x)
			return -1;
		if (pos->y + h > mp->sub.motor.grid_size.y)
			return -1;
	} 

	priv = OVL_LL(ovl);
	LIB_ASSERT(priv != NULL, "no priv object found");

	/* Hook is reponsible for updating pos->w, pos->h */
	return LIBGGI_OVLEXT(priv->vis)->setsize(ovl, w, h, 
						 cb, pos, priv, m, mp);
}	/* ggiOvlSetSize */


int ggiOvlSetPriority(ggiOvl_t ovl, uint32_t slot, int swap)
{
	ggiOvl_llpriv_t priv;

	priv = OVL_LL(ovl);
	LIB_ASSERT(priv != NULL, "no priv object");

	return LIBGGI_OVLEXT(priv->vis)->setpriority(ovl, slot, swap, priv);
}	/* ggiOvlSetPriority */


int ggiOvlShow(ggiOvl_t ovl)
{
	ggiOvl_llpriv_t priv;

	priv = OVL_LL(ovl);
	LIB_ASSERT(priv != NULL, "no priv object");

	return LIBGGI_OVLEXT(priv->vis)->show(ovl, priv);
}	/* ggiOvlShow */


int ggiOvlHide(ggiOvl_t ovl)
{
	ggiOvl_llpriv_t priv;

	priv = OVL_LL(ovl);
	LIB_ASSERT(priv != NULL, "no priv object");

	return LIBGGI_OVLEXT(priv->vis)->hide(ovl, priv);
}	/* ggiOvlHide */


int ggiOvlIsHidden(ggiOvl_t ovl)
{
  /* TODO */

  return 0;
}	/* ggiOvlIsHidden */


int ggiOvlSetLense(ggiOvl_t ovl, long x, long y, long w, long h)
{
	ggi_ll_cb_t cb;
	ggi_ll_pos_t pos;
	ggi_ll_lense_t lense;
	ggiOvl_llpriv_t priv;
	struct ggiGA_resource_props *mp;
	ggiGA_resource_handle m;
	APP_ASSERT(ovl != NULL, "ovl == NULL");

	cb = GGI_LL_CB(ovl);
	if (cb != NULL) _ovl_cb2xy(cb, x, y, &x, &y);

	pos = GGI_LL_POS(ovl);
	LIB_ASSERT(pos != NULL, "no pos found");
	lense = GGI_LL_LENSE(ovl);
	LIB_ASSERT(lense != NULL, "no lense found");
	priv = OVL_LL(ovl);
	LIB_ASSERT(priv != NULL, "no priv object found");
	m = ggiOvlGetMotorHandle(ovl);
	LIB_ASSERT(m != NULL, "ggiOvlGetMotorHandle() failed");
	if (m == NULL || pos == NULL || lense == NULL || priv == NULL) 
		return -1;

	mp = ggiGAGetProperties(m);

	/* TODO: validate to motor props (mul_min/mul_man/div_min/div_max) */

	return LIBGGI_OVLEXT(priv->vis)->setlense(ovl,x,y,w,h,
						  cb, pos, lense, priv, m, mp);
}	/* ggiOvlSetLense */


int ggiOvlSetVals(ggiOvl_t ovl, long x, long y, long w, long h,
		  long lx, long ly, long lw, long lh)
{
	ggi_ll_cb_t cb;
	ggi_ll_pos_t pos;
	ggi_ll_lense_t lense;
	ggiOvl_llpriv_t priv;
	struct ggiGA_resource_props *mp;
	ggiGA_resource_handle m;
	APP_ASSERT(ovl != NULL, "ovl == NULL");
	
	cb = GGI_LL_CB(ovl);
	if (cb != NULL) _ovl_cb2xy(cb, x, y, &x, &y);

	pos = GGI_LL_POS(ovl);
	LIB_ASSERT(pos != NULL, "no pos found");
	lense = GGI_LL_LENSE(ovl);
	LIB_ASSERT(lense != NULL, "no lense found");
	priv = OVL_LL(ovl);
	LIB_ASSERT(priv != NULL, "no priv object found");
	m = ggiOvlGetMotorHandle(ovl);
	LIB_ASSERT(m != NULL, "ggiOvlGetMotorHandle() found");
	if (m == NULL || pos == NULL || lense == NULL || priv == NULL) 
		return -1;

	mp = ggiGAGetProperties(m);

	/* TODO: all of the above, and 
	   validate to motor props (mul_min/mul_man/div_min/div_max) */

	return LIBGGI_OVLEXT(priv->vis)->setvals(ovl,x,y,w,h,lx,ly,lw,lh,
						 cb, pos, lense, priv, m, mp);

}	/* ggiOvlSetZoom */


int ggiOvlSetImage(ggiOvl_t ovl, ggi_visual_t vis,
		long x, long y, unsigned char *alpha)
{
	ggiOvl_llpriv_t priv;

	priv = OVL_LL(ovl);
	LIB_ASSERT(priv != NULL, "no priv object");

	return LIBGGI_OVLEXT(priv->vis)->setimage(ovl, vis, x,y, alpha);
}	/* ggiOvlSetImage */

