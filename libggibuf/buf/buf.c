/*
******************************************************************************

   LibBUF: plain functions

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

#include <ggi/internal/buf.h>
#include <ggi/internal/buf_debug.h>
#include <ggi/internal/galloc_ops.h>

#include <stdarg.h>


#ifdef USE_LIBGALLOC

int ggiBufAttach2Handle(ggiGA_resource_list *reqlist,
			ggiGA_resource_handle tothis,
			struct ggiGA_resource_props *props,
			enum ggiGA_resource_type subtype,
			ggiGA_resource_handle *handle)
{
	handle[0] = ggiGAWrapIntoResource(props, NULL, 0);
	if (handle[0] == NULL) return GGI_ENOMEM;

	ggiGASetType(handle[0], subtype);

	return ggiGAAttach2Handle(reqlist, handle[0], tothis);
}	/* ggiBufAttach2Handle */


int ggiBufAddBuffer(ggi_visual_t vis,
                ggiGA_resource_list *reqlist,
		ggiGA_resource_handle tothis,
                struct ggiGA_resource_props *prop_motor,
                struct ggiGA_resource_props *prop_tank,
                struct ggiGA_resource_props *prop_tank_cap,
                struct ggiGA_resource_props *prop_carb,
                enum ggiGA_resource_type type,
                ggiGA_resource_handle *handle_motor,
                ggiGA_resource_handle *handle_tank,
                ggiGA_resource_handle *handle_tank_cap,
                ggiGA_resource_handle *handle_carb)
{
	int rc = GALLOC_OK;

	if (reqlist == NULL) return GGI_EARGINVAL;
	if (prop_motor == NULL) return GGI_EARGINVAL;
	if (prop_tank == NULL) return GGI_EARGINVAL;
	if (prop_carb == NULL) return GGI_EARGINVAL;
	if (handle_motor == NULL) return GGI_EARGINVAL;
	if (handle_tank == NULL) return GGI_EARGINVAL;
	if (handle_carb == NULL) return GGI_EARGINVAL;


	if (  (!(type & GA_RT_TYPE_MASK) == GA_RT_SPRITE)
	   || (!(type & GA_RT_TYPE_MASK) == GA_RT_VIDEO)
	   || (!(type & GA_RT_TYPE_MASK) == GA_RT_WINDOW))
	{
		return GALLOC_ESPECIFY;
	}	/* if */


	if (tothis != NULL) {
#if 0
		rc = ggiBufAttach2Handle(reqlist, tothis,
					 prop_tank, prop_tank_cap,
					 type,
					 handle_tank,
					 handle_tank_cap);
		LIB_ASSERT(rc != GALLOC_OK);
#endif
		return rc;
	}	/* if */


	rc = ggiGAAdd(reqlist, prop_motor, GA_RT_MOTOR, handle_motor);
	LIB_ASSERT(rc != GALLOC_OK);

	rc = ggiGAAdd(reqlist, prop_tank, type, handle_tank);
	LIB_ASSERT(rc != GALLOC_OK);

	if (prop_tank_cap != NULL) {
		rc = ggiGAAdd(reqlist, prop_tank_cap, type,
				handle_tank_cap);
		LIB_ASSERT(rc != GALLOC_OK);

		ggiGAAddStateFlag(handle_tank_cap[0], GA_STATE_CAP);
	} else {
		if (handle_tank_cap != NULL) {
			handle_tank_cap[0] = NULL;
		}	/* if */
	}	/* if */

	rc = ggiGAAdd(reqlist, prop_tank, GA_RT_CARB, handle_carb);
	ggiGAAddStateFlag(handle_carb[0], GA_STATE_SEEABOVE);
	LIB_ASSERT(rc != GALLOC_OK);

	return rc;
}	/* ggiBufAddBuffer */


