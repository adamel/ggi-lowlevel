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



int ggiBufClad(ggiBuf_t buf, int numbufs, ggiBuf_t *bufs, ggiBuf_t *res)
{
	return ggiBuf_clad(buf->vis, 0, numbufs, bufs, res);
}	/* ggiBufClad */

int ggiBufCladVis(ggi_visual_t vis, int numbufs, ggiBuf_t *bufs)
{
	return ggiBuf_clad(vis, 1 /* overload the visual */,
				numbufs, bufs, NULL);
}	/* ggiBufCladVis */




int ggiBufSetGCForeground(ggiBuf_t buf, ggi_bufval val)
{
	if (buf == NULL) return GGI_EARGINVAL;

	buf->fg_val = val;
	return 0;
}	/* ggiBufSetGCForeground */


int ggiBufSetGCBackground(ggiBuf_t buf, ggi_bufval val)
{
	if (buf == NULL) return GGI_EARGINVAL;

	buf->bg_val = val;
	return 0;
}	/* ggiBufSetGCBackground */


int ggiBufGetGCForeground(ggiBuf_t buf, ggi_bufval *val)
{
	if (buf == NULL) return GGI_EARGINVAL;

	val[0] = buf->fg_val;
	return 0;
}	/* ggiBufGetGCForeground */


int ggiBufGetGCBackground(ggiBuf_t buf, ggi_bufval *val)
{
	if (buf == NULL) return GGI_EARGINVAL;

	val[0] = buf->bg_val;
	return 0;
}	/* ggiBufGetGCForeground */


int ggiBufClearBuffer(ggiBuf_t buf)
{
	if (buf == NULL) return GGI_EARGINVAL;

	return ggiBufConst2Buf(buf,	/* dest */
			0,		/* xoffset */
			0,		/* yoffset */
			0,		/* stride */
			buf->bg_val,	/* bg_val */
			buf->w, buf->h);
}	/* ggiBufClearBuffer */



/* get/put exact one value. This is needed for the
 * test-functions below.
 */
int ggiBufGetValue(ggiBuf_t buf, size_t xoffset, size_t yoffset,
		   size_t stride, ggi_bufval *val)
{
	return ggiBufBuf2Mem(buf, xoffset, yoffset, stride,
			val, sizeof(*val), sizeof(*val), 1);
}	/* ggiBufGetValue */


int ggiBufPutValue(ggiBuf_t buf, size_t xoffset, size_t yoffset,
		   size_t stride, ggi_bufval val)
{
	return ggiBufMem2Buf(buf, xoffset, yoffset, stride,
			&val, sizeof(val), sizeof(val), 1);
}	/* ggiBufPutValue */


/* Convenient functions to set/get the test rule for overloaded
 * ggi functions. This gives you more control over the behaviour
 * how values are compared internally.
 */
int ggiBufSetTestRule(ggiBuf_t buf, enum ggiBuf_test test)
{
	LIB_ASSERT(buf != NULL);

	buf->test_rule = test;

	return GALLOC_OK;
}	/* ggiBufSetTestRule */


enum ggiBuf_test ggiBufGetTestRule(ggiBuf_t buf)
{
	LIB_ASSERT(buf != NULL);

	return buf->test_rule;
}	/* ggiBufGetTestRule */


int ggiBufTest(ggiBuf_t buf, size_t xoffset, size_t yoffset,
		size_t stride, enum ggiBuf_test test, ggi_bufval val)
{
	int rc;
	ggi_bufval pix;

	rc = ggiBufGetValue(buf, xoffset, yoffset, stride, &pix);
	LIB_ASSERT(rc == GALLOC_OK);

	switch (test) {
	case BUF_EQUAL:
		if (val == pix) break;
		return 0;

	case BUF_NEQUAL:
		if (val != pix) break;
		return 0;

	case BUF_GT:
		if (val > pix) break;
		return 0;

	case BUF_GE:
		if (val >= pix) break;
		return 0;

	case BUF_LT:
		if (val < pix) break;
		return 0;

	case BUF_LE:
		if (val <= pix) break;
		return 0;

	default:
		return 0;
	}	/* switch */

	return 1;
}	/* ggiBufTest */


int ggiBufTestSet(ggiBuf_t buf, size_t xoffset, size_t yoffset,
                size_t stride, enum ggiBuf_test test, ggi_bufval val)
{
	int rc;
	ggi_bufval pix;

	rc = ggiBufGetValue(buf, xoffset, yoffset, stride, &pix);
	LIB_ASSERT(rc == GALLOC_OK);

	switch (test) {
	case BUF_EQUAL:
		if (val == pix) break;
		return 0;

	case BUF_NEQUAL:
		if (val != pix) break;
		return 0;

	case BUF_GT:
		if (val > pix) break;
		return 0;

	case BUF_GE:
		if (val >= pix) break;
		return 0;

	case BUF_LT:
		if (val < pix) break;
		return 0;

	case BUF_LE:
		if (val <= pix) break;
		return 0;

	default:
		return 0;
	}	/* switch */

	rc = ggiBufPutValue(buf, xoffset, yoffset, stride, val);
	LIB_ASSERT(rc == GALLOC_OK);

	return rc;
}	/* ggiBufTestSet */

