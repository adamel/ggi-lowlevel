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

/* Checks to see if a GA_RT_RENDERER_DRAWOPS motor is already
 * in the list, and returns it if found. 
 */
static ggiGA_resource_handle _ggiBufFindRendererMotor(ggiGA_resource_list reslist) {
	ggiGA_resource_handle res;

	res = reslist;
	while (res != NULL) {
		if (ggiGAIsMotor(res) && !ggiGAIsCap(res) &&
		    (ggiGAGetType(res) == GA_RT_RENDERER_DRAWOPS))
			break;
		res = ggiGAGetNext(res);		
	};
	return res;
}

/* Checks to see if a GA_RT_RENDERER_DRAWOPS motor is already
 * in the compound, and returns it if found. 
 */
static ggiGA_resource_handle _ggiBufFindRendererCarb(ggiGA_resource_handle head) {
	ggiGA_resource_handle res, last;

	last = ggiGAFindLastSeeabove(NULL, head);
	res = head;
	while (res != NULL) {
		if (ggiGAIsCarb(res) && !ggiGAIsCap(res) &&
		    (ggiGAGetType(res) == GA_RT_RENDERER_DRAWOPS))
			break;
		if (res == last) return NULL;
		res = ggiGAGetNext(res);		
	};
	return res;
}

int ggiBufAdd(ggi_visual_t vis, 
	      ggiGA_resource_list *reqlist,
	      enum ggiGA_resource_type fulltype,
	      struct ggiGA_resource_props *props,
	      enum ggiBuf_flags flags,
	      ggiGA_resource_handle tothis,
	      ggiGA_resource_handle *handle)