int ggiBufAddBuf2Group(ggiGA_resource_list *reqlist,
		struct ggiGA_resource_props *prop_tank,
		struct ggiGA_resource_props *prop_tank_cap,
		enum ggiGA_resource_type type,
		ggiGA_resource_handle handle_carb,
		ggiGA_resource_handle *handle_tank,
		ggiGA_resource_handle *handle_tank_cap)
{
	int rc = GALLOC_OK;

	if (reqlist == NULL) return GGI_EARGINVAL;
	if (prop_tank == NULL) return GGI_EARGINVAL;
	if (handle_tank == NULL) return GGI_EARGINVAL;
	if (handle_carb == NULL) return GGI_EARGINVAL;

	if (  (!(type & GA_RT_TYPE_MASK) == GA_RT_SPRITE)
	   || (!(type & GA_RT_TYPE_MASK) == GA_RT_VIDEO)
	   || (!(type & GA_RT_TYPE_MASK) == GA_RT_WINDOW))
	{
		return GALLOC_ESPECIFY;
	}	/* if */

	rc = ggiGAAdd(reqlist, prop_tank, type, handle_tank);
	LIB_ASSERT(rc != GALLOC_OK);

	if (prop_tank_cap != NULL) {
		rc = ggiGAAdd(reqlist, prop_tank_cap, type,
				handle_tank_cap);
		LIB_ASSERT(rc != GALLOC_OK);

		ggiGAAddStateFlag(handle_tank_cap[0], GA_STATE_CAP);
	} else {
		if (handle_tank_cap != NULL) {
			handle_tank_cap[0] = NULL;
		}	/* if */
	}	/* if */

	rc = ggiGAAppend(handle_carb, reqlist);
	LIB_ASSERT(rc != GALLOC_OK);

	return rc;
}	/* ggiBufAddBuf2Group */


#endif	/* USE_LIBGALLOC */



/* Allocate a buffer channel for a running resource.
 * If "forthis" is NULL, then it is treated as though "forthis" == vis.
 * (This allows us to get rid of the void * we were thinking of using.)
 */
ggiBuf_t ggiBufCreateBuffer(ggi_visual_t vis, ggiBuf_t *forthis,
                        struct ggiGA_resource_props *prop_motor,
                        struct ggiGA_resource_props *prop_tank,
                        struct ggiGA_resource_props *prop_carb,
                        enum ggiGA_storage_type type)
{

#ifdef USE_LIBGALLOC

	ggiGA_resource_handle reqhandle_motor = NULL;
	ggiGA_resource_handle reqhandle_tank = NULL;
	ggiGA_resource_handle reqhandle_carb = NULL;

	ggiGA_resource_handle reshandle_motor = NULL;
	ggiGA_resource_handle reshandle_tank = NULL;
	ggiGA_resource_handle reshandle_carb = NULL;

	ggiGA_resource_handle reshandle2_motor = NULL;
	ggiGA_resource_handle reshandle2_tank = NULL;
	ggiGA_resource_handle reshandle2_carb = NULL;


	ggiGA_resource_list reslist = NULL;
	ggiGA_resource_list reslist2 = NULL;

	ggiBuf_t buf;
	int rc;


	/* Prime the pump -- in case no mode resource in visual yet. */
	if (*(LIBGGI_BUFEXT(vis)->reqlist) == NULL) {
		ggiGAGet(vis, LIBGGI_BUFEXT(vis)->reqlist);
	}	/* if */

	/* Copy the current resource list into the local reslist1,
	 * and add our sprite to it, save the handle.
	 */
	rc = ggiGAGet(vis, &reslist);
	LIB_ASSERT(rc == GALLOC_OK);
	if (rc != GALLOC_OK) return NULL;


	rc = ggiBufAddBuffer(&reslist, prop_motor, prop_tank,
			NULL, prop_carb, type,
			&reshandle_motor, &reshandle_tank,
			NULL, &reshandle_carb);
	LIB_ASSERT(rc == GALLOC_OK);
	if (rc != GALLOC_OK) goto err0;


	rc = ggiGACheck(vis, reslist, NULL);
	if (rc != GALLOC_OK) goto err0;


	rc = ggiGASet(vis, reslist, &reslist2);
	if (rc != GALLOC_OK) goto err1;


	/* Get the handle of the filled-out resource. */
        reshandle2_motor = ggiGAHandle(reslist2, reslist, reshandle_motor);
        LIB_ASSERT(reshandle2_tank != NULL);
        if (reshandle2_tank == NULL) goto err1;

        reshandle2_tank = ggiGAHandle(reslist2, reslist, reshandle_tank);
        LIB_ASSERT(reshandle2_tank != NULL);
        if (reshandle2_tank == NULL) goto err2;

        reshandle2_carb = ggiGAHandle(reslist2, reslist, reshandle_carb);
        LIB_ASSERT(reshandle2_tank != NULL);
        if (reshandle2_tank == NULL) goto err3;


	buf = ggiBufTie(reslist2, reshandle2_motor,
			reshandle2_tank, reshandle2_carb);
        if (buf == NULL) goto err4;


