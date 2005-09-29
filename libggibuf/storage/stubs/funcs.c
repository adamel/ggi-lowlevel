/* $Id: funcs.c,v 1.14 2005/09/29 07:16:37 cegger Exp $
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
#include <string.h>

int storage_stubs_storage2mem(ggi_ll_ststate_t src, size_t xoffset,
			      size_t yoffset, size_t stride,
			      void *membuf, size_t memstride,
			      size_t linewidth, size_t numlines)
{
	uint8_t *membuf8 = (uint8_t *)membuf;
	if (stride == 0) stride = src->stride;

	xoffset += yoffset * stride;
	if (src->bitdepth < 8) { 
#warning TODO
		return -1;
	}	/* if */

	if ((src->bitdepth % 8) || (src->bitdepth > 32)) return -1;
	xoffset *= src->bitdepth >> 3;
	stride  *= src->bitdepth >> 3;
	linewidth  *= src->bitdepth >> 3;

	while (numlines--) {
		memcpy(membuf8, (uint8_t *)src->read.addr + xoffset, linewidth);
		xoffset += stride;
		membuf8  += memstride;
	}	/* while */

	return GGI_ACCESSFUNC_UNNEEDED | GGI_ACCESSFUNC_NOFLUSH;
}	/* storage_stubs_storage2mem */


int storage_stubs_mem2storage(ggi_ll_ststate_t dest, size_t xoffset,
			      size_t yoffset, size_t stride,
			      void *membuf, size_t memstride,
			      size_t linewidth, size_t numlines)
{
	uint8_t *membuf8 = (uint8_t *)membuf;
	if (stride == 0) stride = dest->stride;
	xoffset += yoffset * stride;
	if (dest->bitdepth < 8) { 
#warning TODO
		return -1;
	}	/* if */

	if ((dest->bitdepth % 8) || (dest->bitdepth > 32)) return -1;
	xoffset *= dest->bitdepth >> 3;
	stride  *= dest->bitdepth >> 3;
	linewidth  *= dest->bitdepth >> 3;

	while (numlines--) {
		memcpy((uint8_t *)dest->write.addr + xoffset, membuf8, linewidth);
		xoffset += stride;
		membuf8  += memstride;
	}	/* while */

	return GGI_ACCESSFUNC_UNNEEDED | GGI_ACCESSFUNC_NOFLUSH;
}	/* storage_stubs_mem2storage */


int storage_stubs_storage2storage(ggi_ll_ststate_t dest, size_t xoffset,
				  size_t yoffset, size_t stride,
				  ggi_ll_ststate_t src, 
				  ggi_ll_stops_t srcops,
				  size_t srcxoffset,
				  size_t srcyoffset, size_t srcstride,
				  size_t linewidth, size_t numlines)
{
	if (stride == 0) stride = dest->stride;
	if (srcstride == 0) srcstride = src->stride;

	xoffset += yoffset * stride;

	if (dest->bitdepth != src->bitdepth) return -1;
	if (dest->bitdepth < 8) { 
#warning TODO 
		return -1;
	}	/* if */

	if ((dest->bitdepth % 8) || (dest->bitdepth > 32)) return -1;

	if (srcops->storage2mem == storage_stubs_storage2mem) {

		/* Insider trading :-) */

		srcxoffset += srcyoffset * srcstride;
		xoffset *= dest->bitdepth >> 3;
		stride  *= dest->bitdepth >> 3;
		linewidth *= dest->bitdepth >> 3;
		srcxoffset *= src->bitdepth >> 3;
		srcstride  *= src->bitdepth >> 3;

		while (numlines--) {
			memcpy((char *)dest->write.addr + xoffset,
			       (char *)src->read.addr + srcxoffset, linewidth);
			xoffset += stride;
			srcxoffset  += srcstride;
		}	/* while */
	} else {
		int rc;
		xoffset *= dest->bitdepth >> 3;
		stride  *= dest->bitdepth >> 3;

		rc = srcops->storage2mem(src, srcxoffset, srcyoffset, stride,
					 (char *)dest->write.addr + xoffset, 
					 stride, linewidth, numlines);
		if (rc <= 0) return rc;
	}	/* if */

	return GGI_ACCESSFUNC_UNNEEDED | GGI_ACCESSFUNC_NOFLUSH;
}	/* storage_stubs_storage2storage */