{
	int rc = GALLOC_OK;
	ggiGA_resource_handle motor_h;
	struct ggiGA_resource_props carb_p;

	BUFDPRINT_CORE("ggiBufAdd(%p,%p,%x,%p,%x,%p,%p) called\n",
		       vis, reqlist, fulltype, props, flags, tothis, handle);

	if (reqlist == NULL) return GGI_EARGINVAL;
	if (props == NULL) return GGI_EARGINVAL;
	if (handle == NULL) return GGI_EARGINVAL;

	if (tothis != NULL) {
		tothis = ggiGAFindCompoundHead(*reqlist, tothis);
		if (tothis == NULL) return GGI_EARGINVAL;
		if (ggiGAGetType(tothis) != GA_RT_FRAME) {
			if((fulltype != GA_RT_BUFFER_ZBUFFER) &&
			   (fulltype != GA_RT_BUFFER_ABUFFER)) 
				goto notvis;
			if ((ggiGAGetType(tothis) != GA_RT_BUFFER_ZBUFFER) &&
			    (ggiGAGetType(tothis) != GA_RT_BUFFER_ABUFFER))
				goto notvis;
		}	/* if */
	}	/* if */

	BUFDPRINT("Buffer resource wanted for the GA_RT_FRAME resource\n");

	motor_h = _ggiBufFindRendererMotor(*reqlist);
	if (motor_h == NULL) {
		/* The renderer motor has not been added, so we must add it. */
		struct ggiGA_resource_props renderer;

		BUFDPRINT("Adding GA_RT_RENDERER_DRAWOPS motor\n");

		ggiBufClearMotorProperties(&renderer);
		rc = ggiGAAdd(reqlist, &renderer, 
			      GA_RT_MOTOR | GA_RT_RENDERER_DRAWOPS, &motor_h);
		if (rc != GALLOC_OK) return GALLOC_EFAILED;
		BUF_ASSERT(motor_h != NULL, "Failure in basic GAlloc call");
	}	/* if */


	BUFDPRINT("Filling out a carb from the wanted buffer flags.\n");

	ggiBufClearCarbProperties(&carb_p);
	switch (fulltype) {
	case GA_RT_BUFFER_ABUFFER:
		if (flags & BUF2GA_FLAGS_INVALID4ALPHA_VIS) {
			BUFDPRINT("Bad flags (%x) for Alpha buffer\n", flags);
			return GALLOC_EFAILED;
		}	/* if */
		carb_p.sub.carb.must.rop  = ROP_ALPHA_AUX;
		carb_p.sub.carb.can.rop   = ROP_ALPHA_AUX;
		carb_p.sub.carb.must.math = flags & BUF2GA_ALPHA_BLEND_MASK;
		if (flags & BUF_BLEND_ALT) carb_p.sub.carb.must.math |= 
		    (flags & BUF2GA_ALPHA_BLEND_MASK) << BUF_ALTBLEND_SHIFT;
		carb_p.sub.carb.can.math  = 
		  (flags >> BUF_ALTBLEND_SHIFT) & BUF2GA_ALPHA_BLEND_MASK;
		if (flags & BUF_BLEND_ALT) carb_p.sub.carb.can.math |= 
		    flags & (BUF2GA_ALPHA_BLEND_MASK << BUF_ALTBLEND_SHIFT);
		carb_p.sub.carb.can.math  ^= carb_p.sub.carb.must.math;
		break;
	case GA_RT_BUFFER_ZBUFFER:
		if (flags & BUF2GA_FLAGS_INVALID4Z) {
			BUFDPRINT("Bad flags (%x) for Z buffer\n", flags);
			return GALLOC_EFAILED;
		}	/* if */
		carb_p.sub.carb.must.rop  = ROP_Z;
		carb_p.sub.carb.can.rop   = ROP_Z;
		carb_p.sub.carb.must.math = flags & BUF2GA_Z_MASK;
		if (flags & BUF_DISPOSE) 
		  carb_p.sub.carb.must.math |= GA_MATH_Z_DISPOSE;
		carb_p.sub.carb.can.math = flags & BUF2GA_Z_MASK;
		if (flags & (BUF_DISPOSE << GA_MATH_ALTSHIFT))
		  carb_p.sub.carb.can.math |= GA_MATH_Z_DISPOSE;
	  break;
	default:
		BUFDPRINT("Don't know how to handle type %x yet\n", fulltype);
		return GALLOC_ESPECIFY;
	}	/* switch */

	if (tothis != NULL) {
		ggiGA_resource_handle tmp;

		BUFDPRINT("Appending to an existing compound.\n");
		tmp = ggiGAFindLastSeeabove(*reqlist, tothis);
		if (ggiGAIsCap(ggiGAGetNext(tmp))) tmp = ggiGAGetNext(tmp);
#warning also need to AddMutual if compound is in-service
		if (ggiGAGetNext(tmp) != NULL) {
			ggiGAAddMutualCompound(*reqlist, &tothis);
		}	/* if */
		tmp = _ggiBufFindRendererCarb(tothis);
		if (tmp != NULL) {
		  /* TODO: merge our carb_p with that carb. */
		} else {
			rc = ggiGAAddSeeabove(reqlist, &carb_p, GA_RT_CARB | 
					      GA_RT_RENDERER_DRAWOPS, &tmp);
			rc = ggiGAAttach2MotorGroup(*reqlist, motor_h, tmp);
		}	/* if */
		rc = ggiGAAddSeeabove(reqlist, props, fulltype, handle);
	} else {
		BUFDPRINT("Adding as a floater.\n");
		rc = ggiGAAdd(reqlist, props, fulltype, handle);
		LIB_ASSERT(rc == GALLOC_OK);
		rc = ggiGAAddSeeabove(reqlist, &carb_p, GA_RT_CARB | 
				      GA_RT_RENDERER_DRAWOPS, NULL);
		LIB_ASSERT(rc == GALLOC_OK);
	}	/* if */
	return rc;

 notvis:
	/* TODO: non-frame resources */
	return GALLOC_ESPECIFY;

}	/* ggiBufAdd */



ggiBuf_t ggiBufCreateBuffer(ggi_visual_t vis, 
			    enum ggiGA_resource_type fulltype,
			    struct ggiGA_resource_props *props,
			    enum ggiBuf_flags flags, ggiBuf_t forthis)
{

	ggiBuf_t buf;
	ggiGA_resource_list reqlist = NULL;
	ggiGA_resource_list reslist = NULL;
	ggiGA_resource_handle req_h, res_h;
	int rc;

	BUFDPRINT_CORE("ggiBufCreateBuffer(%p,%x,%p,%x,%p) called\n",
		       vis, fulltype, props, flags, forthis);

	/* Prime the pump -- in case no mode resource in visual yet. */
	if (*(LIBGGI_BUFEXT(vis)->reqlist) == NULL) {
		BUFDPRINT_CORE("Jump starting LibGAlloc\n");
		ggiGAGet(vis, LIBGGI_BUFEXT(vis)->reqlist);
	}	/* if */

