/*
******************************************************************************

   LibBLT: plain functions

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

#include <ggi/internal/blt.h>
#include <ggi/internal/blt_debug.h>
#include <ggi/internal/galloc_ops.h>

#include <stdarg.h>


int ggiBltAddBob(ggiGA_resource_list *reqlist,
		 struct ggiGA_ResourceProperties *props,
		 ggiGA_resource_handle *handle)
{
	if (reqlist == NULL) return GGI_EARGINVAL;
	if (props == NULL) return GGI_EARGINVAL;
	if (handle == NULL) return GGI_EARGINVAL;

	return ggiGAAdd(reqlist, props, GA_RT_BOB, handle);
}	/* ggiBltAddBob */


ggiBlt_t ggiBltCreateBob(ggi_visual_t vis,
			 struct ggiGA_ResourceProperties *props)
{
	ggiGA_resource_handle reqhandle = NULL;
	ggiGA_resource_handle reshandle = NULL;
	ggiGA_resource_handle reshandle2 = NULL;
	ggiGA_resource_list reslist = NULL;
	ggiGA_resource_list reslist2 = NULL;

	ggiBlt_t blt;
	int rc;


	/* Prime the pump -- in case no mode resource in visual yet. */
	if (*(LIBGGI_BLTEXT(vis)->reqlist) == NULL) {
		ggiGAGet(vis, LIBGGI_BLTEXT(vis)->reqlist);
	}	/* if */

	/* Copy the current resource list into the local reslist1,
	 * and add our sprite to it, save the handle.
	 */
	rc = ggiGAGet(vis, &reslist);
	LIB_ASSERT(rc == GALLOC_OK);
	if (rc != GALLOC_OK) return NULL;

	rc = ggiBltAddBob(&reslist, props, &reshandle);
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


	blt = ggiBltTie(reshandle2);
	if (blt == NULL) goto err2;
	rc = ggiBltAddBob(LIBGGI_BLTEXT(vis)->reqlist,
			  props, &reqhandle);
	LIB_ASSERT(rc == GALLOC_OK);
	printf("libBlt: rc: %i\n", rc);
	if (rc != GALLOC_OK) goto err3;

	blt->req_handle = reqhandle;
	rc = ggiGAEmptyList(&reslist2);
	LIB_ASSERT(rc == GALLOC_OK);

	printf("libBlt: ggiBltCreateBob returns successfully\n");
	return blt;

 err3:
	rc = ggiBltUntie(&blt);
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

	printf("libBlt: ggiBltCreateBob returns with an error\n");
	return NULL;
}	/* ggiBltCreateBob */



int ggiBltDestroyBob(ggiBlt_t *blt)
{
	ggiGA_resource_handle handle = NULL;
	ggi_visual_t vis;
	int rc;


	if (blt == NULL) return GGI_EARGINVAL;
	if (blt[0] == NULL) return GGI_EARGINVAL;


	LIB_ASSERT(blt[0]->vis == ggiGAGetVisual(blt[0]->res_handle));
	vis = blt[0]->vis;

	handle = blt[0]->req_handle;
	LIB_ASSERT(handle != NULL);

	rc = ggiBltUntie(blt);
	LIB_ASSERT(rc == GALLOC_OK);

	rc = ggiGARelease(vis, LIBGGI_BLTEXT(vis)->reqlist, &handle);
	LIB_ASSERT(rc == GALLOC_OK);

	return rc;
}	/* ggiBltDestroyBob */



ggiGA_resource_handle ggiBltGetHandle(ggiBlt_t blt)
{
	if (blt == NULL) return NULL;

	return blt->res_handle;
}	/* ggiBltGetHandle */


/* Set the default base for the coordinates: Either pixels or dots
 */
int ggiBltSetCoordBase(ggiBlt_t blt, enum ggiGA_coord_base cm)
{
	if (blt == NULL) return GGI_EARGINVAL;

	LIB_ASSERT(cm == GA_COORD_BASE_PIXELS || cm == GA_COORD_BASE_DOTS);
	blt->cm = cm;

	return GALLOC_OK;
}	/* ggiBltSetCoordBase */


enum ggiGA_coord_base ggiBltGetCoordBase(ggiBlt_t blt)
{
	if (blt == NULL) return GGI_EARGINVAL;

	return blt->cm;
}	/* ggiBltGetCoordBase */


int ggiBltSetSyncMode(ggiBlt_t blt, ggi_flags sync)
{
	if (blt == NULL) return GGI_EARGINVAL;

	LIB_ASSERT(sync == BLTFLAG_SYNC || sync == BLTFLAG_ASYNC);
	blt->sync_mode = sync;

	return GALLOC_OK;
}	/* ggiBltSetSyncMode */


