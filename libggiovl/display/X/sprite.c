/* $Id: sprite.c,v 1.6 2004/11/27 19:38:53 soyt Exp $
******************************************************************************

   OVL implementation for X target - sprite helper functions

   Copyright (C) 2001	Christoph Egger	[Christoph_Egger@t-online.de]
   Copyright (C) 2002	Brian S. Julin	[bri@tull.umassp.edu]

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

#include <stdio.h>

#include "xovl.h"


#include <ggi/display/xcommon.h>
#include <ggi/display/x.h>
#include <X11/X.h>

/* Since LibOvl is likely the only library that will ever successfully 
 * allocate an XCursor, we do not bother to implement a separate 
 * storage dl for it.  Instead we implement the storage functions 
 * here in the LibOvl target.  If we needed to we could split this code 
 * into a storage lib and have LibGAlloc load the lib.  That would be 
 * overkill right now.
 */



int _xovl_cursor_storage2mem(ggi_ll_ststate_t src, size_t xoffset,
			     size_t yoffset, size_t stride,
			     void *dest, size_t deststride,
			     size_t linewidth, size_t numlines)
{
	return 0; /* needs flush */
}

int _xovl_cursor_mem2storage(ggi_ll_ststate_t dest, size_t xoffset,
			     size_t yoffset, size_t stride,
			     void *membuf, size_t srcstride,
			     size_t linewidth, size_t numlines) {
	return 0; /* needs flush */
}

int _xovl_cursor_storage2storage(ggi_ll_ststate_t dest, size_t xoffset,
			   size_t yoffset, size_t stride,
			   ggi_ll_ststate_t src,
			   ggi_ll_stops_t srcops,
			   size_t srcxoffset,
			   size_t srcyoffset, size_t srcstride,
			   size_t linewidth, size_t numlines) {
	return 0; /* needs flush */
}

int _xovl_cursor_const2storage(ggi_ll_ststate_t dest, size_t xoffset,
			       size_t yoffset, size_t stride,
			       ggi_storageval val, size_t linewidth,
			       size_t numlines) {
	return 0; /* needs flush */
}


int sprite_show(ggiOvl_t ovl, ggiOvl_llpriv_t priv)
{
	ggiGA_resource_handle motor;

	motor = ggiOvlGetMotorHandle(ovl);
	LIB_ASSERT(motor != NULL, "ggiOvlGetMotorHandle() failed");
	
	switch (ggiGAGetType(motor) & GA_RT_SUBTYPE_MASK) {
	case (GA_RT_SPRITE_POINTER & GA_RT_SUBTYPE_MASK):
		/* Fake a write; the storage ops will put the 
		 * original contents back into the X Cursor. 
		 */
		(GGI_LL_STOPS(ovl))->const2storage(GGI_LL_STSTATE(ovl),
						   0, 0, 0, 0, 0, 0);
		break;
	case (GA_RT_SPRITE_DONTCARE & GA_RT_SUBTYPE_MASK):
	case (GA_RT_SPRITE_CURSOR & GA_RT_SUBTYPE_MASK):
	case (GA_RT_SPRITE_SPRITE & GA_RT_SUBTYPE_MASK):
		DPRINT("Where in tarnation did you get one of those?\n");
	default:
		return -1;
	}	/* switch */

	return GGI_OK;
}	/* sprite_show */

int sprite_hide(ggiOvl_t ovl)
{
	ggiGA_resource_handle motor;

	motor = ggiOvlGetMotorHandle(ovl);
	LIB_ASSERT(motor != NULL, "ggiOvlGetMotorHandle() failed");
	
	switch (ggiGAGetType(motor) & GA_RT_SUBTYPE_MASK) {
	case (GA_RT_SPRITE_POINTER & GA_RT_SUBTYPE_MASK):
		/* Fill the alpha so the sprite is invisible. */
		break;
	case (GA_RT_SPRITE_DONTCARE & GA_RT_SUBTYPE_MASK):
	case (GA_RT_SPRITE_CURSOR & GA_RT_SUBTYPE_MASK):
	case (GA_RT_SPRITE_SPRITE & GA_RT_SUBTYPE_MASK):
		DPRINT("Where in tarnation did you get one of those?\n");
	default:
		return -1;
	}	/* switch */
	return GGI_OK;
}	/* sprite_hide */
