/* $Id: blt_debug.h,v 1.5 2004/09/18 12:18:39 cegger Exp $
******************************************************************************

   BLT debugging macros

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

#ifndef _BLT_INTERNAL_DEBUG_H
#define _BLT_INTERNAL_DEBUG_H


#include <ggi/internal/blt.h>

#include <stdio.h>
#include <stdarg.h>
#include <ggi/types.h>
#include <ggi/gg.h>



__BEGIN_DECLS

/* Exported variables */
GGIBLTAPIVAR uint32     _bltDebug;

__END_DECLS


/* Debugging types
 * bit 0 is reserved! */

#define BLTDEBUG_CORE		(1<<1)	/*   2 */
#define BLTDEBUG_MODE		(1<<2)	/*   4 */
#define BLTDEBUG_COLOR		(1<<3)	/*   8 */
#define BLTDEBUG_DRAW		(1<<4)	/*  16 */
#define BLTDEBUG_MISC		(1<<5)	/*  32 */
#define BLTDEBUG_LIBS		(1<<6)	/*  64 */
#define BLTDEBUG_EVENTS		(1<<7)	/* 128 */

#define BLTDEBUG_ALL	 0x7fffffff
#define BLTDEBUG_SYNC	 0x80000000

#define BLTDEBUG_ISSYNC  (_bltDebug&BLTDEBUG_SYNC)

#ifdef __GNUC__

#ifdef DEBUG
#define BLTDPRINT(args...)        if (_bltDebug & BLTDEBUG_ALL)    ggDPrintf(BLTDEBUG_ISSYNC,"LibBLT",args)
#define BLTDPRINT_CORE(args...)   if (_bltDebug & BLTDEBUG_CORE)   ggDPrintf(BLTDEBUG_ISSYNC,"LibBLT",args)
#define BLTDPRINT_MODE(args...)   if (_bltDebug & BLTDEBUG_MODE)   ggDPrintf(BLTDEBUG_ISSYNC,"LibBLT",args)
#define BLTDPRINT_COLOR(args...)  if (_bltDebug & BLTDEBUG_COLOR)  ggDPrintf(BLTDEBUG_ISSYNC,"LibBLT",args)
#define BLTDPRINT_DRAW(args...)   if (_bltDebug & BLTDEBUG_DRAW)   ggDPrintf(BLTDEBUG_ISSYNC,"LibBLT",args)
#define BLTDPRINT_MISC(args...)   if (_bltDebug & BLTDEBUG_MISC)   ggDPrintf(BLTDEBUG_ISSYNC,"LibBLT",args)
#define BLTDPRINT_LIBS(args...)   if (_bltDebug & BLTDEBUG_LIBS)   ggDPrintf(BLTDEBUG_ISSYNC,"LibBLT",args)
#define BLTDPRINT_EVENTS(args...) if (_bltDebug & BLTDEBUG_EVENTS) ggDPrintf(BLTDEBUG_ISSYNC,"LibBLT",args)
#else /* DEBUG */
#define BLTDPRINT(args...)		do{}while(0)
#define BLTDPRINT_CORE(args...)		do{}while(0)
#define BLTDPRINT_MODE(args...)		do{}while(0)
#define BLTDPRINT_COLOR(args...)	do{}while(0)
#define BLTDPRINT_DRAW(args...)		do{}while(0)
#define BLTDPRINT_MISC(args...)		do{}while(0)
#define BLTDPRINT_LIBS(args...)		do{}while(0)
#define BLTDPRINT_EVENTS(args...)	do{}while(0)
#endif /* DEBUG */

#else /* __GNUC__ */

__BEGIN_DECLS

#ifdef DEBUG
#define BLTDPRINTIF(mask) do {                   \
    if (_bltDebug & mask) {                      \
	    va_list args;                        \
	    fprintf(stderr, "LibBLT: ");         \
	    va_start(args, form);                \
	    vfprintf(stderr, form, args);        \
	    va_end(args);                        \
	    if (BLTDEBUG_ISSYNC) fflush(stderr); \
    }                                            \
} while(0)
#else /* DEBUG */
#define BLTDPRINTIF(mask)  do{}while(0)
#endif  /* DEBUG */

static inline void BLTDPRINT(const char *form,...)        { BLTDPRINTIF(BLTDEBUG_ALL);    }
static inline void BLTDPRINT_CORE(const char *form,...)   { BLTDPRINTIF(BLTDEBUG_CORE);   }
static inline void BLTDPRINT_MODE(const char *form,...)   { BLTDPRINTIF(BLTDEBUG_MODE);   }
static inline void BLTDPRINT_COLOR(const char *form,...)  { BLTDPRINTIF(BLTDEBUG_COLOR);  }
static inline void BLTDPRINT_DRAW(const char *form,...)   { BLTDPRINTIF(BLTDEBUG_DRAW);   }
static inline void BLTDPRINT_MISC(const char *form,...)   { BLTDPRINTIF(BLTDEBUG_MISC);   }
static inline void BLTDPRINT_LIBS(const char *form,...)   { BLTDPRINTIF(BLTDEBUG_LIBS);   }
static inline void BLTDPRINT_EVENTS(const char *form,...) { BLTDPRINTIF(BLTDEBUG_EVENTS); }

__END_DECLS

#endif /* __GNUC__ */

#ifdef DEBUG
#define BLT_ASSERT(x,str) \
{ if (!(x)) { \
	fprintf(stderr,"LibBLT:%s:%d: INTERNAL ERROR: %s\n",__FILE__,__LINE__,str); \
	exit(1); \
} }
#define BLT_APPASSERT(x,str) \
{ if (!(x)) { \
	fprintf(stderr,"LibBLT:%s:%d: APPLICATION ERROR: %s\n",__FILE__,__LINE__,str); \
	exit(1); \
} }
#else /* DEBUG */
#define BLT_ASSERT(x,str)	do{}while(0)
#define BLT_APPASSERT(x,str)	do{}while(0)
#endif /* DEBUG */

#ifdef DEBUG
# define BLTD0(x)	x
#else
# define BLTD0(x)	/* empty */
#endif

#ifdef BLTDLEV
# if BLTDLEV == 1
#  define BLTD1(x)	x
#  define BLTD2(x)	/* empty */
#  define BLTD3(x)	/* empty */
# elif BLTDLEV == 2
#  define BLTD1(x)	x
#  define BLTD2(x)	x
#  define BLTD3(x)	/* empty */
# elif BLTDLEV > 2
#  define BLTD1(x)	x
#  define BLTD2(x)	x
#  define BLTD3(x)	x
# endif
#else
# define BLTD1(x)	/* empty */
# define BLTD2(x)	/* empty */
# define BLTD3(x)	/* empty */
#endif

#endif /* _BLT_INTERNAL_DEBUG_H */
