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

#include <ggi/galloc.h>

__BEGIN_DECLS

/* Extension management
 */
int ggiBufInit(void);
int ggiBufExit(void);

int ggiBufAttach(ggi_visual_t vis, ggiGA_resource_list *reqlist);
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

   Some simple flags for people not using carbs/LibBlt directly.
   These are translated to appropriate LibGAlloc flags and/or other settings.
   They will work if put into the carb .flags as they are the same as
   the ones in LibGAlloc.
*/

enum ggiBuf_flags {

  /* We have a collision with the stereo buffer flags, we
     will solve this later when we actually want to do
     stereo buffers (worst case make flags bigger) 	*/

  BUF_FLAG_UNSIGNED             =       0x0000,
  BUF_FLAG_SIGNED               =       0x0001,
  BUF_FLAG_REVERSE_SENSE        =       0x0002, /* > vs <  */
  BUF_FLAG_DEST_WINS            =       0x0004, /* > vs >= */
  BUF_FLAG_DISPOSE              =       0x0008, /* Throw away src value */
  BUF_FLAG_TOGGLE_SIGNED        =       0x0010, /* Can toggle from default */
  BUF_FLAG_TOGGLE_REVERSE_SENSE =       0x0020,     
  BUF_FLAG_TOGGLE_DEST_WINS     =       0x0040,     
  BUF_FLAG_TOGGLE_DISPOSE       =       0x0080,

  BUF_FLAG_ALPHA_OVER           =       0x0100,
  BUF_FLAG_ALPHA_UNDER          =       0x0200,
  BUF_FLAG_ALPHA_IN             =       0x0400,
  BUF_FLAG_ALPHA_OUT            =       0x0800,
  BUF_FLAG_ALPHA_ATOP           =       0x1000,
  BUF_FLAG_ALPHA_XOR            =       0x2000,
  BUF_FLAG_ALPHA_PLUS           =       0x4000,
  BUF_FLAG_ALPHA_PRECISE        =       0x8000,
};


/* API functions
 */

int ggiBufAdd(ggi_visual_t vis, 
	      ggiGA_resource_list *reqlist,
	      enum ggiGA_resource_type subtype,
	      struct ggiGA_resource_props *props,
	      enum ggiBuf_flags flags,
	      ggiGA_resource_handle tothis,
	      ggiGA_resource_handle *handle);


int ggiBufAdd2Group(ggiGA_resource_list *reqlist,
		    struct ggiGA_resource_props *prop,
		    enum ggiGA_resource_type type,
		    ggiGA_resource_handle *handle);


ggiBuf_t ggiBufTie(ggi_visual_t vis, ggiGA_resource_handle handle_tank,
		   int narg, void *args);

int ggiBufUntie(ggiBuf_t *buf);

ggiGA_resource_handle ggiBufGetMotorHandle(ggiBuf_t buf);
ggiGA_resource_handle ggiBufGetTankHandle(ggiBuf_t buf);
ggiGA_resource_handle ggiBufGetCarbHandle(ggiBuf_t buf);

/* Fills properties with useful default values */
int ggiBufClearMotorProperties(struct ggiGA_resource_props *prop);
int ggiBufClearCarbProperties(struct ggiGA_resource_props *prop);
int ggiBufClearTankProperties(struct ggiGA_resource_props *prop);

/* Group buffers together, e.g. add an alpha channel to a sprite.
 */
int ggiBufClad(ggiBuf_t buf, int numbufs, ggiBuf_t *bufs, ggiBuf_t *res);


/* Use given buffers to overload a visual's drawops.  Will also activate
 * in-pixel alpha channel.
 */
int ggiBufCladVis(ggi_visual_t vis, int numbufs, ggiBuf_t *bufs);


/* Restores to simple GGI visual
 */
int ggiBufStrip(ggi_visual_t vis);




/* Allocate a buffer channel for a running resource.
 * If "forthis" is NULL, then it is treated as though "forthis" == vis.
 * (This allows us to get rid of the void * we were thinking of using.)
 */
ggiBuf_t ggiBufCreateBuffer(ggi_visual_t vis, ggiBuf_t forthis,
			    struct ggiGA_resource_props *prop_motor,
			    struct ggiGA_resource_props *prop_tank,
			    struct ggiGA_resource_props *prop_carb,
			    enum ggiGA_resource_type rtype,
			    enum ggiGA_storage_type stype);



/* Allocate a Z channel for a running resource.  If "forthis" is NULL, then
 * it is treated as though "forthis" == vis. (This allows us to get rid of
 * the void * we were thinking of using.)
 */
ggiBuf_t ggiBufCreateZ(ggi_visual_t vis, ggiBuf_t forthis,
			enum ggiGA_storage_type stype,
			int depth, enum ggiBuf_flags flags);

/* Same for alpha */
ggiBuf_t ggiBufCreateAlpha(ggi_visual_t vis, ggiBuf_t forthis,
			enum ggiGA_storage_type stype,
			int depth, enum ggiBuf_flags flags);


/* Same for swatch */
ggiBuf_t ggiBufCreateSwatch(ggi_visual_t vis, ggiBuf_t forthis,
			enum ggiGA_storage_type stype,
			size_t numpixels, enum ggiBuf_flags flags);


/* Same for Stencil buffers */
ggiBuf_t ggiBufCreateStencil(ggi_visual_t vis, ggiBuf_t forthis,
			enum ggiGA_storage_type stype,
			enum ggiBuf_flags flags);


/* Same for RAW buffers */
ggiBuf_t ggiBufCreateRaw(ggi_visual_t vis, ggiBuf_t forthis,
			long width, long height,
			enum ggiGA_storage_type stype,
			enum ggiBuf_flags flags);




ggiBuf_t ggiBufCreateBufFromVis(ggi_visual_t vis, ggi_visual_t bufvis,
				int x, int y, int w, int h);




/* Destroys the object and releases the resource if it is the
 * last one holding.
 */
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

/* Return values for above */
#define BUF_ACCESSFUNC_UNNEEDED 0x1
#define BUF_ACCESSFUNC_NOSYNC   0x3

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



/* User convenient helper functions */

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

