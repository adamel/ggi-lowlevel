/* $Id: funcs.c,v 1.2 2001/09/20 12:37:16 cegger Exp $
******************************************************************************

   Raw buffer storage access default implementation.

   Copyright (C) 1997 Jason McMullan [jmcc@ggi-project.org]
   Copyright (C) 1995 Andreas Beck [becka@ggi-project.org]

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

int Buf_storage_stubs_BufBuf2Mem(ggiBuf_t src, size_t xoffset,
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
	if (src->vis != NULL) ggiFlush(src->vis);

	while (numlines--) {
		memcpy(membuf, (char *)src->read + xoffset, linewidth);
		xoffset += stride;
		membuf  += memstride;
	}	/* while */

	return BUF_ACCESSFUNC_UNNEEDED;
}	/* Buf_storage_stubs_BufBuf2Mem */


int Buf_storage_stubs_BufMem2Buf(ggiBuf_t dest, size_t xoffset,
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
	if (dest->vis != NULL) ggiFlush(dest->vis);

	while (numlines--) {
		memcpy((char *)dest->write + xoffset, membuf, linewidth);
		xoffset += stride;
		membuf  += memstride;
	}	/* while */

	return BUF_ACCESSFUNC_UNNEEDED;
}	/* Buf_storage_stubs_BufMem2Buf */


int Buf_storage_stubs_BufBuf2Buf(ggiBuf_t dest, size_t xoffset,
				 size_t yoffset, size_t stride,
				 ggiBuf_t src, size_t srcxoffset,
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

	if (src->ops->buf2mem == Buf_storage_stubs_BufBuf2Mem) {

		/* Insider trading :-) */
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
		xoffset *= dest->depth >> 3;
		stride  *= dest->depth >> 3;

		if (dest->vis != NULL) ggiFlush(dest->vis);
		src->ops->buf2mem(src, srcxoffset, srcyoffset, stride,
				(char *)dest->write + xoffset, 
				stride, linewidth, numlines);
	}	/* if */

	return BUF_ACCESSFUNC_UNNEEDED;
}	/* Buf_storage_stubs_BufBuf2Buf */


int Buf_storage_stubs_BufConst2Buf(ggiBuf_t dest, size_t xoffset,
				size_t yoffset, size_t stride,
				ggi_bufval val, size_t linewidth, 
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
				*(((u_int16_t *)dest->write + (yoffset * stride)) + xoffset) = val;
			}	/* while */
			xoffset += stride;
		}	/* while */
		break;

	case 32:
		while (numlines--) {
			yoffset = linewidth;
			while (yoffset--) {
				*(((u_int32_t *)dest->write + (yoffset * stride)) + xoffset) = val;
			}	/* while */
			xoffset += stride;
		}	/* while */
		break;
	}	/* switch */

	return BUF_ACCESSFUNC_UNNEEDED;
}	/* Buf_storage_stubs_BufConst2Buf */
