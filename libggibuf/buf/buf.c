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


int ggiBufAttach2Handle(ggiGA_resource_list *reqlist,
			ggiGA_resource_handle tothis,
			struct ggiGA_ResourceProperties *props,
			enum ggiGA_resource_type subtype,
			ggiGA_resource_handle *handle)
{
#ifdef BUILD_WIDTH_LIBGALLOC
	handle[0] = ggiGAWrapIntoResource(props, NULL, 0);
	if (handle[0] == NULL) return GGI_ENOMEM;

	ggiGASetType(handle[0], subtype);

	return ggiGAAttach2Handle(reqlist, handle[0], tothis);
#else
	return 0;
#endif
}	/* ggiBufAttach2Handle */


int ggiBufAdd(ggi_visual_t vis,
	      enum ggiGA_resource_type subtype,
	      struct ggiGA_ResourceProperties *props,
	      ggiGA_resource_handle tothis,
	      ggiGA_resource_list *reqlist,
	      ggiGA_resource_handle *handle)
{
#ifdef BUILD_WIDTH_LIBGALLOC
	int rc;

	if (props == NULL) return GGI_EARGINVAL;
	if (handle == NULL) return GGI_EARGINVAL;
	if ((subtype & GA_RT_TYPE_MASK) != GA_RT_BUFFER)
		return GGI_EARGINVAL;
	if (reqlist == NULL) return GGI_EARGINVAL;


	if (tothis == NULL) {
		rc = ggiGAAdd(reqlist, props, subtype, handle);
	} else {
		rc = ggiBufAttach2Handle(reqlist, tothis,
					 props, subtype, handle);
	}	/* if */

	return rc;
#else
	return 0;
#endif
}	/* ggiBufAdd */


int ggiBufAddRaw(ggi_visual_t vis, enum ggiGA_storage_type sneed,
		ggi_graphtype gt, int sign, size_t size,
		ggiGA_resource_handle tothis,
		ggiGA_resource_list *reqlist,
		ggiGA_resource_handle *handle)
{
#ifdef BUILD_WIDTH_LIBGALLOC
	struct ggiGA_ResourceProperties props;

	ggiGAClearProperties(&props);
	props.storage_need = sneed;
	props.sub.tank.gt = gt;
	props.size.linear = size;

#warning sign?

	return ggiBufAdd(vis, GA_RT_BUFFER_RAW,
			&props, tothis, reqlist, handle);
#else
	return 0;
#endif
}	/* ggiBufAddRaw */


int ggiBufAddZ(ggi_visual_t vis,
	       enum ggiGA_storage_type sneed,
	       int depth, int sign,
	       ggiGA_resource_handle tothis,
	       ggiGA_resource_list *reqlist,
	       ggiGA_resource_handle *handle)
{
#ifdef BUILD_WIDTH_LIBGALLOC
	struct ggiGA_ResourceProperties props;

	ggiGAClearProperties(&props);
	props.storage_need = sneed;
	props.sub.tank.gt = depth;
	props.size.area.x = GGI_AUTO;
	props.size.area.y = GGI_AUTO;

#warning Sign?

	return ggiBufAdd(vis, GA_RT_BUFFER_ZBUFFER,
			&props, tothis, reqlist, handle);
#else
	return 0;
#endif
}	/* ggiBufAddZ */


int ggiBufAddAlpha(ggi_visual_t vis,
		   enum ggiGA_storage_type sneed,
		   int depth, int sign,
		   ggiGA_resource_handle tothis,
		   ggiGA_resource_list *reqlist,
		   ggiGA_resource_handle *handle)
{
#ifdef BUILD_WIDTH_LIBGALLOC
	struct ggiGA_ResourceProperties props;

	ggiGAClearProperties(&props);
	props.storage_need = sneed;
	props.sub.tank.gt = depth;
	props.size.area.x = GGI_AUTO;
	props.size.area.y = GGI_AUTO;

#warning Sign?

	return ggiBufAdd(vis, GA_RT_BUFFER_ABUFFER,
			   &props, tothis, reqlist, handle);
#else
	return 0;
#endif
}	/* ggiBufAddAlpha */



