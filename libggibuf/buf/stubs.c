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

/*-* Stub function code. */
int ggiBufStrip(ggi_visual_t vis)
{       return LIBGGI_BUFEXT(vis)->strip(vis); }

int ggiBuf_untie(ggi_visual_t vis, ggiBuf_t *buf)
{       return LIBGGI_BUFEXT(vis)->_untie(vis, buf); }

int ggiBuf_clad(ggi_visual_t vis, int flags, int numbufs, ggiBuf_t *bufs, ggiBuf_t *res)
{       return LIBGGI_BUFEXT(vis)->_clad(vis, flags, numbufs, bufs, res); }

int ggiBufTie(ggi_visual_t vis, ggiGA_resource_handle handle, ggiBuf_t *res)
{       return LIBGGI_BUFEXT(vis)->tie(vis, handle, res); }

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