        rc = ggiBufAddBuffer(LIBGGI_OVLEXT(vis)->reqlist,
			     prop_motor, prop_tank, NULL, prop_carb, type,
			     &reqhandle_motor, &reqhandle_tank, NULL,
			     &reqhandle_carb);
        LIB_ASSERT(rc == GALLOC_OK);
        if (rc != GALLOC_OK) goto err5;

	buf->req_handle_motor = reqhandle_motor;
	buf->req_handle_tank = reqhandle_tank;
	buf->req_handle_carb = reqhandle_carb;
	rc = ggiGAEmptyList(&reslist2);
	LIB_ASSERT(rc == GALLOC_OK);


	BUFDPRINT("%s:%s:%i: return successfully\n", DEBUG_INFO);
	return buf;


 err5:
	rc = ggiBufUntie(&buf);
	LIB_ASSERT(rc == GALLOC_OK);
 err4:
	rc = ggiGARelease(vis, &reslist2, &reshandle2_carb);
	LIB_ASSERT(rc == GALLOC_OK);
 err3:
	rc = ggiGARelease(vis, &reslist2, &reshandle2_tank);
	LIB_ASSERT(rc == GALLOC_OK);
 err2:
	rc = ggiGARelease(vis, &reslist2, &reshandle2_motor);
	LIB_ASSERT(rc == GALLOC_OK);
 err1:
	rc = ggiGAEmptyList(&reslist2);
	LIB_ASSERT(rc == GALLOC_OK);
 err0:
	rc = ggiGAEmptyList(&reslist);
	LIB_ASSERT(rc == GALLOC_OK);

	BUFDPRINT("%s:%s:%i: return with an error: %i\n", DEBUG_INFO, rc);
	return NULL;
#else
	return NULL;
#endif
}	/* ggiBufCreateBuffer */






/* Allocate a Z channel for a running resource.  If "forthis" is NULL, then
 * it is treated as though "forthis" == vis. (This allows us to get rid of
 * the void * we were thinking of using.)
 */
ggiBuf_t ggiBufCreateZ(ggi_visual_t vis, ggiBuf_t *forthis,
			enum ggiGA_storage_type stype,
			int depth, enum ggiBuf_flags flags)
{
#ifdef USE_LIBGALLOC

	struct ggiGA_resource_props *props_motor = NULL;
	struct ggiGA_resource_props *props_tank = NULL;
	struct ggiGA_resource_props *props_carb = NULL;


	ggiGAClearMotorProperties(&props_motor);
	ggiGAClearTankProperties(&props_tank);
	ggiGAClearCarbProperties(&props_carb);


	/* Finish filling out the properties correctly */
	props_tank.flags = flags;
	props_tank.gt = depth;
	props_tank.size.area.x = ;
	props_tank.size.area.y = ;

	return ggiBufCreateBuffer(vis, forthis,
				&props_motor, &props_tank,
				&props_carb, stype);

#else

	ggiBuf_t result;

	fprintf(stderr, "CreateZ called\n");

	/* LibGAlloc related code */

	/* Here we are punting to get something up and running
	 * for the stubs, instead of using LibGAlloc.  This is
	 * only implemented for the visual, not for compound
	 * ggiBuf_t's, and since we are using stubs we are
	 * emulating the Z buffer in ram
	 */

	if (forthis == NULL) {
		result = calloc(1, sizeof(struct ggiBuf));
		result->vis = vis;
		result->w = LIBGGI_VIRTX(vis);
		result->h = LIBGGI_VIRTY(vis);
		result->stride = LIBGGI_VIRTX(vis);
		result->read = calloc(LIBGGI_VIRTX(vis) * LIBGGI_VIRTY(vis),
				(depth + 7) / 8);
		result->write = result->read;
		if ( (flags & 0x0100) == BUF_FLAGS_SIGNED) {
			result->fg_val = 1 << (depth - 2);
			result->bg_val = 0;
		} else {
			result->fg_val = 0;
			result->bg_val = 0 - (1 << (depth - 2));
		}	/* if */

		result->type = GA_RT_BUFFER_ZBUFFER;
		result->depth = depth;

		return result;
	}	/* forthis */

	return NULL;
#endif
}	/* ggiBufCreateZ */