int ggiBufAddSwatch(ggi_visual_t vis,
		    enum ggiGA_storage_type sneed,
		    size_t numpixels,
		    ggiGA_resource_handle tothis,
		    ggiGA_resource_list *reqlist,
		    ggiGA_resource_handle *handle)
{
#ifdef BUILD_WIDTH_LIBGALLOC
	struct ggiGA_ResourceProperties props;

	ggiGAClearProperties(&props);
	props.storage_need = sneed;
	props.size.linear = numpixels;
	props.sub.tank.gt = GT_AUTO;

	return ggiBufAdd(vis, GA_RT_BUFFER_SWATCH,
			   &props, tothis, reqlist, handle);
#else
	return 0;
#endif
}	/* ggiBufAddSwatch */


#if 0
int ggiBufAddStereo(ggi_visual_t vis,
		    enum ggiGA_storage_type sneed,
		    /* ?? what params */
		    ggiGA_resource_handle tothis,
		    ggiGA_resource_list *reqlist,
		    ggiGA_resource_handle *handle)
{
	struct ggiGA_ResourceProperties props;

	ggiGAClearProperties(&props);
	props.storage_need = sneed;


	return ggiBufAdd(vis, GA_RT_BUFFER_STEREO,
			   &props, tothis, reqlist, handle);
}	/* ggiBufAddStereo */


int ggiBufAddStencil(ggi_visual_t vis,
		     enum ggiGA_storage_type sneed,
		     /* ?? what params ?? */
		     ggiGA_resource_handle tothis,
		     ggiGA_resource_list *reqlist,
		     ggiGA_resource_handle *handle)
{
	struct ggiGA_ResourceProperties props;

	ggiGAClearProperties(&props);
	props.storage_need = sneed;

	return ggiBufAdd(vis, GA_RT_BUFFER_SBUFFER,
			   &props, tothis, reqlist, handle);
}	/* ggiBufAddStencil */
#endif






/* Allocate a Z channel for a running resource.  If "forthis" is NULL, then
 * it is treated as though "forthis" == vis. (This allows us to get rid of
 * the void * we were thinking of using.)
 */
ggiBuf_t ggiBufCreateZ(ggi_visual_t vis, enum ggiGA_storage_type stype,
			int depth, int sign)
{
#ifdef BUILD_WIDTH_LIBGALLOC

	ggiGA_resource_handle reqhandle = NULL;
	ggiGA_resource_handle reshandle = NULL;
	ggiGA_resource_handle reshandle2 = NULL;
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

	rc = ggiBufAddZ(vis, stype, depth, sign, NULL, &reslist, &reshandle);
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


	buf = ggiBufTie(reshandle2);
	if (buf == NULL) goto err2;
	rc = ggiBufAddZ(vis, stype, depth, sign, NULL,
			LIBGGI_BUFEXT(vis)->reqlist, &reqhandle);
	LIB_ASSERT(rc == GALLOC_OK);
	if (rc != GALLOC_OK) goto err3;

	buf->req_handle = reqhandle;
	rc = ggiGAEmptyList(&reslist2);
	LIB_ASSERT(rc == GALLOC_OK);

	BUFDPRINT("%s:%s:%i: return successfully\n", DEBUG_INFO);
	return buf;

 err3:
	rc = ggiBufUntie(&buf);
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

	BUFDPRINT("%s:%s:%i: return with an error: %i\n", DEBUG_INFO, rc);
	return NULL;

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

	fprintf(stderr, "Creating Z\n");

	result = calloc(1, sizeof(struct ggiBuf));
	result->vis = vis;
	result->w = LIBGGI_VIRTX(vis);
	result->h = LIBGGI_VIRTY(vis);
	result->stride = LIBGGI_VIRTX(vis);
	result->read = calloc(LIBGGI_VIRTX(vis) * LIBGGI_VIRTY(vis),
				(depth + 7) / 8);
	result->write = result->read;
	if (sign > 0) {
		result->fg_val = 1 << (depth - 2);
		result->bg_val = 0;
	} else {
		result->fg_val = 0;
		result->bg_val = 0 - (1 << (depth - 2));
	}	/* if */

	result->type = GA_RT_BUFFER_ZBUFFER;
	result->depth = depth;

	fprintf(stderr, "point a depth = %d\n", depth);
	return result;

#endif
}	/* ggiBufCreateZ */


