/* $Id: z-lib.h,v 1.4 2004/11/03 20:47:31 cegger Exp $
******************************************************************************

   Graphics library for GGI.  Handy macros and inlines for Z buffer.

   Copyright (C) 2001 Brian S. Julin [bri@tull.umassp.edu]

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

#include "ggi/internal/buf.h"

#define Z_COMMON_INIT \
priv = LIBGGI_BUFEXT(vis);		\
zbuf = priv->zbuf;			\
zflags = (GGI_LL_MATHGC(zbuf))->math;	\
defz = (GGI_LL_GC(zbuf))->fgsrc;	\
stops = GGI_LL_STOPS(zbuf);		\
ststate = GGI_LL_STSTATE(zbuf);


#define Z_SWITCH_SINGLE(z, do_op, updatez) \
do {								\
	switch (zflags & BUF_CMP_MASK) {			\
	case BUF_CMP_EQ:					\
	  if (z != defz) break;					\
	  do_op;						\
	  break;						\
	case BUF_CMP_LT | BUF_CMP_GT:				\
	  if (z == defz) break;					\
	  do_op;						\
	  if (!(zflags & BUF_DISPOSE)) { updatez; }		\
	  break;						\
	case BUF_CMP_LT:					\
	  if (defz >= z) break;					\
	  do_op;						\
	  if (!(zflags & BUF_DISPOSE)) { updatez; }		\
	  break;						\
	case BUF_CMP_GT:					\
	  if (defz <= z) break;					\
	  do_op;						\
	  if (!(zflags & BUF_DISPOSE)) { updatez; }		\
	  break;						\
	case BUF_CMP_LTE:					\
	  if (defz > z) break;					\
	  do_op;						\
	  if (!(zflags & BUF_DISPOSE)) { updatez; }		\
	  break;						\
	case BUF_CMP_GTE:					\
	  if (defz < z) break;					\
	  do_op;						\
	  if (!(zflags & BUF_DISPOSE)) { updatez; }		\
	  break;						\
	default:						\
	  do_op;						\
	  if (!(zflags & BUF_DISPOSE)) { updatez; }		\
	  break;						\
	}							\
} while (0)


#define Z_COMMON_ENTRY_SWITCH \
switch (zflags & BUF_CMP_MASK) {	\
 case BUF_CMP_EQ:			\
	goto entry_eq;			\
 case BUF_CMP_LT | BUF_CMP_GT:		\
	goto entry_ne;			\
 case BUF_CMP_LT:			\
	goto entry_lt;			\
 case BUF_CMP_GT:			\
	goto entry_gt;			\
 case BUF_CMP_LTE:			\
	goto entry_lte;			\
 case BUF_CMP_GTE:			\
	goto entry_gte;			\
 default:				\
	break;				\
}


#define Z_COMMON_RUN_SPANS(getz, do_op, updatez, op, entry, skip, nextloop) \
while (w) {								\
	bufw = w;							\
	if (bufw > (int)(MAX_STACK / sizeof(z[0])))			\
		bufw = MAX_STACK / sizeof(z[0]);			\
	w -= bufw;							\
	getz;								\
 entry:									\
	bufidx = idx = 0;						\
  									\
	if (skipping) goto skip; 					\
  									\
	for (;;) {							\
		int jmploop = 0;					\
		while (!(defz op z[bufidx])) {				\
			bufidx++;					\
			if (bufidx == bufw) {				\
				x += bufidx - idx;			\
				jmploop = 1;				\
				break;					\
			}						\
		}							\
		if (jmploop) break;					\
		x += bufidx - idx;					\
		idx = bufidx;						\
    									\
	skip:								\
		while (defz op z[bufidx]) {				\
			bufidx++;					\
			if (bufidx == bufw) {				\
				skipping += bufidx - idx;		\
				idx = bufidx;				\
				jmploop = 1;				\
				break;					\
			}						\
		}							\
		if (jmploop) break;					\
		do_op;							\
		if (!(zflags & BUF_DISPOSE)) updatez;			\
		x += skipping + bufidx - idx;				\
		idx = bufidx;						\
		skipping = 0;						\
	}								\
}									\
if (skipping) {								\
	do_op;								\
	if (!(zflags & BUF_DISPOSE)) updatez;				\
}
