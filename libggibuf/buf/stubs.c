/*
******************************************************************************

   LibBuf extension stubs.

   Copyright (c) Wed Aug 29 2001 by: 
	Brian S. Julin		bri@tull.umassp.edu

  
   
This software may be redistributed under the terms of the GNU Library
(a.k.a. "Lesser") Public License -- see the file COPYING in the parent 
directory of the source code.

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

#ifdef BUILD_WIDTH_LIBGALLOC
#include <ggi/internal/galloc_ops.h>
#endif


#ifdef BUILD_WIDTH_LIBGALLOC

ggiBuf_t ggiBufTie(ggiGA_resource_handle handle)
{
	int rc = GALLOC_OK;
	ggiBuf_t buf;

	if (handle == NULL) {
		printf("%s:%s:%i: error point A\n", DEBUG_INFO);

		/* invalid argument */
		goto err0;
	}	/* if */

	if (ggiGAIsFailed(handle)) {
		printf("%s:%s:%i: error point B\n", DEBUG_INFO);

		/* libGAlloc failed! */
		goto err0;
	}	/* if */

	buf = calloc(1, sizeof(*buf));
	if (!buf) {
		printf("%s:%s:%i: error point C\n", DEBUG_INFO);

		/* not enough memory */
		goto err0;
	}	/* if */

	/* Copy resource at handle to buf->res_handle.
	 * Note: ggiGAAppend is black-ops.  We should perhaps
	 * have something in grey-ops if not the external API
	 * to copy a single resource, minus the ->next.
	 */
	buf->res_handle = NULL;
	ggiGAAppend(handle, &(buf->res_handle));
	if (buf->res_handle == NULL) goto err1;

	buf->vis = ggiGAGetVisual(buf->res_handle);
	LIB_ASSERT(buf->vis != NULL);
	buf->props = ggiGAGetProperties(buf->res_handle);
	buf->type = ggiGAGetType(buf->res_handle);

	/* These I can understand copying, like fb.h _var and _fix... */
	buf->w = buf->props->size.area.x;
	buf->h = buf->props->size.area.y;
	buf->depth = buf->props->sub.tank.gt;

	/* set default values */
	switch (ggiGAGetType(buf->res_handle) & GA_RT_SUBTYPE_MASK) {
	case GA_RT_BUFFER_DONTCARE:

		ggiBufSetGCForeground(buf, LIBGGI_GC_FGCOLOR(buf->vis));
		ggiBufSetGCBackground(buf, 0);
		break;

	case GA_RT_BUFFER_RAW:

		ggiBufSetGCForeground(buf, LIBGGI_GC_FGCOLOR(buf->vis));
		ggiBufSetGCBackground(buf, 0);
		break;

	case GA_RT_BUFFER_ZBUFFER:

		ggiBufSetGCForeground(buf, 0);
		ggiBufSetGCBackground(buf, 0);
		break;

	case GA_RT_BUFFER_ABUFFER:

		ggiBufSetGCForeground(buf, ~0);
		ggiBufSetGCBackground(buf, 0);
		break;

	case GA_RT_BUFFER_SBUFFER:
	case GA_RT_BUFFER_TBUFFER:
	case GA_RT_BUFFER_LSTEREO:
	case GA_RT_BUFFER_RSTEREO:
	case GA_RT_BUFFER_SWATCH:

		ggiBufSetGCForeground(buf, LIBGGI_GC_FGCOLOR(buf->vis));
		ggiBufSetGCBackground(buf, 0);
		break;

	}	/* switch */

	rc = LIBGGI_BUFEXT(buf->vis)->tie(buf, buf->res_handle);

	LIB_ASSERT(rc == GALLOC_OK);
	if (rc != GALLOC_OK) {
		/* something went wrong */
		goto err2;
	}	/* if */

	LIB_ASSERT(rc == GALLOC_OK);
	return buf;

err2:
	ggiGAEmptyList(&(buf->res_handle));
err1:
	free(buf);
err0:
	return NULL;
}	/* ggiBufTie */


#else
int ggiBufTie(ggi_visual_t vis, ggiGA_resource_handle handle, ggiBuf_t *res)
{
	return LIBGGI_BUFEXT(vis)->tie(vis, handle, res);
}	/* ggiBufTie */
#endif


#ifdef BUILD_WIDTH_LIBGALLOC

