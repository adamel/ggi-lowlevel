/*
******************************************************************************

   LibBLT: extension stubs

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

ggiBlt_t ggiBltTie(ggiGA_resource_handle handle)
{
	int rc = GALLOC_OK;
	ggiBlt_t blt;

	if (handle == NULL) {
		printf("%s:%s:%i: error point A\n", DEBUG_INFO);

		/* invalid argument */
		goto err0;
	}	/* if */

	if (ggiGAGetState(handle) & GA_STATE_FAILED) {
		printf("%s:%s:%i: error point B\n", DEBUG_INFO);

		/* libGAlloc failed! */
		goto err0;
	}	/* if */

	blt = calloc(1, sizeof(*blt));
	if (!blt) {
		printf("%s:%s:%i: error point C\n", DEBUG_INFO);

		/* not enough memory */
		goto err0;
	}	/* if */

	/* Copy resource at handle to blt->res_handle. 
	 * Note: ggiGAAppend is black-ops.  We should perhaps 
	 * have something in grey-ops if not the external API 
	 * to copy a single resource, minus the ->next.
	 */
	blt->res_handle = NULL;
	ggiGAAppend(handle, &(blt->res_handle));
	if (blt->res_handle == NULL) goto err1;

	blt->vis = ggiGAGetVisual(blt->res_handle);
	LIB_ASSERT(blt->vis != NULL);
	blt->props = ggiGAGetProperties(blt->res_handle);

	/* These I can understand copying, like fb.h _var and _fix... */
	blt->w = blt->props->size.area.x;
	blt->h = blt->props->size.area.y;

	/* set default values */
	blt->cm = GA_COORD_BASE_PIXELS;
	blt->sync_mode = BLTFLAG_SYNC;
	blt->queue = NULL;

	rc = LIBGGI_BLTEXT(blt->vis)->tie(blt, blt->res_handle);

	LIB_ASSERT(rc == GALLOC_OK);
	if (rc != GALLOC_OK) {
		/* something went wrong */
		goto err2;
	}	/* if */

	LIB_ASSERT(rc == GALLOC_OK);
	return blt;

err2:
	ggiGAEmptyList(&(blt->res_handle));
err1:
	free(blt);
err0:
	return NULL;
}	/* ggiBltTie */


int ggiBltUntie(ggiBlt_t *blt)
{
	int rc = GALLOC_OK;

	if (blt == NULL) return GGI_EARGINVAL;
	if (blt[0] == NULL) return GGI_EARGINVAL;


	if (blt[0]->alpha != NULL) {
                free(blt[0]->alpha);
		blt[0]->alpha = NULL;
        }       /* if */

	/* release the resource */
	blt[0]->props = NULL;
	ggiGAEmptyList(&(blt[0]->res_handle));

	free(blt[0]);
	blt = NULL;

	LIB_ASSERT(rc == GALLOC_OK);
	return rc;
}	/* ggiBltUntie */


int ggiBltSetImage(ggiBlt_t blt, ggi_visual_t vis,
		   int x, int y, unsigned char *alpha)
{
	return LIBGGI_BLTEXT(blt->vis)->setimage(blt, vis, x, y, alpha);
}	/* ggiBltSetImage */






int ggiBltCrossBlit(ggiBlt_t src, ggiBlt_t dst,
		    int width, int height,
		    enum ggiGA_rop rop)
{
	int rc;

	if (src == NULL) return GGI_EARGINVAL;
	if (dst == NULL) return GGI_EARGINVAL;

	if (dst->sync_mode == BLTFLAG_SYNC) {
		rc = LIBGGI_BLTEXT(dst->vis)->crossblit(src, dst,
					width, height, rop);
	} else {
		rc = ggiBltAddQueue(dst, BLT_CROSSBLIT,
				src, dst, width, height, rop);
	}	/* if */

	return rc;
}	/* ggiBltCrossBlit */


/* Multi-Source blitting operation. Blits all bobs from
 * the source-list into blt using the given rop from the list.
 * It performs stretching, if width and height are != 0
 */
int ggiBltMultiCrossBlit(ggiBlt_source_list src, size_t nmemb,
			 ggiBlt_t blt, int width, int height)
{
	int rc;

	if (blt == NULL) return GGI_EARGINVAL;
	if (src == NULL) return GGI_EARGINVAL;

	if (blt->sync_mode == BLTFLAG_SYNC) {
		rc = LIBGGI_BLTEXT(blt->vis)->multicrossblit(src, nmemb,
						blt, width, height);
	} else {
		rc = ggiBltAddQueue(blt, BLT_MUTLICROSSBLT,
				src, nmemb, blt, width, height);
	}	/* if */


	return rc;
}	/* ggiBltMultiCrossBlit */



int ggiBltPolyCrossBlit(ggiBlt_source_list src, size_t nmemb,
			ggiBlt_t blt, int width, int height)
{
	int rc;

	if (blt == NULL) return GGI_EARGINVAL;
	if (src == NULL) return GGI_EARGINVAL;

	if (blt->sync_mode == BLTFLAG_SYNC) {
		rc = LIBGGI_BLTEXT(blt->vis)->polycrossblit(src, nmemb,
						blt, width, height);
	} else {
		rc = ggiBltAddQueue(blt, BLT_POLYCROSSBLT,
				src, nmemb, blt, width, height);
	}	/* if */

	return rc;
}	/* ggiBltPolyCrossBlit */





int ggiBltCrossVis2Vis(ggi_visual_t src, int sx, int sy, int sw, int sh,
		       ggi_visual_t dst, int dx, int dy,
		       int width, int height, enum ggiGA_rop rop,
		       enum ggiGA_coord_base cm)
{
	if (src == NULL) return GGI_EARGINVAL;
	if (dst == NULL) return GGI_EARGINVAL;

	/* visual is _always_ in sync-mode */
	return LIBGGI_BLTEXT(dst)->crossvis2vis(src, sx, sy, sw, sh, dst,
					dx, dy, width, height, rop, cm);
}	/* ggiBltCrossVis2Vis */



int ggiBltCrossBlit2Vis(ggiBlt_t blt, ggi_visual_t vis,
		   int dx, int dy, int width, int height,
		   enum ggiGA_rop rop, enum ggiGA_coord_base cm)
{
	if (blt == NULL) return GGI_EARGINVAL;
	if (vis == NULL) return GGI_EARGINVAL;

	/* visual is _always_ in sync-mode */
	return LIBGGI_BLTEXT(vis)->crossblit2vis(blt, vis,
					dx, dy, width, height, rop, cm);
}	/* ggiBltCrossBlit2Vis */


int ggiBltBlit2Vis(ggiBlt_t blt, int dx, int dy, int width, int height,
		   enum ggiGA_rop rop)
{
	if (blt == NULL) return GGI_EARGINVAL;

	/* visual is _always_ in sync-mode */
	return LIBGGI_BLTEXT(blt->vis)->blit2vis(blt, dx, dy,
					width, height, rop);
}	/* ggiBltBlit2Vis */