/* Same for alpha */
ggiBuf_t ggiBufCreateAlpha(ggi_visual_t vis, enum ggiGA_storage_type stype,
			int depth, int sign)
{
#ifdef BUILD_WIDTH_LIBGALLOC

	ggiGA_resource_handle reqhandle = NULL;
	ggiGA_resource_handle reshandle = NULL;
	ggiGA_resource_handle reshandle2 = NULL;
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

	rc = ggiBufAddAlpha(vis, stype, depth, sign,
				NULL, &reslist, &reshandle);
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


	buf = ggiBufTie(reshandle2);
	if (buf == NULL) goto err2;
	rc = ggiBufAddAlpha(vis, stype, depth, sign, NULL,
			LIBGGI_BUFEXT(vis)->reqlist, &reqhandle);
	LIB_ASSERT(rc == GALLOC_OK);
	if (rc != GALLOC_OK) goto err3;

	buf->req_handle = reqhandle;
	rc = ggiGAEmptyList(&reslist2);
	LIB_ASSERT(rc == GALLOC_OK);

	BUFDPRINT("%s:%s:%i: return successfully\n", DEBUG_INFO);
	return buf;

 err3:
	rc = ggiBufUntie(&buf);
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

	BUFDPRINT("%s:%s:%i: return with an error: %i\n", DEBUG_INFO, rc);
	return NULL;

#else

	ggiBuf_t result;


	/* LibGAlloc related code */

	/* Here we are punting to get something up and running
	 * for the stubs, instead of using LibGAlloc.  This is
	 * only implemented for the visual, not for compound
	 * ggiBuf_t's, and since we are using stubs we are
	 * emulating the A buffer in ram
	 */

	result = calloc(1, sizeof(struct ggiBuf));
	result->vis = vis;
	result->read = calloc(LIBGGI_VIRTX(vis) * LIBGGI_VIRTY(vis),
				(depth + 7) / 8);
	result->write = result->read;
	result->type = GA_RT_BUFFER_ABUFFER;
	return result;

#endif

}	/* ggiBufCreateAlpha */


/* Same for swatch */
ggiBuf_t ggiBufCreateSwatch(ggi_visual_t vis, enum ggiGA_storage_type stype,
			size_t numpixels)
{
#ifdef BUILD_WIDTH_LIBGALLOC

	ggiGA_resource_handle reqhandle = NULL;
	ggiGA_resource_handle reshandle = NULL;
	ggiGA_resource_handle reshandle2 = NULL;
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

	rc = ggiBufAddSwatch(vis, stype, numpixels,
			NULL, &reslist, &reshandle);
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


	buf = ggiBufTie(reshandle2);
	if (buf == NULL) goto err2;
	rc = ggiBufAddSwatch(vis, stype, numpixels, NULL,
			LIBGGI_BUFEXT(vis)->reqlist, &reqhandle);
	LIB_ASSERT(rc == GALLOC_OK);
	if (rc != GALLOC_OK) goto err3;

	buf->req_handle = reqhandle;
	rc = ggiGAEmptyList(&reslist2);
	LIB_ASSERT(rc == GALLOC_OK);

	BUFDPRINT("%s:%s:%i: return successfully\n", DEBUG_INFO);
	return buf;

 err3:
	rc = ggiBufUntie(&buf);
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

	BUFDPRINT("%s:%s:%i: return with an error: %i\n", DEBUG_INFO, rc);
	return NULL;

#else

	return NULL;
#endif
}	/* ggiBufCreateSwatch */