	/* Copy the current resource list into the local reqlist,
	 * and add our sprite to it, save the handle.
	 */
	rc = ggiGAGet(vis, &reqlist);
	LIB_ASSERT(rc == GALLOC_OK);
	if (rc != GALLOC_OK) return NULL;

	BUFDPRINT_CORE("Adding resource to global reqlist\n");
	if (forthis == NULL) {
		rc = ggiBufAdd(vis, &reqlist, fulltype, props, flags, 
			       NULL, &req_h);
	} else {
		if (forthis->type == 0) goto err0; /* Not a real buffer */
		rc = ggiBufAdd(vis, &reqlist, fulltype, props, flags,
			       forthis->parts.res.tank, &req_h);
	}	/* if */
	BUFDPRINT("%s:%s:%i: return code of ggiBufAdd(): %i\n", DEBUG_INFO, rc);
	LIB_ASSERT(rc == GALLOC_OK);
	if (rc != GALLOC_OK) goto err0;

	BUFDPRINT_CORE("Checking global reqlist\n");
	rc = ggiGACheck(vis, reqlist, NULL);
	BUFDPRINT("%s:%s:%i: return code of ggiGACheck(): %i\n", DEBUG_INFO, rc);
	if (rc != GALLOC_OK) goto err0;

	rc = ggiGASet(vis, reqlist, &reslist);
	BUFDPRINT("%s:%s:%i: return code of ggiGASet(): %i\n", DEBUG_INFO, rc);
	if (rc != GALLOC_OK) goto err1;

	/* Get the handle of the filled-out resource. */
        res_h = ggiGAHandle(reslist, reqlist, req_h);
        LIB_ASSERT(res_h != NULL);
        if (res_h == NULL) goto err1;
	
	LIB_ASSERT(ggiGAFindCompoundHead(reslist, res_h) != NULL);
	LIB_ASSERT(_ggiBufFindRendererCarb(ggiGAFindCompoundHead(reslist, res_h)) != NULL);
	LIB_ASSERT(_ggiBufFindRendererMotor(reslist) != NULL);

	buf = LIBGGI_BUFEXT(vis)->_tie(vis, res_h,
				       _ggiBufFindRendererCarb(ggiGAFindCompoundHead(reslist, res_h)),
				       _ggiBufFindRendererMotor(reslist),
				       0, NULL);
	if (buf == NULL) goto err2;

	rc = ggiGAEmptyList(&reqlist);
	LIB_ASSERT(rc == GALLOC_OK);

	/* perform touch-up surgery on the reqlist */
	rc = ggiGASpliceList(LIBGGI_BUFEXT(vis)->reqlist, &reslist);
	LIB_ASSERT(rc == GALLOC_OK);

	BUFDPRINT("%s:%s:%i: completed successfully\n", DEBUG_INFO);
	return buf;

 err2:
	BUFDPRINT("%s:%s:%i: err2\n", DEBUG_INFO);
	rc = ggiGARelease(vis, &reslist, &res_h);
	LIB_ASSERT(rc == GALLOC_OK);
 err1:
	BUFDPRINT("%s:%s:%i: err1\n", DEBUG_INFO);
	rc = ggiGAEmptyList(&reslist);
	LIB_ASSERT(rc == GALLOC_OK);
 err0:
	BUFDPRINT("%s:%s:%i: err0\n", DEBUG_INFO);
	rc = ggiGAEmptyList(&reqlist);
	LIB_ASSERT(rc == GALLOC_OK);

	BUFDPRINT("%s:%s:%i: returning with error %i\n", DEBUG_INFO, rc);
	return NULL;

}	/* ggiBufCreateBuffer */




ggiBuf_t ggiBufCreateZ(ggi_visual_t vis, ggiBuf_t forthis,
			enum ggiGA_storage_type stype,
			int depth, enum ggiBuf_flags flags)
{
	struct ggiGA_resource_props props;

	BUFDPRINT_CORE("ggiBufCreateZ(%p,%p,%x,%i,%x) called\n",
		       vis, forthis, stype, depth, flags);

	ggiBufClearTankProperties(&props);

	props.sub.tank.gt = GT_CONSTRUCT(depth, GT_GREYSCALE, depth);
	props.storage_need = props.storage_ok = stype;

	return ggiBufCreateBuffer(vis, GA_RT_BUFFER_ZBUFFER,
				  &props, flags, forthis);

}	/* ggiBufCreateZ */


