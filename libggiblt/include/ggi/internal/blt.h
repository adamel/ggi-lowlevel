/*
******************************************************************************

   LibBLT: extension internals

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

#ifndef _GGI_BLT_INT_H
#define _GGI_BLT_INT_H

#include <ggi/internal/internal.h>
#include <ggi/galloc.h>
#include <ggi/internal/blt_debug.h>

#define HAVE_STRUCT_BLT
#include <ggi/blt.h>

__BEGIN_DECLS

/* Exported variables */
#ifdef BUILDING_LIBBLT
extern ggi_extid    _bltID;
#else
IMPORTVAR ggi_extid _bltID;
#endif

__END_DECLS



/* Internal data types */
struct CrossBlt_t {
	ggiBlt_t src;
	ggiBlt_t dst;
	int width, height;
	enum ggiGA_rop rop;
};

struct MultiCrossBlt_t {
	ggiBlt_source_list src;
	size_t nmemb;
	ggiBlt_t blt;
	int width, height;
};

struct PolyCrossBlt_t {
	ggiBlt_source_list src;
	size_t nmemb;
	ggiBlt_t blt;
	int width, height;
};


enum blt_op {
	BLT_CROSSBLIT =		0x0001,
	BLT_MUTLICROSSBLT =	0x0002,
	BLT_POLYCROSSBLT =	0x0003,
};

struct queue_t {
	struct queue_t *next;
	enum blt_op op;
	union {
		struct CrossBlt_t CrossBlt;
		struct MultiCrossBlt_t MultiCrossBlt;
		struct PolyCrossBlt_t PolyCrossBlt;
	} queuedata;
};


struct ggiBlt {
	struct ggiGA_ResourceProperties *props;
	ggiGA_resource_handle res_handle, req_handle;
	ggi_visual_t vis;
	int w,h;

	void *alpha;

	enum ggiGA_coord_mode cm;
	ggi_flags sync_mode;

	struct queue_t *queue;

	/* image */
	void *target;
};

/* Data types for the API functions */
typedef int (BltTie)(ggiBlt_t blt, ggiGA_resource_handle handle);

typedef int (BltSetImage)(ggiBlt_t blt, ggi_visual_t vis,
			  int x, int y, unsigned char *alpha);



typedef int (BltCrossBlit)(ggiBlt_t src, ggiBlt_t dst, int width, int height,
			   enum ggiGA_rop rop);

typedef int (BltMultiCrossBlit)(ggiBlt_source_list src, size_t nmemb,
				ggiBlt_t blt, int width, int height);

typedef int (BltPolyCrossBlit)(ggiBlt_source_list src, size_t nmemb,
			       ggiBlt_t blt, int width, int height);



typedef int (BltCrossVis2Vis)(ggi_visual_t src, int sx,int sy, int sw,int sh,
			      ggi_visual_t dst, int dx, int dy,
			      int width, int height, enum ggiGA_rop rop,
			      enum ggiGA_coord_mode cm);

typedef int (BltCrossBlit2Vis)(ggiBlt_t blt, ggi_visual_t vis,
			       int dx, int dy, int width, int height,
			       enum ggiGA_rop rop, enum ggiGA_coord_mode cm);

typedef int (BltBlit2Vis)(ggiBlt_t blt, int dx, int dy, int width, int height,
			  enum ggiGA_rop rop);



typedef struct bltpriv {
	BltTie			*tie;
	BltSetImage		*setimage;

	BltCrossBlit		*crossblit;
	BltMultiCrossBlit	*multicrossblit;
	BltPolyCrossBlit	*polycrossblit;

	BltCrossVis2Vis		*crossvis2vis;
	BltCrossBlit2Vis	*crossblit2vis;
	BltBlit2Vis		*blit2vis;
	

	ggiGA_resource_list *reqlist;  /* Pointer to application provided 
					  "global" request list for lazy API */

	void *priv;	/* Here sublibs can store visual specific private data.
			   If you have more than one sublib (for each visual)
			   that needs private data, just add more pointers or
			   add the data fields directly in this structure. */
} bltpriv;

/* Used to access the bltpriv structure for a particular visual. */
#define LIBGGI_BLTEXT(vis) ((bltpriv *)LIBGGI_EXT((vis),_bltID))



int ggiBltAddQueue(ggiBlt_t blt, enum blt_op op, ...);


#endif /* _GGI_BLT_INT_H */