ggi_flags ggiBltGetSyncMode(ggiBlt_t blt)
{
	if (blt == NULL) return GGI_EARGINVAL;

	return blt->sync_mode;
}	/* ggiBltGetSyncMode */



int ggiBltAddQueue(ggiBlt_t blt, enum blt_op op, ...)
{
	int rc = GALLOC_OK;
	struct queue_t *queue = NULL;
	va_list ap;

	if (blt == NULL) return GGI_EARGINVAL;

	if (blt->queue == NULL) {
		blt->queue = calloc(1, sizeof(struct queue_t));
		if (!blt->queue) return GGI_ENOMEM;

		queue = blt->queue;
	} else {
		/* go to the end */
		queue = blt->queue;
		while (queue->next != NULL) queue = queue->next;

		/* add new entry */
		queue->next = calloc(1, sizeof(struct queue_t));
		if (!queue->next) return GGI_ENOMEM;
		queue = queue->next;
	}	/* if */

	va_start(ap, op);

	queue->op = op;
	switch (op) {
	case BLT_CROSSBLIT:
		queue->queuedata.CrossBlt.src = va_arg(ap, ggiBlt_t);
		queue->queuedata.CrossBlt.dst = va_arg(ap, ggiBlt_t);
		queue->queuedata.CrossBlt.width = va_arg(ap, int);
		queue->queuedata.CrossBlt.height = va_arg(ap, int);
		queue->queuedata.CrossBlt.rop = va_arg(ap, enum ggiGA_rop);
		break;

	case BLT_MUTLICROSSBLT:
		queue->queuedata.MultiCrossBlt.src = va_arg(ap, ggiBlt_source_list);
		queue->queuedata.MultiCrossBlt.nmemb = va_arg(ap, size_t);
		queue->queuedata.MultiCrossBlt.blt = va_arg(ap, ggiBlt_t);
		queue->queuedata.MultiCrossBlt.width = va_arg(ap, int);
		queue->queuedata.MultiCrossBlt.height = va_arg(ap, int);
		break;

	case BLT_POLYCROSSBLT:
		queue->queuedata.PolyCrossBlt.src = va_arg(ap, ggiBlt_source_list);
		queue->queuedata.PolyCrossBlt.nmemb = va_arg(ap, size_t);
		queue->queuedata.PolyCrossBlt.blt = va_arg(ap, ggiBlt_t);
		queue->queuedata.PolyCrossBlt.width = va_arg(ap, int);
		queue->queuedata.PolyCrossBlt.height = va_arg(ap, int);
		break;

	default:
		rc = GALLOC_EFAILED;
		break;
	}	/* switch */

	va_end(ap);

	return rc;
}	/* ggiBltAddQueue */


/* Does all blitting operations, if it is in ASYNC -mode */
int ggiBltFlush(ggiBlt_t blt)
{
	int rc, ret;
	struct queue_t *queue = NULL;
	struct queue_t *next = NULL;

	if (blt == NULL) return GGI_EARGINVAL;

	rc = GALLOC_OK;
	ret = GALLOC_OK;

	queue = blt->queue;
	blt->queue = NULL;
	while (queue != NULL) {
		next = queue->next;

		switch (queue->op) {
		case BLT_CROSSBLIT:
			rc = LIBGGI_BLTEXT(blt->vis)->crossblit(
					queue->queuedata.CrossBlt.src,
					queue->queuedata.CrossBlt.dst,
					queue->queuedata.CrossBlt.width,
					queue->queuedata.CrossBlt.height,
					queue->queuedata.CrossBlt.rop);
			break;

		case BLT_MUTLICROSSBLT:
			rc = LIBGGI_BLTEXT(blt->vis)->multicrossblit(
					queue->queuedata.MultiCrossBlt.src,
					queue->queuedata.MultiCrossBlt.nmemb,
					queue->queuedata.MultiCrossBlt.blt,
					queue->queuedata.MultiCrossBlt.width,
					queue->queuedata.MultiCrossBlt.height);
			break;

		case BLT_POLYCROSSBLT:
			rc = LIBGGI_BLTEXT(blt->vis)->polycrossblit(
					queue->queuedata.PolyCrossBlt.src,
					queue->queuedata.PolyCrossBlt.nmemb,
					queue->queuedata.PolyCrossBlt.blt,
					queue->queuedata.PolyCrossBlt.width,
					queue->queuedata.PolyCrossBlt.height);
			break;

		default:
			rc = GALLOC_EFAILED;
			break;
		}	/* switch */

		if (rc != GALLOC_OK) ret = rc;
		free(queue);

		queue = next;
	}	/* while */

	return ret;
}	/* ggiBltFlush */
