/*
******************************************************************************

   LibOVL: plain functions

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

#include <ggi/internal/ovl.h>
#include <ggi/internal/ovl_debug.h>
#include <ggi/internal/galloc_ops.h>


int ggiOvlAddSprite(ggiGA_resource_list *reqlist,
                struct ggiGA_resource_props *props,
                enum ggiGA_resource_type type,
                ggiGA_resource_handle *handle)
{
	if (reqlist == NULL) return GGI_EARGINVAL;
	if (props == NULL) return GGI_EARGINVAL;
	if (handle == NULL) return GGI_EARGINVAL;


	if ((type & GA_RT_TYPE_MASK) != GA_RT_SPRITE) {
		return GALLOC_ESPECIFY;
	}	/* if */

	return ggiGAAdd(reqlist, props, type, handle);
}	/* ggiOvlAddSprite */



int ggiOvlAddVideo(ggiGA_resource_list *reqlist,
		struct ggiGA_resource_props *props,
		enum ggiGA_resource_type type,
		ggiGA_resource_handle *handle)
{
	if (reqlist == NULL) return GGI_EARGINVAL;
	if (props == NULL) return GGI_EARGINVAL;
	if (handle == NULL) return GGI_EARGINVAL;


	if ((type & GA_RT_TYPE_MASK) != GA_RT_VIDEO) {
		return GALLOC_ESPECIFY;
	}	/* if */

	return ggiGAAdd(reqlist, props, type, handle);
}	/* ggiOvlAddVideo */



int ggiOvlAddWindow(ggiGA_resource_list *reqlist,
		struct ggiGA_resource_props *props,
		enum ggiGA_resource_type type,
		ggiGA_resource_handle *handle)
{
	if (reqlist == NULL) return GGI_EARGINVAL;
	if (props == NULL) return GGI_EARGINVAL;
	if (handle == NULL) return GGI_EARGINVAL;


	if ((type & GA_RT_TYPE_MASK) != GA_RT_WINDOW) {
		return GALLOC_ESPECIFY;
	}	/* if */

	return ggiGAAdd(reqlist, props, type, handle);
}	/* ggiOvlAddWindow */







typedef int (add_resource)(ggiGA_resource_list *reqlist,
			struct ggiGA_resource_props *props,
			enum ggiGA_resource_type type,
			ggiGA_resource_handle *handle);


static __inline__ ggiOvl_t create(ggi_visual_t vis,
			struct ggiGA_resource_props *props,
			enum ggiGA_resource_type type,
			add_resource *callback)
{
	ggiGA_resource_handle reqhandle = NULL;
	ggiGA_resource_handle reshandle = NULL;
	ggiGA_resource_handle reshandle2 = NULL;
	ggiGA_resource_list reslist = NULL;
	ggiGA_resource_list reslist2 = NULL;

	ggiOvl_t ovl;
	int rc;

	/* Prime the pump -- in case no mode resource in visual yet. */
	if (*(LIBGGI_OVLEXT(vis)->reqlist) == NULL) {
		ggiGAGet(vis, LIBGGI_OVLEXT(vis)->reqlist);
	}	/* if */

	/* Copy the current resource list into the local reslist1, 
	 * and add our sprite to it, save the handle.
	 */
	rc = ggiGAGet(vis, &reslist);
	LIB_ASSERT(rc == GALLOC_OK);
	if (rc != GALLOC_OK) return NULL;

	rc = (*callback)(&reslist, props, type, &reshandle);
	LIB_ASSERT(rc == GALLOC_OK);
	if (rc != GALLOC_OK) goto err0;


	rc = ggiGACheck(vis, reslist, NULL);
	if (rc != GALLOC_OK) goto err0;


	rc = ggiGASet(vis, reslist, &reslist2);
	if (rc != GALLOC_OK) goto err1;


	/* Get the handle of the filled-out resource. */
	reshandle2 = ggiGAHandle(reslist2, reslist, reshandle);
	LIB_ASSERT(reshandle2 != NULL);
	if (reshandle2 == NULL) goto err1;


	ovl = ggiOvlTie(reshandle2);
	if (ovl == NULL) goto err2;


	rc = (*callback)(LIBGGI_OVLEXT(vis)->reqlist,
			     props, type, &reqhandle);
	LIB_ASSERT(rc == GALLOC_OK);
	if (rc != GALLOC_OK) goto err3;

	ovl->req_handle = reqhandle;
	rc = ggiGAEmptyList(&reslist2);
	LIB_ASSERT(rc == GALLOC_OK);


	return ovl;

 err3:
	rc = ggiOvlUntie(&ovl);
	LIB_ASSERT(rc == GALLOC_OK);
 err2:
	rc = ggiGARelease(vis, &reslist2, &reshandle2);
	LIB_ASSERT(rc == GALLOC_OK);
 err1:
	rc = ggiGAEmptyList(&reslist2);
	LIB_ASSERT(rc == GALLOC_OK);
 err0:
	rc = ggiGAEmptyList(&reslist);
	LIB_ASSERT(rc == GALLOC_OK);

	return NULL;
}	/* create */


