/* $Id: ovl_debug.h,v 1.5 2004/11/27 01:30:57 soyt Exp $
******************************************************************************

   OVL debugging macros

   Copyright (C) 2001 Christoph Egger	[Christoph_Egger@t-online.de]
  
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

#ifndef _OVL_INTERNAL_DEBUG_H
#define _OVL_INTERNAL_DEBUG_H


#include <ggi/internal/ovl.h>

#include <stdio.h>
#include <stdarg.h>
#include <ggi/types.h>
#include <ggi/gg.h>



__BEGIN_DECLS

/* Exported variables */
GGIOVLAPIVAR uint32     _ovlDebug;

__END_DECLS


/* Debugging types
 * bit 0 is reserved! */

#define OVLDEBUG_CORE		(1<<1)	/*   2 */
#define OVLDEBUG_MODE		(1<<2)	/*   4 */
#define OVLDEBUG_COLOR		(1<<3)	/*   8 */
#define OVLDEBUG_DRAW		(1<<4)	/*  16 */
#define OVLDEBUG_MISC		(1<<5)	/*  32 */
#define OVLDEBUG_LIBS		(1<<6)	/*  64 */
#define OVLDEBUG_EVENTS		(1<<7)	/* 128 */

#define OVLDEBUG_ALL	 0x7fffffff
#define OVLDEBUG_SYNC	 0x80000000

#define OVLDEBUG_ISSYNC  (_ovlDebug&OVLDEBUG_SYNC)

#ifdef __GNUC__

#ifdef DEBUG
#define OVLDPRINT(args...)        if (_ovlDebug & OVLDEBUG_ALL)    ggDPrintf(OVLDEBUG_ISSYNC,"LibOVL",args)
#define OVLDPRINT_CORE(args...)   if (_ovlDebug & OVLDEBUG_CORE)   ggDPrintf(OVLDEBUG_ISSYNC,"LibOVL",args)
#define OVLDPRINT_MODE(args...)   if (_ovlDebug & OVLDEBUG_MODE)   ggDPrintf(OVLDEBUG_ISSYNC,"LibOVL",args)
#define OVLDPRINT_COLOR(args...)  if (_ovlDebug & OVLDEBUG_COLOR)  ggDPrintf(OVLDEBUG_ISSYNC,"LibOVL",args)
#define OVLDPRINT_DRAW(args...)   if (_ovlDebug & OVLDEBUG_DRAW)   ggDPrintf(OVLDEBUG_ISSYNC,"LibOVL",args)
#define OVLDPRINT_MISC(args...)   if (_ovlDebug & OVLDEBUG_MISC)   ggDPrintf(OVLDEBUG_ISSYNC,"LibOVL",args)
#define OVLDPRINT_LIBS(args...)   if (_ovlDebug & OVLDEBUG_LIBS)   ggDPrintf(OVLDEBUG_ISSYNC,"LibOVL",args)
#define OVLDPRINT_EVENTS(args...) if (_ovlDebug & OVLDEBUG_EVENTS) ggDPrintf(OVLDEBUG_ISSYNC,"LibOVL",args)
#else /* DEBUG */
#define OVLDPRINT(args...)		do{}while(0)
#define OVLDPRINT_CORE(args...)		do{}while(0)
#define OVLDPRINT_MODE(args...)		do{}while(0)
#define OVLDPRINT_COLOR(args...)	do{}while(0)
#define OVLDPRINT_DRAW(args...)		do{}while(0)
#define OVLDPRINT_MISC(args...)		do{}while(0)
#define OVLDPRINT_LIBS(args...)		do{}while(0)
#define OVLDPRINT_EVENTS(args...)	do{}while(0)
#endif /* DEBUG */

#else /* __GNUC__ */

__BEGIN_DECLS

#ifdef DEBUG
#define OVLDPRINTIF(mask) do {                   \
    if (_ovlDebug & mask) {                      \
	    va_list args;                        \
	    fprintf(stderr, "LibOVL: ");         \
	    va_start(args, form);                \
	    vfprintf(stderr, form, args);        \
	    va_end(args);                        \
	    if (OVLDEBUG_ISSYNC) fflush(stderr); \
    }                                            \
} while(0)
#else /* DEBUG */
#define OVLDPRINTIF(mask)  do{}while(0)
#endif  /* DEBUG */

static inline void OVLDPRINT(const char *form,...)        { OVLDPRINTIF(OVLDEBUG_ALL);    }
static inline void OVLDPRINT_CORE(const char *form,...)   { OVLDPRINTIF(OVLDEBUG_CORE);   }
static inline void OVLDPRINT_MODE(const char *form,...)   { OVLDPRINTIF(OVLDEBUG_MODE);   }
static inline void OVLDPRINT_COLOR(const char *form,...)  { OVLDPRINTIF(OVLDEBUG_COLOR);  }
static inline void OVLDPRINT_DRAW(const char *form,...)   { OVLDPRINTIF(OVLDEBUG_DRAW);   }
static inline void OVLDPRINT_MISC(const char *form,...)   { OVLDPRINTIF(OVLDEBUG_MISC);   }
static inline void OVLDPRINT_LIBS(const char *form,...)   { OVLDPRINTIF(OVLDEBUG_LIBS);   }
static inline void OVLDPRINT_EVENTS(const char *form,...) { OVLDPRINTIF(OVLDEBUG_EVENTS); }

__END_DECLS

#endif /* __GNUC__ */

#ifdef DEBUG
#define OVL_ASSERT(x,str) \
{ if (!(x)) { \
	fprintf(stderr,"LibOVL:%s:%d: INTERNAL ERROR: %s\n",__FILE__,__LINE__,str); \
	exit(1); \
} }
#define OVL_APPASSERT(x,str) \
{ if (!(x)) { \
	fprintf(stderr,"LibOVL:%s:%d: APPLICATION ERROR: %s\n",__FILE__,__LINE__,str); \
	exit(1); \
} }
#else /* DEBUG */
#define OVL_ASSERT(x,str)	do{}while(0)
#define OVL_APPASSERT(x,str)	do{}while(0)
#endif /* DEBUG */

#ifdef DEBUG
# define OVLD0(x)	x
#else
# define OVLD0(x)	/* empty */
#endif

#ifdef OVLDLEV
# if OVLDLEV == 1
#  define OVLD1(x)	x
#  define OVLD2(x)	/* empty */
#  define OVLD3(x)	/* empty */
# elif OVLDLEV == 2
#  define OVLD1(x)	x
#  define OVLD2(x)	x
#  define OVLD3(x)	/* empty */
# elif OVLDLEV > 2
#  define OVLD1(x)	x
#  define OVLD2(x)	x
#  define OVLD3(x)	x
# endif
#else
# define OVLD1(x)	/* empty */
# define OVLD2(x)	/* empty */
# define OVLD3(x)	/* empty */
#endif

#endif /* _OVL_INTERNAL_DEBUG_H */