#if 0
/* Same for Stereo buffers */
ggiBuf_t ggiBufCreateStereo(ggi_visual_t vis, enum ggiGA_storage_type stype,
			/* ?? what parms ?? */)
{

}	/* ggiBufCreateStereo */

/* Same for Stencil buffers */
ggiBuf_t ggiBufCreateStencil(ggi_visual_t vis, enum ggiGA_storage_type stype,
			/* ?? what parms ?? */)
{

}	/* ggiBufCreateStencil */

#endif


ggiBuf_t ggiBufCreateBufFromVis(ggi_visual_t vis, ggi_visual_t bufvis,
				int x, int y, int w, int h)
{

#ifdef BUILD_WIDTH_LIBGALLOC

	ggiGA_resource_handle reqhandle = NULL;
	ggiGA_resource_handle reshandle = NULL;
	ggiGA_resource_handle reshandle2 = NULL;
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

	rc = ggiBufAddRaw(vis, GA_STORAGE_DONTCARE,
			LIBGGI_GT(vis), BUF_UNSIGNED, w * h,
			NULL, &reslist, &reshandle);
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


	buf = ggiBufTie(reshandle2);
	if (buf == NULL) goto err2;
	rc = ggiBufAddRaw(vis, GA_STORAGE_DONTCARE,
			LIBGGI_GT(vis), BUF_UNSIGNED, w * h,
			NULL, LIBGGI_BUFEXT(vis)->reqlist, &reshandle);
	LIB_ASSERT(rc == GALLOC_OK);
	if (rc != GALLOC_OK) goto err3;

	buf->req_handle = reqhandle;
	rc = ggiGAEmptyList(&reslist2);
	LIB_ASSERT(rc == GALLOC_OK);

	BUFDPRINT("%s:%s:%i: return successfully\n", DEBUG_INFO);
	return buf;

 err3:
	rc = ggiBufUntie(&buf);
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

	BUFDPRINT("%s:%s:%i: return with an error: %i\n", DEBUG_INFO, rc);
	return NULL;

#else
	return NULL;
#endif

}	/* ggiBufCreateBufFromVis */






int ggiBufDestroyBuffer(ggiBuf_t *buf)
{
#ifdef BUILD_WIDTH_LIBGALLOC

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



ggiGA_resource_handle ggiBufGetHandle(ggiBuf_t buf)
{
	if (buf == NULL) return NULL;

	return buf->res_handle;
}	/* ggiBufGetHandle */


int ggiBufSetGCForeground(ggiBuf_t buf, ggi_bufval val)
{
	if (buf == NULL) return GGI_EARGINVAL;

	buf->fg_val = val;
	return GALLOC_OK;
}	/* ggiBufSetGCForeground */


int ggiBufSetGCBackground(ggiBuf_t buf, ggi_bufval val)
{
	if (buf == NULL) return GGI_EARGINVAL;

	buf->bg_val = val;
	return GALLOC_OK;
}	/* ggiBufSetGCBackground */


int ggiBufGetGCForeground(ggiBuf_t buf, ggi_bufval *val)
{
	if (buf == NULL) return GGI_EARGINVAL;

	val[0] = buf->fg_val;
	return GALLOC_OK;
}	/* ggiBufGetGCForeground */


int ggiBufGetGCBackground(ggiBuf_t buf, ggi_bufval *val)
{
	if (buf == NULL) return GGI_EARGINVAL;

	val[0] = buf->bg_val;
	return GALLOC_OK;
}	/* ggiBufGetGCForeground */