/* Same for alpha */
ggiBuf_t ggiBufCreateAlpha(ggi_visual_t vis, ggiBuf_t *forthis,
			enum ggiGA_storage_type stype,
			int depth, enum ggiBuf_flags flags)
{
#ifdef USE_LIBGALLOC

	struct ggiGA_resource_props *props_motor = NULL;
	struct ggiGA_resource_props *props_tank = NULL;
	struct ggiGA_resource_props *props_carb = NULL;


	ggiGAClearMotorProperties(&props_motor);
	ggiGAClearTankProperties(&props_tank);
	ggiGAClearCarbProperties(&props_carb);


	/* Finish filling out the properties correctly */
	props_tank.flags = flags;
	props_tank.gt = depth;
	props_tank.size.area.x = ;
	props_tank.size.area.y = ;

	return ggiBufCreateBuffer(vis, forthis,
				&props_motor, &props_tank,
				&props_carb, stype);

#else

	ggiBuf_t result;

	if (forthis == NULL) {
		result = calloc(1, sizeof(struct ggiBuf));
		result->vis = vis;
		result->w = LIBGGI_VIRTX(vis);
		result->h = LIBGGI_VIRTY(vis);
		result->stride = LIBGGI_VIRTX(vis);
		result->read = calloc(LIBGGI_VIRTX(vis) * LIBGGI_VIRTY(vis),
				(depth + 7) / 8);
		result->write = result->read;
		if ( (flags & 0x0100) == BUF_FLAGS_SIGNED) {
			result->fg_val = 1 << (depth - 2);
			result->bg_val = 0;
		} else {
			result->fg_val = 0;
			result->bg_val = 0 - (1 << (depth - 2));
		}	/* if */

		result->type = GA_RT_BUFFER_ABUFFER;
		result->depth = depth;

		fprintf(stderr, "point a depth = %d\n", depth);
		return result;
	}	/* if */

	return NULL;
#endif

}	/* ggiBufCreateAlpha */


/* Same for swatch */
ggiBuf_t ggiBufCreateSwatch(ggi_visual_t vis, ggiBuf_t *forthis,
			enum ggiGA_storage_type stype,
			size_t numpixels, enum ggiBuf_flags flags)
{
#ifdef USE_LIBGALLOC

	struct ggiGA_resource_props *props_motor = NULL;
	struct ggiGA_resource_props *props_tank = NULL;
	struct ggiGA_resource_props *props_carb = NULL;


	ggiGAClearMotorProperties(&props_motor);
	ggiGAClearTankProperties(&props_tank);
	ggiGAClearCarbProperties(&props_carb);


	/* Finish filling out the properties correctly */
	props_tank.flags = flags;
	props_tank.gt = depth;
	props_tank.size.area.x = ;
	props_tank.size.area.y = ;

	return ggiBufCreateBuffer(vis, forthis,
				&props_motor, &props_tank,
				&props_carb, stype);

#else

	return NULL;
#endif
}	/* ggiBufCreateSwatch */



/* Same for Stencil buffers */
ggiBuf_t ggiBufCreateStencil(ggi_visual_t vis, ggiBuf_t *forthis,
			enum ggiGA_storage_type stype,
			enum ggiBuf_flags flags)

{
#ifdef USE_LIBGALLOC

	struct ggiGA_resource_props *props_motor = NULL;
	struct ggiGA_resource_props *props_tank = NULL;
	struct ggiGA_resource_props *props_carb = NULL;


	ggiGAClearMotorProperties(&props_motor);
	ggiGAClearTankProperties(&props_tank);
	ggiGAClearCarbProperties(&props_carb);


	/* Finish filling out the properties correctly */
	props_tank.flags = flags;
	props_tank.gt = depth;
	props_tank.size.area.x = ;
	props_tank.size.area.y = ;

	return ggiBufCreateBuffer(vis, forthis,
				&props_motor, &props_tank,
				&props_carb, stype);

#else

	return NULL;
#endif
}	/* ggiBufCreateStencil */


/* Same for RAW buffers */
ggiBuf_t ggiBufCreateRAW(ggi_visual_t vis, ggiBuf_t *forthis,
			long width, long height,
			enum ggiGA_storage_type stype,
			enum ggiBuf_flags flags)
{
#ifdef USE_LIBGALLOC

	struct ggiGA_resource_props *props_motor = NULL;
	struct ggiGA_resource_props *props_tank = NULL;
	struct ggiGA_resource_props *props_carb = NULL;


	ggiGAClearMotorProperties(&props_motor);
	ggiGAClearTankProperties(&props_tank);
	ggiGAClearCarbProperties(&props_carb);


