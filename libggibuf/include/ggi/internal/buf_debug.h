/* $Id: buf_debug.h,v 1.6 2004/11/27 01:19:20 soyt Exp $
******************************************************************************

   BUF debugging macros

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

#ifndef _BUF_INTERNAL_DEBUG_H
#define _BUF_INTERNAL_DEBUG_H


#include <ggi/internal/buf.h>

#include <stdio.h>
#include <stdarg.h>
#include <ggi/types.h>
#include <ggi/gg.h>



__BEGIN_DECLS

/* Exported variables */
GGIBUFAPIVAR uint32     _bufDebug;

__END_DECLS


/* Debugging types
 * bit 0 is reserved! */

#define BUFDEBUG_CORE		(1<<1)	/*   2 */
#define BUFDEBUG_MODE		(1<<2)	/*   4 */
#define BUFDEBUG_COLOR		(1<<3)	/*   8 */
#define BUFDEBUG_DRAW		(1<<4)	/*  16 */
#define BUFDEBUG_MISC		(1<<5)	/*  32 */
#define BUFDEBUG_LIBS		(1<<6)	/*  64 */
#define BUFDEBUG_EVENTS		(1<<7)	/* 128 */

#define BUFDEBUG_ALL	 0x7fffffff
#define BUFDEBUG_SYNC	 0x80000000

#define BUFDEBUG_ISSYNC  (_bufDebug&BUFDEBUG_SYNC)

#ifdef __GNUC__

#ifdef DEBUG
#define BUFDPRINT(args...)        if (_bufDebug & BUFDEBUG_ALL)    ggDPrintf(BUFDEBUG_ISSYNC,"LibBUF",args)
#define BUFDPRINT_CORE(args...)   if (_bufDebug & BUFDEBUG_CORE)   ggDPrintf(BUFDEBUG_ISSYNC,"LibBUF",args)
#define BUFDPRINT_MODE(args...)   if (_bufDebug & BUFDEBUG_MODE)   ggDPrintf(BUFDEBUG_ISSYNC,"LibBUF",args)
#define BUFDPRINT_COLOR(args...)  if (_bufDebug & BUFDEBUG_COLOR)  ggDPrintf(BUFDEBUG_ISSYNC,"LibBUF",args)
#define BUFDPRINT_DRAW(args...)   if (_bufDebug & BUFDEBUG_DRAW)   ggDPrintf(BUFDEBUG_ISSYNC,"LibBUF",args)
#define BUFDPRINT_MISC(args...)   if (_bufDebug & BUFDEBUG_MISC)   ggDPrintf(BUFDEBUG_ISSYNC,"LibBUF",args)
#define BUFDPRINT_LIBS(args...)   if (_bufDebug & BUFDEBUG_LIBS)   ggDPrintf(BUFDEBUG_ISSYNC,"LibBUF",args)
#define BUFDPRINT_EVENTS(args...) if (_bufDebug & BUFDEBUG_EVENTS) ggDPrintf(BUFDEBUG_ISSYNC,"LibBUF",args)
#else /* DEBUG */
#define BUFDPRINT(args...)		do{}while(0)
#define BUFDPRINT_CORE(args...)		do{}while(0)
#define BUFDPRINT_MODE(args...)		do{}while(0)
#define BUFDPRINT_COLOR(args...)	do{}while(0)
#define BUFDPRINT_DRAW(args...)		do{}while(0)
#define BUFDPRINT_MISC(args...)		do{}while(0)
#define BUFDPRINT_LIBS(args...)		do{}while(0)
#define BUFDPRINT_EVENTS(args...)	do{}while(0)
#endif /* DEBUG */

#else /* __GNUC__ */

__BEGIN_DECLS

#ifdef DEBUG
#define BUFDPRINTIF(mask) do {                   \
    if (_bufDebug & mask) {                      \
	    va_list args;                        \
	    fprintf(stderr, "LibBUF: ");         \
	    va_start(args, form);                \
	    vfprintf(stderr, form, args);        \
	    va_end(args);                        \
	    if (BUFDEBUG_ISSYNC) fflush(stderr); \
    }                                            \
} while(0)
#else /* DEBUG */
#define BUFDPRINTIF(mask)  do{}while(0)
#endif  /* DEBUG */

static inline void BUFDPRINT(const char *form,...)        { BUFDPRINTIF(BUFDEBUG_ALL);    }
static inline void BUFDPRINT_CORE(const char *form,...)   { BUFDPRINTIF(BUFDEBUG_CORE);   }
static inline void BUFDPRINT_MODE(const char *form,...)   { BUFDPRINTIF(BUFDEBUG_MODE);   }
static inline void BUFDPRINT_COLOR(const char *form,...)  { BUFDPRINTIF(BUFDEBUG_COLOR);  }
static inline void BUFDPRINT_DRAW(const char *form,...)   { BUFDPRINTIF(BUFDEBUG_DRAW);   }
static inline void BUFDPRINT_MISC(const char *form,...)   { BUFDPRINTIF(BUFDEBUG_MISC);   }
static inline void BUFDPRINT_LIBS(const char *form,...)   { BUFDPRINTIF(BUFDEBUG_LIBS);   }
static inline void BUFDPRINT_EVENTS(const char *form,...) { BUFDPRINTIF(BUFDEBUG_EVENTS); }

__END_DECLS

#endif /* __GNUC__ */

#ifdef DEBUG
#define BUF_ASSERT(x,str) \
{ if (!(x)) { \
	fprintf(stderr,"LibBUF:%s:%d: INTERNAL ERROR: %s\n",__FILE__,__LINE__,str); \
	exit(1); \
} }
#define BUF_APPASSERT(x,str) \
{ if (!(x)) { \
	fprintf(stderr,"LibBUF:%s:%d: APPLICATION ERROR: %s\n",__FILE__,__LINE__,str); \
	exit(1); \
} }
#else /* DEBUG */
#define BUF_ASSERT(x,str)	do{}while(0)
#define BUF_APPASSERT(x,str)	do{}while(0)
#endif /* DEBUG */

#ifdef DEBUG
# define BUFD0(x)	x
#else
# define BUFD0(x)	/* empty */
#endif

#ifdef BUFDLEV
# if BUFDLEV == 1
#  define BUFD1(x)	x
#  define BUFD2(x)	/* empty */
#  define BUFD3(x)	/* empty */
# elif BUFDLEV == 2
#  define BUFD1(x)	x
#  define BUFD2(x)	x
#  define BUFD3(x)	/* empty */
# elif BUFDLEV > 2
#  define BUFD1(x)	x
#  define BUFD2(x)	x
#  define BUFD3(x)	x
# endif
#else
# define BUFD1(x)	/* empty */
# define BUFD2(x)	/* empty */
# define BUFD3(x)	/* empty */
#endif

#endif /* _BUF_INTERNAL_DEBUG_H */
