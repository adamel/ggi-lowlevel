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


#ifdef BUILD_WIDTH_LIBGALLOC
#include <ggi/galloc.h>
#endif


/* Extension management
 */
int ggiBufInit(void);
int ggiBufExit(void);

#ifdef BUILD_WIDTH_LIBGALLOC
int ggiBufAttach(ggi_visual_t vis, ggiGA_resource_list *reqlist);
#else
int ggiBufAttach(ggi_visual_t vis);
#endif
int ggiBufDetach(ggi_visual_t vis);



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


/* API functions
 */

#ifdef BUILD_WIDTH_LIBGALLOC

/* Hands-on raw resource version.  Of all functions in this and last section,
 * this is the only one that needs a stub/ops entry. The rest just call this.
 */
int ggiBufAdd(ggi_visual_t vis,
	      enum ggiGA_resource_type subtype,
	      struct ggiGA_ResourceProperties *props,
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

#if 0
int ggiBufAddStereo(ggi_visual_t vis,
		    enum ggiGA_storage_type sneed,
		    /* ?? what params */
		    ggiGA_resource_handle tothis,
		    ggiGA_resource_list *reqlist,
		    ggiGA_resource_handle *handle);


int ggiBufAddStencil(ggi_visual_t vis,
		     enum ggiGA_storage_type sneed,
		     /* ?? what params ?? */
		     ggiGA_resource_handle tothis,
		     ggiGA_resource_list *reqlist,
		     ggiGA_resource_handle *handle);
#endif

#endif	/* LIBGALLOC */


#ifdef BUILD_WIDTH_LIBGALLOC
ggiBuf_t ggiBufTie(ggiGA_resource_handle handle);
#else
int ggiBufTie(ggi_visual_t vis, ggiGA_resource_handle, ggiBuf_t *res);
#endif

int ggiBufUntie(ggiBuf_t *buf);

ggiGA_resource_handle ggiBufGetHandle(ggiBuf_t buf);




/* Group buffers together, e.g. add an alpha channel to a sprite. */
int ggiBufClad(ggiBuf_t buf, int numbufs, ggiBuf_t *bufs, ggiBuf_t *res);

/* Use given buffers to overload a visual's drawops.  Will also activate
   in-pixel alpha channel. */
int ggiBufCladVis(ggi_visual_t vis, int numbufs, ggiBuf_t *bufs);

/* Restores to simple GGI visual */
int ggiBufStrip(ggi_visual_t vis);




/* Allocate a Z channel for a running resource.  If "forthis" is NULL, then
 * it is treated as though "forthis" == vis. (This allows us to get rid of
 * the void * we were thinking of using.)
 */
ggiBuf_t ggiBufCreateZ(ggi_visual_t vis, enum ggiGA_storage_type stype,
			int depth, int sign);

/* Same for alpha */
ggiBuf_t ggiBufCreateAlpha(ggi_visual_t vis, enum ggiGA_storage_type stype,
			   int depth, int sign);

/* Same for swatch */
ggiBuf_t ggiBufCreateSwatch(ggi_visual_t vis, enum ggiGA_storage_type stype,
			    size_t numpixels);

#if 0
/* Same for Stereo buffers */
ggiBuf_t ggiBufCreateStereo(ggi_visual_t vis, enum ggiGA_storage_type stype,
                            /* ?? what parms ?? */);

/* Same for Stencil buffers */
ggiBuf_t ggiBufCreateStencil(ggi_visual_t vis, enum ggiGA_storage_type stype,
                             /* ?? what parms ?? */);
#endif


ggiBuf_t ggiBufCreateBufFromVis(ggi_visual_t vis, ggi_visual_t bufvis,
				int x, int y, int w, int h);




/* Destroys the object and releases the resource if it is the last one 
   holding. */
int ggiBufDestroyBuffer(ggiBuf_t *buf);




/* Buffer access functions
 */

/* background value is used by ggiBufClear and for the background
 * of ggiPutc/ggiPuts character cells.
 *
 * foreground is used as a constant value for a missing channel,
 * when a mundane primitive is drawing on a clad visual.
 *
 * These values will be automatically initialized to sensible defaults
 * when the buffer is allocated.  (BTW, for in-pixel channels, this
 * would be done by normal (now overloaded) ggiSetGCFGColor).
 */

int ggiBufSetGCForeground(ggiBuf_t buf, ggi_bufval val);
int ggiBufSetGCBackground(ggiBuf_t buf, ggi_bufval val);

int ggiBufGetGCForeground(ggiBuf_t buf, ggi_bufval *val);
int ggiBufGetGCBackground(ggiBuf_t buf, ggi_bufval *val);

/* Set whole buffer to the bg_val */
int ggiBufClearBuffer(ggiBuf_t buf);



/* These functions are called to access the buffer's raw data.  They
 * are overloaded per-object.  That part isn't in this tree and is 
 * related to this ggiGA_storage_type you see above, different types 
 * of storage possibly having different access methods.
 *
 * If the function returns BUF_DOESNOTHING, then you have the option
 * of accessing the data yourself without the function call overhead
 * through normal access methods -- you just have to take care of 
 * all the stride issues/etc yourself.  If it does not return 
 * BUF_DOESNOTHING, then the buffer is either in a nontrivial layout, 
 * or cannot be accessed save through special IO operations. (it
 * is possible for const2buf to return BUF_DOESNOTHING and mem2buf not,
 * if the buffer is in a weird format but can be filled trivially).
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

#define ggiBufBuf2Buf1D(dest, offset, src, srcoffset, srcstride, linewidth)	\
	ggiBufBuf2Buf(dest, offset, 0, 0, src, srcoffset, 0,    \
			0, srcstride, linewidth, 0);

#define ggiBufConst2Buf1D(dest, offset, val, linewidth)         \
        ggiBufConst2Buf(dest, offset, 0, 0, val, linewidth, 0);



/* User convinient helper functions */

enum ggiBuf_test {
	BUF_EQUAL,	/* equal to */
	BUF_NEQUAL,	/* not equal to */
	BUF_GT,		/* greater than */
	BUF_GE,		/* greater than or equal */
	BUF_LT,		/* less than */
	BUF_LE,		/* less than or equal */
};


/* get/put exact one value. This is needed for the
 * test-functions below.
 */

int ggiBufGetValue(ggiBuf_t buf, size_t xoffset, size_t yoffset,
                   size_t stride, ggi_bufval *val);
int ggiBufPutValue(ggiBuf_t buf, size_t xoffset, size_t yoffset,
                   size_t stride, ggi_bufval val);

#define ggiBufGetValue1D(buf, offset, val)      \
        ggiBufGetValue(buf, offset, 0, 0, val);

#define ggiBufPutValue1D(buf, offset, val)      \
        ggiBufPutValue(buf, offset, 0, 0, val);



/* Convenient functions to set/get the test rule for overloaded
 * ggi functions. This gives you more control over the behaviour
 * how values are compared internally.
 */
int ggiBufSetTestRule(ggiBuf_t buf, enum ggiBuf_test test);
enum ggiBuf_test ggiBufGetTestRule(ggiBuf_t buf);



/* returns 1, if "val <test-op> buffer-value" is true, otherwise 0
 */
int ggiBufTest(ggiBuf_t buf, size_t xoffset, size_t yoffset,
		size_t stride, enum ggiBuf_test test, ggi_bufval val);


/* same as ggiBufTest() above, but additionally it sets the new value
 * if true.
 */
int ggiBufTestSet(ggiBuf_t buf, size_t xoffset, size_t yoffset,
		size_t stride, enum ggiBuf_test test, ggi_bufval val);


#define ggiBufTest1D(buf, offset, test, val)    \
	ggiBufTest(buf, offset, 0, 0, test, val);

#define ggiBufTestSet1D(buf, offset, test, val) \
	ggiBufTestSet(buf, offset, 0, 0, test, val);


__END_DECLS

#endif /* _GGI_BUF_H */