/* Same for alpha */
ggiBuf_t ggiBufCreateAlpha(ggi_visual_t vis, ggiBuf_t forthis,
			enum ggiGA_storage_type stype,
			int depth, enum ggiBuf_flags flags)
{
	struct ggiGA_resource_props props;

	BUFDPRINT_CORE("ggiBufCreateAlpha(%p,%p,%x,%i,%x) called\n",
		       vis, forthis, stype, depth, flags);

	ggiBufClearTankProperties(&props);

	props.sub.tank.gt = GT_CONSTRUCT(depth, GT_GREYSCALE, depth);
	props.storage_need = props.storage_ok = stype;

	return ggiBufCreateBuffer(vis, GA_RT_BUFFER_ABUFFER,
				  &props, flags, forthis);

}	/* ggiBufCreateAlpha */


int ggiBufDestroyBuffer(ggiBuf_t *buf)
{
	ggiGA_resource_handle handle = NULL;
	ggi_visual_t vis;
	int rc;
#if 0
	if (buf == NULL) return GGI_EARGINVAL;
	if (buf[0] == NULL) return GGI_EARGINVAL;

	LIB_ASSERT(buf[0]->vis == ggiGAGetVisual(buf[0]->res_handle));
	vis = buf[0]->vis;

	if (buf[0]->type == 0) {
		/* TODO: Not a real buffer */
		free(buf[0]);
		buf[0] = NULL;
		return GALLOC_OK;
	}

	handle = buf[0]->req_handle;
	LIB_ASSERT(handle != NULL);

	rc = ggiBufUntie(buf);
	LIB_ASSERT(rc == GALLOC_OK);

#warning check if other ggiBuf_t are using this resource.
	rc = ggiGARelease(vis, LIBGGI_BUFEXT(vis)->reqlist, &handle);
	LIB_ASSERT(rc == GALLOC_OK);

	return rc;
#endif
	return 0;

}	/* ggiBufDestroyBuffer */


ggiGA_resource_handle ggiBufGetMotorHandle(ggiBuf_t buf)
{
	LIB_ASSERT(buf != NULL);
	if (buf == NULL) return NULL;

	if (buf->type) return NULL; /* Not a true buffer */
	return buf->parts.res.motor;
}	/* ggiBufGetMotorHandle */


ggiGA_resource_handle ggiBufGetTankHandle(ggiBuf_t buf)
{
	LIB_ASSERT(buf != NULL);
	if (buf == NULL) return NULL;

	if (buf->type) return NULL; /* Not a true buffer */
	return buf->parts.res.tank;
}	/* ggiBufGetTankHandle */


ggiGA_resource_handle ggiBufGetCarbHandle(ggiBuf_t buf)
{
	LIB_ASSERT(buf != NULL);
	if (buf == NULL) return NULL;

	if (buf->type) return NULL; /* Not a true buffer */
	return buf->parts.res.carb;
}	/* ggiBufGetCarbHandle */


/* Fills properties with useful default values */
int ggiBufClearMotorProperties(struct ggiGA_resource_props *prop)
{
	int rc = GALLOC_OK;
	LIB_ASSERT(prop != NULL);

	rc = ggiGAClearMotorProperties(prop);
	LIB_ASSERT(rc == GALLOC_OK);

	return rc;
}	/* ggiBufClearMotorProperties */


int ggiBufClearCarbProperties(struct ggiGA_resource_props *prop)
{
	int rc = GALLOC_OK;
	LIB_ASSERT(prop != NULL);

	rc = ggiGAClearCarbProperties(prop);
	LIB_ASSERT(rc == GALLOC_OK);

	return rc;
}	/* ggiBufClearCarbProperties */


int ggiBufClearTankProperties(struct ggiGA_resource_props *prop)
{
	int rc = GALLOC_OK;
	LIB_ASSERT(prop != NULL);

	rc = ggiGAClearTankProperties(prop);
	LIB_ASSERT(rc == GALLOC_OK);

	return rc;
}	/* ggiBufTankProperties */