	/* Finish filling out the properties correctly */
	props_tank.flags = flags;
	props_tank.gt = depth;
	props_tank.size.area.x = ;
	props_tank.size.area.y = ;

	return ggiBufCreateBuffer(vis, forthis,
				&props_motor, &props_tank,
				&props_carb, stype);
#else

	return NULL;
#endif
}	/* ggiBufCreateRAW */


ggiBuf_t ggiBufCreateBufFromVis(ggi_visual_t vis, ggi_visual_t bufvis,
				int x, int y, int w, int h)
{
#ifdef USE_LIBGALLOC

	struct ggiGA_resource_props *props_motor = NULL;
	struct ggiGA_resource_props *props_tank = NULL;
	struct ggiGA_resource_props *props_carb = NULL;


	ggiGAClearMotorProperties(&props_motor);
	ggiGAClearTankProperties(&props_tank);
	ggiGAClearCarbProperties(&props_carb);


	/* Finish filling out the properties correctly */
	props_tank.flags = flags;
	props_tank.gt = depth;
	props_tank.size.area.x = ;
	props_tank.size.area.y = ;

	return ggiBufCreateBuffer(vis, forthis,
				&props_motor, &props_tank,
				&props_carb, stype);

#else

	return NULL;
#endif
}	/* ggiBufCreateBufFromVis */






int ggiBufDestroyBuffer(ggiBuf_t *buf)
{
#ifdef USE_LIBGALLOC

	ggiGA_resource_handle handle = NULL;
	ggi_visual_t vis;
	int rc;


	if (buf == NULL) return GGI_EARGINVAL;
	if (buf[0] == NULL) return GGI_EARGINVAL;


	LIB_ASSERT(buf[0]->vis == ggiGAGetVisual(buf[0]->res_handle));
	vis = buf[0]->vis;

	handle = buf[0]->req_handle;
	LIB_ASSERT(handle != NULL);

	rc = ggiBufUntie(buf);
	LIB_ASSERT(rc == GALLOC_OK);

	rc = ggiGARelease(vis, LIBGGI_BUFEXT(vis)->reqlist, &handle);
	LIB_ASSERT(rc == GALLOC_OK);

	return rc;
#else

	return ggiBufUntie(buf);
#endif

}	/* ggiBufDestroyBuffer */


#ifdef USE_LIBGALLOC

ggiGA_resource_handle ggiBufGetMotorHandle(ggiBuf_t buf)
{
	LIB_ASSERT(buf != NULL);
	if (buf == NULL) return NULL;

	retrun buf->res_handle_motor;
}	/* ggiBufGetMotorHandle */


ggiGA_resource_handle ggiBufGetTankHandle(ggiBuf_t buf)
{
	LIB_ASSERT(buf != NULL);
	if (buf == NULL) return NULL;

	retrun buf->res_handle_tank;
}	/* ggiBufGetTankHandle */


ggiGA_resource_handle ggiBufGetCarbHandle(ggiBuf_t buf)
{
	LIB_ASSERT(buf != NULL);
	if (buf == NULL) return NULL;

	retrun buf->res_handle_carb;
}	/* ggiBufGetCarbHandle */

#else


ggiGA_resource_handle ggiBufGetHandle(ggiBuf_t buf)
{
	if (buf == NULL) return NULL;

	return buf->res_handle;
}	/* ggiBufGetHandle */

#endif



#ifdef USE_LIBGALLOC

/* Fills properties with useful default values */
int ggiBufClearMotorProperties(struct ggiGA_resource_props *prop)
{
	int rc = GALLOC_OK;
	LIB_ASSERT(prop != NULL);

	rc = ggiGAClearMotorProperties(prop);
	LIB_ASSERT(rc != GALLOC_OK);

	return rc;
}	/* ggiBufClearMotorProperties */


int ggiBufClearCarbProperties(struct ggiGA_resource_props *prop)
{
	int rc = GALLOC_OK;
	LIB_ASSERT(prop != NULL);

	rc = ggiGAClearCarbProperties(prop);
	LIB_ASSERT(rc != GALLOC_OK);

	return rc;
}	/* ggiBufClearCarbProperties */


int ggiBufClearTankProperties(struct ggiGA_resource_props *prop)
{
	int rc = GALLOC_OK;
	LIB_ASSERT(prop != NULL);

	rc = ggiGAClearTankProperties(prop);
	LIB_ASSERT(rc != GALLOC_OK);

	return rc;
}	/* ggiBufTankProperties */

#endif