static __inline__ int destroy(ggiOvl_t *ovl)
{
	ggiGA_resource_handle handle = NULL;
	ggi_visual_t vis;
	int rc;


	if (ovl == NULL) return GGI_EARGINVAL;
	if (ovl[0] == NULL) return GGI_EARGINVAL;


	LIB_ASSERT(ovl[0]->vis == ggiGAGetVisual(ovl[0]->res_handle));
	vis = ovl[0]->vis;

	handle = ovl[0]->req_handle;
	LIB_ASSERT(handle != NULL);

	rc = ggiOvlUntie(ovl);
	LIB_ASSERT(rc == GALLOC_OK);

	rc = ggiGARelease(vis, LIBGGI_OVLEXT(vis)->reqlist, &handle);
	LIB_ASSERT(rc == GALLOC_OK);

	return rc;
}	/* destroy */



ggiOvl_t ggiOvlCreateSprite(ggi_visual_t vis,
			    struct ggiGA_resource_props *props,
			    enum ggiGA_resource_type type)
{
	return create(vis, props, type, ggiOvlAddSprite);
}	/* ggiOvlCreateSprite */


int ggiOvlDestroySprite(ggiOvl_t *ovl)
{
	return destroy(ovl);
}	/* ggiOvlDestroySprite */



ggiOvl_t ggiOvlCreateVideo(ggi_visual_t vis,
			   struct ggiGA_resource_props *props,
			   enum ggiGA_resource_type type)
{
	return create(vis, props, type, ggiOvlAddVideo);
}	/* ggiOvlCreateVideo */


int ggiOvlDestroyVideo(ggiOvl_t *ovl)
{
	return destroy(ovl);
}	/* ggiOvlDestroyVideo */



ggiOvl_t ggiOvlCreateWindow(ggi_visual_t vis,
			    struct ggiGA_resource_props *props,
			    enum ggiGA_resource_type type)
{
	return create(vis, props, type, ggiOvlAddWindow);
}	/* ggiOvlCreateWindow */


int ggiOvlDestroyWindow(ggiOvl_t *ovl)
{
	return destroy(ovl);
}	/* ggiOvlDestroyWindow */


ggiGA_resource_handle ggiOvlGetHandle(ggiOvl_t ovl)
{
	if (ovl == NULL) return NULL;

	return ovl->res_handle;
}	/* ggiOvlGetHandle */


int ggiOvlSetCoordBase(ggiOvl_t ovl, unsigned int val)
{
	uint16 tmp;

	tmp = GA_FLAG_SET_COORDBASE(val);
	if (tmp == GA_COORDBASE_PIXELS || tmp == GA_COORDBASE_DOTS) {
		tmp |= GA_FLAG_SET_UNIT(val);
	}	/* if */

	if (tmp != val) return GALLOC_EFAILED;

	ovl->user_cb = tmp;

	return GALLOC_OK;
}	/* ggiOvlSetCoordBase */


int ggiOvlSetPos(ggiOvl_t ovl, long x, long y)
{
#warning manipulates motor
	/* not implemented yet */

	return GALLOC_EFAILED;
}	/* ggiOvlSetPos */  

 
int ggiOvlSetSize(ggiOvl_t ovl, long w, long h)
{
#warning manipulates motor
	/* not implemented yet */

	return GALLOC_EFAILED;
}	/* ggiOvlSetSize */


int ggiOvlScale(ggiOvl_t ovl, long x, long y)
{

#warning perform scaling here
#warning use ggiOvlSetSize() for setting the new size

	/* not implemented yet */

	return GALLOC_EFAILED;
}	/* ggiOvlScale */


int ggiOvlGetPos(ggiOvl_t ovl, long *x, long *y)
{
	*x = ovl->x;
	*y = ovl->y;

#warning convert *x and *y to the unit set in ovl->user_cb

	return GALLOC_OK;
}	/* ggiOvlGetPos */


int ggiOvlGetSize(ggiOvl_t ovl, long *w, long *h)
{
#warning get the current size out from the motor
#warning this requires to add something like ggiGAGetMotorGrid() in libgalloc

	return GALLOC_EFAILED;
}	/* ggiOvlGetSize */
