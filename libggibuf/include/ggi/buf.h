/*
******************************************************************************

   LibBuf extension API header file.

   Copyright (c) Wed Aug 29 2001 by: 
	Brian S. Julin		bri@tull.umassp.edu
        Christoph Egger         Christoph_Egger@t-online.de
  
   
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

#ifndef _GGI_BUF_H
#define _GGI_BUF_H

#ifndef _GGI_INTERNAL_GII_H
#include <ggi/ggi.h>
#endif

__BEGIN_DECLS

/* Structure
 */

#ifdef HAVE_STRUCT_BUF
typedef struct ggiBuf *ggiBuf_t;
#else
struct ggiBuf { };

typedef struct ggiBuf *ggiBuf_t;
#endif

typedef ggi_pixel ggi_bufval;

/* Flags
 */

#define BUF_UNSIGNED    0
#define BUF_SIGNED      1


/* Extension management
 */
int ggiBufInit(void);
int ggiBufExit(void);

int ggiBufAttach(ggi_visual_t vis);
int ggiBufDetach(ggi_visual_t vis);

/*-* API functions
 */

/* LibGAlloc related, turns and approved and activated resource
   into a LibBuf object which is allocated inside the API function. */
int ggiBufTie(ggi_visual_t vis, ggiGA_resource_handle, ggiBuf_t *res);

/* Destroys the object but does not check to see if the resource 
   can be released. */
int ggiBufUnTie(ggiBuf_t *buf);

/* Destroys the object and releases the resource if it is the last one 
   holding. */
int ggiBufDestroy(ggiBuf_t *buf);

/* Group buffers together, e.g. add an alpha channel to a sprite. */
int ggiBufClad(ggiBuf_t buf, int numbufs, ggiBuf_t *bufs, ggiBuf_t *res);

/* Use given buffers to overload a visual's drawops.  Will also activate
   in-pixel alpha channel. */
int ggiBufCladVis(ggi_visual_t vis, int numbufs, ggiBuf_t *bufs);

/* Restores to simple GGI visual */
int ggiBufStrip(ggi_visual_t vis);



/* Add functions are the preferred LibGAlloc interface, see The LibGerbil
   examples in the LibGAlloc docs. */
int ggiBufAdd(ggi_visual_t vis,
              enum ggiGA_resource_type subtype,
              struct ggiGA_resource_props *props,
              ggiGA_resource_handle tothis,
              ggiGA_resource_list *reqlist,
              ggiGA_resource_handle *handle);

int ggiBufAddRaw(ggi_visual_t vis, enum ggiGA_storage_type sneed,
		 ggi_graphtype gt, int sign, size_t size,
		 ggiGA_resource_handle tothis,
		 ggiGA_resource_list *reqlist,
		 ggiGA_resource_handle *handle);

int ggiBufAddZ(ggi_visual_t vis,
               enum ggiGA_storage_type sneed,
               int depth, int sign,
               ggiGA_resource_handle tothis,
               ggiGA_resource_list *reqlist,
               ggiGA_resource_handle *handle);

int ggiBufAddAlpha(ggi_visual_t vis,
                   enum ggiGA_storage_type sneed,
                   int depth, int sign,
                   ggiGA_resource_handle tothis,
                   ggiGA_resource_list *reqlist,
                   ggiGA_resource_handle *handle);

int ggiBufAddSwatch(ggi_visual_t vis,
                    enum ggiGA_storage_type sneed,
                    size_t numpixels,
                    ggiGA_resource_handle tothis,
                    ggiGA_resource_list *reqlist,
                    ggiGA_resource_handle *handle);

ggiGA_resource_handle ggiBufGetHandle(ggiBuf_t buf);

/* Simple but deadly interface, for folks who don't like planning */

/*
 * Allocate a Z channel for a running resource.  If "forthis" is NULL, then
 * the visual is the recipient.
 */
ggiBuf_t ggiBufCreateZ(ggi_visual_t vis, ggiBuf_t forthis,
		       enum ggiGA_storage_type stype,
		       int depth, int sign);

/* Same for alpha */
ggiBuf_t ggiBufCreateAlpha(ggi_visual_t vis, ggiBuf_t forthis,
			   enum ggiGA_storage_type stype,
                           int depth, int sign);

/* Same for swatch */
ggiBuf_t ggiBufCreateSwatch(ggi_visual_t vis, ggiBuf_t forthis,
			    enum ggiGA_storage_type stype,
                            size_t numpixels);

/* Overloaded, per-buffer object */

/* background value is used by ggiBufClear and for the background
   of ggiPutc/ggiPuts character cells.

   foreground is used as a constant value for a missing channel,
   when a mundane primitive is drawing on a clad visual. */

int ggiBufSetGCForeground(ggiBuf_t buf, ggi_bufval val);
int ggiBufSetGCBackground(ggiBuf_t buf, ggi_bufval val);
int ggiBufGetGCForeground(ggiBuf_t buf, ggi_bufval *val);
int ggiBufGetGCBackground(ggiBuf_t buf, ggi_bufval *val);

/* Set whole buffer to the bg_val */
int ggiBufClear(ggiBuf_t buf);

/* These functions are called to access the buffer's raw data.  They
   are overloaded per-object.  That part isn't in this tree and is 
   related to this ggiGA_storage_type you see above, different types 
   of storage possibly having different access methods.

   If the function returns BUF_DOESNOTHING, then you have the option
   of accessing the data yourself without the function call overhead
   through normal access methods -- you just have to take care of 
   all the stride issues/etc yourself.  If it does not return 
   BUF_DOESNOTHING, then the buffer is either in a nontrivial layout, 
   or cannot be accessed save through special IO operations. (it
   is possible for const2buf to return BUF_DOESNOTHING and mem2buf not,
   if the buffer is in a weird format but can be filled trivially).

*/

int ggiBufBuf2Mem(ggiBuf_t src, size_t xoffset, size_t yoffset, size_t stride,
                  void *dest, size_t deststride,
                  size_t linewidth, size_t numlines);

int ggiBufMem2Buf(ggiBuf_t dest, size_t xoffset, size_t yoffset, size_t stride,
                  void *membuf, size_t srcstride,
                  size_t linewidth, size_t numlines);

int ggiBufBuf2Buf(ggiBuf_t dest, size_t xoffset, size_t yoffset, size_t stride,
                  ggiBuf_t src, size_t srcxoffset, size_t srcyoffset, 
		  size_t srcstride,
                  size_t linewidth, size_t numlines);

int ggiBufConst2Buf(ggiBuf_t dest, size_t xoffset, size_t yoffset, 
		    size_t stride,
                    ggi_bufval val, size_t linewidth, size_t numlines);


/* User convenience macros for 1D buffers
 */
#define ggiBufBuf2Mem1D(src, offset, dest, linewidth)           \
        ggiBufBuf2Mem(src, offset, 0, 0, dest, 0, linewidth, 0);

#define ggiBufMem2Buf1D(dest, offset, membuf, linewidth)        \
        ggiBufMem2Buf(dest, offset, 0, 0, membuf, 0, linewidth, 0);

#define ggiBufBuf2Buf1D(dest, offset, src, srcoffset, srcstride, linewidth)            ggiBufBuf2Buf(dest, offset, 0, 0, src, srcoffset, 0,    \
	      0, srcstride, linewidth, 0);

#define ggiBufConst2Buf1D(dest, offset, val, linewidth)         \
        ggiBufConst2Buf(dest, offset, 0, 0, val, linewidth, 0);


__END_DECLS

#endif /* _GGI_BUF_H */

