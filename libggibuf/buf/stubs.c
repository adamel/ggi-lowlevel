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

ggiBuf_t ggiBufTie(ggi_visual_t vis, ggiGA_resource_handle handle_tank,
                   int narg, void *args)
{

	/* Perform only *very basic* checks here, as we 
	 * wish to leave control of things up to the target sublib
	 * as much as possible.
	 */
	if (vis == NULL) return NULL;
	if (handle_tank == NULL) {
		printf("%s:%s:%i: Cannot tie NULL handle\n", DEBUG_INFO);
		return NULL;
	}	/* if */

	if (ggiGAIsFailed(handle_tank)) {
		printf("%s:%s:%i: Cannot tie failed handle.\n", DEBUG_INFO);
		/* libGAlloc failed! */
		return NULL;
	}	/* if */

	return LIBGGI_BUFEXT(vis)->_tie(vis, handle_tank, 
					NULL, NULL, narg, args);

}	/* ggiBufTie */



#ifdef USE_LIBGALLOC

int ggiBufUntie(ggiBuf_t *buf)
{
	int rc = GALLOC_OK;

	if (buf == NULL) return GGI_EARGINVAL;
	if (buf[0] == NULL) return GGI_EARGINVAL;

	/* release the resource */
#warn First check to see if we are the last Buf_t using this resource.
	buf[0]->props = NULL;
	ggiGAEmptyList(&(buf[0]->res_handle));

	free(buf[0]);
	buf = NULL;

	LIB_ASSERT(rc == GALLOC_OK);
	return rc;
}	/* ggiBufUntie */


#else

int ggiBufUntie(ggiBuf_t *buf)
{
	return LIBGGI_BUFEXT(buf[0]->vis)->_untie(buf[0]->vis, buf);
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
	if (src->storage_ops == NULL) return GGI_EARGINVAL;
	if (src->storage_ops->storage2mem == NULL) return GGI_EARGINVAL;
	if (dest == NULL) return GGI_EARGINVAL;

	/* Do we want bounds checking here? */
	return src->storage_ops->storage2mem(src->storage, xoffset, yoffset,
					     stride, dest, deststride,
					     linewidth, numlines);
}       /* ggiBufBuf2Mem */


int ggiBufMem2Buf(ggiBuf_t dest, size_t xoffset,
		  size_t yoffset, size_t stride,
		  void *membuf, size_t srcstride,
		  size_t linewidth, size_t numlines)
{
	if (dest == NULL) return GGI_EARGINVAL;
	if (dest->storage_ops == NULL) return GGI_EARGINVAL;
	if (dest->storage_ops->mem2storage == NULL) return GGI_EARGINVAL;
	if (dest->storage == NULL) return GGI_EARGINVAL;
	if (membuf == NULL) return GGI_EARGINVAL;

	/* Do we want bounds checking here? */
	return dest->storage_ops->mem2storage(dest->storage, xoffset,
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
	if (dest->storage_ops == NULL) return GGI_EARGINVAL;
	if (dest->storage_ops->storage2storage == NULL) return GGI_EARGINVAL;
	if (dest->storage == NULL) return GGI_EARGINVAL;
	if (src == NULL) return GGI_EARGINVAL;

	/* Do we want bounds checking here? */
	return dest->storage_ops->storage2storage(dest->storage, xoffset,
						  yoffset, stride,
						  src->storage, 
						  src->storage_ops,
						  srcxoffset,
						  srcyoffset, srcstride,
						  linewidth, numlines);
}       /* ggiBufBuf2Buf */


int ggiBufConst2Buf(ggiBuf_t dest, size_t xoffset,
		    size_t yoffset, size_t stride,
		    ggi_bufval val, size_t linewidth, size_t numlines)
{
	if (dest == NULL) return GGI_EARGINVAL;
	if (dest->storage_ops == NULL) return GGI_EARGINVAL;
	if (dest->storage_ops->const2storage == NULL) return GGI_EARGINVAL;
	if (dest->storage == NULL) return GGI_EARGINVAL;

	/* Do we want bounds checking here? */
	return dest->storage_ops->const2storage(dest->storage, xoffset, 
						yoffset, stride, val,
						linewidth, numlines);
}       /* ggiBufConst2Buf */