int ggiBufUntie(ggiBuf_t *buf)
{
	int rc = GALLOC_OK;

	if (buf == NULL) return GGI_EARGINVAL;
	if (buf[0] == NULL) return GGI_EARGINVAL;

	/* release the resource */
	buf[0]->props = NULL;
	ggiGAEmptyList(&(buf[0]->res_handle));

	free(buf[0]);
	buf = NULL;

	LIB_ASSERT(rc == GALLOC_OK);
	return rc;
}	/* ggiBufUntie */


#else

int ggiBufUntie(ggi_visual_t vis, ggiBuf_t *buf)
{
	return LIBGGI_BUFEXT(vis)->_untie(vis, buf);
}	/* ggiBufUntie */

#endif



/*-* Stub function code. */
int ggiBufStrip(ggi_visual_t vis)
{
	return LIBGGI_BUFEXT(vis)->strip(vis);
}	/* ggiBufStrip */


int ggiBuf_clad(ggi_visual_t vis, int flags, int numbufs, ggiBuf_t *bufs, ggiBuf_t *res)
{
	return LIBGGI_BUFEXT(vis)->_clad(vis, flags, numbufs, bufs, res);
}	/* ggiBuf_clad */



/*-*/

/* per-buf overloads */

int ggiBufBuf2Mem(ggiBuf_t src, size_t xoffset,
		  size_t yoffset, size_t stride,
		  void *dest, size_t deststride,
		  size_t linewidth, size_t numlines)
{
	if (src == NULL) return GGI_EARGINVAL;
	if (src->ops == NULL) return GGI_EARGINVAL;
	if (dest == NULL) return GGI_EARGINVAL;

	return src->ops->buf2mem(src, xoffset, yoffset,
				stride, dest, deststride,
				linewidth, numlines);
}       /* ggiBufBuf2Mem */


int ggiBufMem2Buf(ggiBuf_t dest, size_t xoffset,
		  size_t yoffset, size_t stride,
		  void *membuf, size_t srcstride,
		  size_t linewidth, size_t numlines)
{
	if (dest == NULL) return GGI_EARGINVAL;
	if (dest->ops == NULL) return GGI_EARGINVAL;
	if (membuf == NULL) return GGI_EARGINVAL;

	return dest->ops->mem2buf(dest, xoffset,
			    yoffset, stride,
			    membuf, srcstride,
			    linewidth, numlines);
}       /* ggiBufMem2Buf */


int ggiBufBuf2Buf(ggiBuf_t dest, size_t xoffset,
		  size_t yoffset, size_t stride,
		  ggiBuf_t src, size_t srcxoffset,
		  size_t srcyoffset, size_t srcstride,
		  size_t linewidth, size_t numlines)
{
	if (dest == NULL) return GGI_EARGINVAL;
	if (dest->ops == NULL) return GGI_EARGINVAL;
	if (src == NULL) return GGI_EARGINVAL;

	return dest->ops->buf2buf(dest, xoffset,
			   yoffset, stride,
			   src, srcxoffset,
			   srcyoffset, srcstride,
			   linewidth, numlines);
}       /* ggiBufBuf2Buf */


int ggiBufConst2Buf(ggiBuf_t dest, size_t xoffset,
		    size_t yoffset, size_t stride,
		    ggi_bufval val, size_t linewidth, size_t numlines)
{
	if (dest == NULL) return GGI_EARGINVAL;
	if (dest->ops == NULL) return GGI_EARGINVAL;

	return dest->ops->const2buf(dest, xoffset, yoffset,
				stride, val,
				linewidth, numlines);
}       /* ggiBufConst2Buf */



/* get/put exact one value. This is needed for the
 * test-functions.
 */
int ggiBufGetValue(ggiBuf_t buf, size_t xoffset, size_t yoffset,
                   size_t stride, ggi_bufval *val)
{
        return LIBGGI_BUFEXT(buf->vis)->getpixel(buf, xoffset, yoffset,
                                                 stride, val);
}       /* ggiBufGetValue */

int ggiBufPutValue(ggiBuf_t buf, size_t xoffset, size_t yoffset,
                   size_t stride, ggi_bufval val)
{
        return LIBGGI_BUFEXT(buf->vis)->putpixel(buf, xoffset, yoffset,
                                                 stride, val);
}       /* ggiBufPutValue */

