/*
******************************************************************************

   LibBuf extension internals.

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

#ifndef _GGI_BUF_INT_H
#define _GGI_BUF_INT_H

#include <ggi/internal/internal.h>
#include <ggi/internal/structs.h>
#include <ggi/galloc.h>
#include <ggi/ga_prop.h>
#include <string.h>

#define HAVE_STRUCT_BUF
#include <ggi/buf.h>


__BEGIN_DECLS
/* Exported variables */
#ifdef BUILDING_LIBBUF
extern ggi_extid    _BufID;
#else
IMPORTVAR ggi_extid _BufID;
#endif

__END_DECLS

/* Our lovely getapi suggest string munger */
#define BUF_GETAPI_GIVE_PIXFMT 1
#define BUF_GETAPI_ALPHA_USED  2
void BUF_getapi_fstr (ggi_visual *vis, char* str, int flags);


/* Protos for the overloadable access methods. */

typedef int (BufBuf2Mem)(ggiBuf_t src, size_t xoffset,
			 size_t yoffset, size_t stride,
			 void *dest, size_t deststride,
			 size_t linewidth, size_t numlines);

typedef int (BufMem2Buf)(ggiBuf_t dest, size_t xoffset,
			 size_t yoffset, size_t stride,
			 void *membuf, size_t srcstride,
			 size_t linewidth, size_t numlines);

typedef int (BufBuf2Buf)(ggiBuf_t dest, size_t xoffset,
			 size_t yoffset, size_t stride,
			 ggiBuf_t src, size_t srcxoffset,
			 size_t srcyoffset, size_t srcstride,
			 size_t linewidth, size_t numlines);

typedef int (BufConst2Buf)(ggiBuf_t dest, size_t xoffset,
			   size_t yoffset, size_t stride,
			   ggi_bufval val, size_t linewidth, size_t numlines);

struct buf_ops {
        int 			usage;

	BufBuf2Mem              *buf2mem;
	BufMem2Buf              *mem2buf;
	BufBuf2Buf              *buf2buf;
	BufConst2Buf            *const2buf;
};


/* One of these is to be kept in the clad visual's private area for each
 * attached buffer, and compared to the values in the object itself before 
 * drawops so the hardware state can be adjusted if needed. That part 
 * isn't implemented in this tree.
 */

struct ggi_bufgc {
	ggi_bufval fg_val, bg_val;
};



struct ggiBuf {
	struct ggiGA_resource_props *props;

	ggiGA_resource_handle res_handle_tank, req_handle_tank;
	ggiGA_resource_handle res_handle_motor, req_handle_motor;
	ggiGA_resource_handle res_handle_carb, req_handle_carb;

	/* We need this, because we can't access directly into
	 * res_handle.
	 */
	enum ggiGA_resource_type type;

	ggi_visual_t vis; /* Visual we are tied to */

	/* Determines, how to compare values with the buffer */
	enum ggiBuf_test test_rule;

	/* Stride is actually in the *db, here temporarily  */
	int w, h, depth, stride;
	int sign;

	/* Our idea of the GC, may not be in sync with hw */
	ggi_bufval fg_val;
	ggi_bufval bg_val;

	/* ops and db can be shared with other objects to keep
	 * things lightweight
	 */
	struct buf_ops *ops;  
	ggi_directbuffer *db;

	/* Pointers to overload the ones in the shared db */
	void *read;
	void *write;
};


/* These are per-visual overloads but not visible in public API */
int ggiBuf_untie(ggi_visual *vis, ggiBuf_t *buf);
int ggiBuf_clad(ggi_visual *vis, int flags, int numbufs, 
		ggiBuf_t *bufs, ggiBuf_t *res);
/* Values for ggiBuf_clad's flags parameter */
#define BUF_CLAD_VISUAL		0x0001

/* Exported variables */
#ifdef BUILDING_LIBBUF
extern ggi_extid    _BufID;
#else
IMPORTVAR ggi_extid _BufID;
#endif

__END_DECLS

/*-* Data types for the API functions */
typedef int (Buffunc_ggiBufStrip)(ggi_visual *vis);
typedef int (Buffunc_ggiBuf_untie)(ggi_visual *vis,
				ggiBuf_t *buf);
typedef int (Buffunc_ggiBuf_clad)(ggi_visual *vis,
				int flags, int numbufs,
				ggiBuf_t *bufs, ggiBuf_t *res);
typedef ggiBuf_t (Buffunc_ggiBuf_tie)(ggi_visual_t vis, 
				      ggiGA_resource_handle handle_tank,
				      ggiGA_resource_handle handle_motor,
				      ggiGA_resource_handle handle_carb, 
				      int narg, void *args);

typedef struct bufpriv {
	/*-* API function pointers */
	Buffunc_ggiBufStrip	*strip;
	Buffunc_ggiBuf_untie	*_untie;
	Buffunc_ggiBuf_clad	*_clad;
	Buffunc_ggiBuf_tie	*_tie;


	/* pointer is needed to override libggi's getapi function */
	ggifunc_getapi		*getapi;
	void 			*cfghand; /* Hack for storage sublibs */

	struct buf_ops def_ops;

	/*-* Other structure members */
	int is_clad;
	struct ggi_visual_opdraw * old_opdraw;

	/* We are clad with this Alpha buffer */
	ggiBuf_t abuf;	
	int achannel;
	struct ggi_bufgc abuf_gc; /* hw state kept here. */

	/* We are clad with this Z buffer */
	ggiBuf_t zbuf;
	struct ggi_bufgc zbuf_gc; /* hw state kept here */


	ggiGA_resource_list *reqlist;  /* Pointer to application provided
                                          "global" request list for lazy API
                                        */

	void *priv;	/* Here sublibs can store visual specific private data.
			 * If you have more than one sublib (for each visual)
			 * that needs private data, just add more pointers or
			 * add the data fields directly in this structure.
			 */
} bufpriv;


/* Used to access the bufpriv structure for a particular visual. */
#define LIBGGI_BUFEXT(vis) ((bufpriv *)LIBGGI_EXT((vis),_BufID))



#endif /* _GGI_BUF_INT_H */