int storage_stubs_const2storage(ggi_ll_ststate_t dest, size_t xoffset,
				size_t yoffset, size_t stride,
				ggi_storageval val, size_t linewidth, 
				size_t numlines)
{
	size_t offset;

	if (stride == 0) stride = dest->stride;

	offset = xoffset + (yoffset * stride);

	switch (dest->bitdepth) {
	case 1: {
		/* Implementation taken from libggi/default/linear_1/hline.c,
		 * GGI_lin1_drawhline_nc()
		 */

		uint8_t *adr;
		ssize_t i,j;
		size_t mask;

		val = (val & 1) * 0xFF;
		i = xoffset & 7;

		while (numlines--) {

			adr = (uint8_t *)(dest->write.addr) + offset;

			/* Set 'front' pixels */
			j = linewidth;
			if (i) {
				j = j + i - 8;
				if (j <= 0) {
					mask = (0xff >> i) & (0xff << -j);
					*adr = (*adr & ~mask) | (val & mask);
					continue;
				} else {
					mask = (0xff >> i);
					*adr = (*adr & ~mask) | (val & mask);
					adr++;
				}
			}

			while ( (j-=8) >= 0) {
				*adr = val;
				adr++;
			}

			/* Set 'back' pixels if necessary */
			mask = ~(0xff >> (j & 7) );
			*adr = (*adr & ~mask) | (val & mask);

			offset += stride;
		}	/* while */
		}
		break;

	case 2:
#warning TODO
		break;

	case 4: {
		/* Implementation taken from libggi/default/linear_4/hline.c,
		 * do_drawhline()
		 */

		uint8_t *adr;
		uint8_t mask, mask_r;


#warning TODO: Fill this in
#if 0
		if (highbit right) {
			mask = 0x0F;
			mask = 0xF0;
		} else {
			mask = 0xF0;
			mask = 0x0F;
		}
#else
		/* For now assume little endian
		 * till someone fixes the above if
		 */
		mask = 0xF0;
		mask_r = 0x0F;
#endif

		val |= (val << 4);

		if (xoffset & 0x01) linewidth--;

		while (numlines--) {

			adr = (uint8_t *)(dest->write.addr) + offset;


			/* x is odd. Read-modify-write left most. */
			if (xoffset & 0x01) {
				*adr = (*adr & mask) | (val & mask_r);
				adr++;
			}

			memset(adr, val, (linewidth/2));

			/* Dangling right most. */
			if (linewidth & 0x01) {
				adr += linewidth/2;
				*adr = (*adr & mask_r) | (val & mask);
			}

			offset += stride;
		}	/* while */
		}
		break;

	case 8:
		while (numlines--) {
			memset((char *)(dest->write.addr) + offset, (signed)val, linewidth);
			offset += stride;
		}	/* while */
		break;

	case 16:
		while (numlines--) {
			yoffset = linewidth;
			while (yoffset--) {
				*(((uint16_t *)dest->write.addr + 
				   (yoffset * stride)) + offset) = val;
			}	/* while */
			offset += stride;
		}	/* while */
		break;

	case 32:
		while (numlines--) {
			yoffset = linewidth;
			while (yoffset--) {
				*(((uint32_t *)dest->write.addr + 
				   (yoffset * stride)) + offset) = val;
			}	/* while */
			offset += stride;
		}	/* while */
		break;
	}	/* switch */

	return GGI_ACCESSFUNC_UNNEEDED | GGI_ACCESSFUNC_NOFLUSH;
}	/* Buf_storage_stubs_BufConst2Buf */
