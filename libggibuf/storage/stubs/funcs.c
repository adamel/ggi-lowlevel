/* $Id: funcs.c,v 1.3 2001/09/21 06:25:42 skids Exp $
******************************************************************************

   Raw storage area access default (direct memory access) implementation.

   Copyright(C) 2001 Brian S. Julin [bri@tull.umassp.edu]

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

#include "storage-stubs-lib.h"

int storage_stubs_storage2mem(ggi_ll_storage_t src, size_t xoffset,
			      size_t yoffset, size_t stride,
			      void *membuf, size_t memstride,
			      size_t linewidth, size_t numlines)
{
	if (stride == 0) stride = src->stride;

	xoffset += yoffset * stride;
	if (src->depth < 8) { 
#warning TODO
		return -1;
	}	/* if */

	if ((src->depth % 8) || (src->depth > 32)) return -1;
	xoffset *= src->depth >> 3;
	stride  *= src->depth >> 3;
	linewidth  *= src->depth >> 3;

	/* For now we play things safe and flush the visual. */
	if (src->vis != NULL) ggiFlush(src->vis);

	while (numlines--) {
		memcpy(membuf, (char *)src->read + xoffset, linewidth);
		xoffset += stride;
		membuf  += memstride;
	}	/* while */

	return GGI_ACCESSFUNC_UNNEEDED;
}	/* storage_stubs_storage2mem */


int storage_stubs_mem2storage(ggi_ll_storage_t dest, size_t xoffset,
			      size_t yoffset, size_t stride,
			      void *membuf, size_t memstride,
			      size_t linewidth, size_t numlines)
{
	if (stride == 0) stride = dest->stride;
	xoffset += yoffset * stride;
	if (dest->depth < 8) { 
#warning TODO
		return -1;
	}	/* if */

	if ((dest->depth % 8) || (dest->depth > 32)) return -1;
	xoffset *= dest->depth >> 3;
	stride  *= dest->depth >> 3;
	linewidth  *= dest->depth >> 3;

	/* For now we play things safe and flush the visual. */
	if (dest->vis != NULL) ggiFlush(dest->vis);

	while (numlines--) {
		memcpy((char *)dest->write + xoffset, membuf, linewidth);
		xoffset += stride;
		membuf  += memstride;
	}	/* while */

	return GGI_ACCESSFUNC_UNNEEDED;
}	/* storage_stubs_mem2storage */


int storage_stubs_storage2storage(ggi_ll_storage_t dest, size_t xoffset,
				  size_t yoffset, size_t stride,
				  ggi_ll_storage_t src, 
				  ggi_ll_storage_ops_t srcops,
				  size_t srcxoffset,
				  size_t srcyoffset, size_t srcstride,
				  size_t linewidth, size_t numlines)
{
	if (stride == 0) stride = dest->stride;
	if (srcstride == 0) srcstride = src->stride;

	xoffset += yoffset * stride;

	if (dest->depth != src->depth) return -1;
	if (dest->depth < 8) { 
#warning TODO 
		return -1;
	}	/* if */

	if ((dest->depth % 8) || (dest->depth > 32)) return -1;

	if (srcops->storage2mem == storage_stubs_storage2mem) {

		/* Insider trading :-) */

		/* For now we play things safe and flush the visual. */
		if (dest->vis != NULL) ggiFlush(dest->vis);
		if (src->vis != NULL)  ggiFlush(src->vis);
		srcxoffset += srcyoffset * srcstride;
		xoffset *= dest->depth >> 3;
		stride  *= dest->depth >> 3;
		linewidth *= dest->depth >> 3;
		srcxoffset *= src->depth >> 3;
		srcstride  *= src->depth >> 3;

		while (numlines--) {
			memcpy((char *)dest->write + xoffset,
				(char *)src->read + srcxoffset, linewidth);
			xoffset += stride;
			srcxoffset  += srcstride;
		}	/* while */
	} else {
		int rc;
		xoffset *= dest->depth >> 3;
		stride  *= dest->depth >> 3;

		/* For now we play things safe and flush the visual. */
		if (dest->vis != NULL) ggiFlush(dest->vis);
		rc = srcops->storage2mem(src, srcxoffset, srcyoffset, stride,
					 (char *)dest->write + xoffset, 
					 stride, linewidth, numlines);
		if (rc <= 0) return rc;
	}	/* if */

	return GGI_ACCESSFUNC_UNNEEDED;
}	/* storage_stubs_storage2storage */


int storage_stubs_const2storage(ggi_ll_storage_t dest, size_t xoffset,
				size_t yoffset, size_t stride,
				ggi_storageval val, size_t linewidth, 
				size_t numlines)
{
	if (stride == 0) stride = dest->stride;

	xoffset += yoffset * stride;

	switch (dest->depth) {
	case 1:
#warning TODO
		break;

	case 2:
#warning TODO
		break;

	case 4:
#warning TODO
		break;

	case 8:
		while (numlines--) {
			memset(dest->write + xoffset, val, linewidth);
			xoffset += stride;
		}	/* while */
		break;

	case 16:
		while (numlines--) {
			yoffset = linewidth;
			while (yoffset--) {
				*(((u_int16_t *)dest->write + 
				   (yoffset * stride)) + xoffset) = val;
			}	/* while */
			xoffset += stride;
		}	/* while */
		break;

	case 32:
		while (numlines--) {
			yoffset = linewidth;
			while (yoffset--) {
				*(((u_int32_t *)dest->write + 
				   (yoffset * stride)) + xoffset) = val;
			}	/* while */
			xoffset += stride;
		}	/* while */
		break;
	}	/* switch */

	return GGI_ACCESSFUNC_UNNEEDED;
}	/* Buf_storage_stubs_BufConst2Buf */
