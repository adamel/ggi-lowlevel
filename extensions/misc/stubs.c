/* $Id: stubs.c,v 1.30 1998/10/24 04:03:37 marcus Exp $
***************************************************************************

   Misc extension stubs.

   Copyright (C) 1998 Andreas Beck - becka@ggi-project.org
  
   This library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public
   License as published by the Free Software Foundation; either
   version 2 of the License, or (at your option) any later version.
 
   This library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Library General Public License for more details.
 
   You should have received a copy of the GNU Library General Public
   License along with this library; if not, write to the Free
   Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.

***************************************************************************
*/

#include <stdio.h>

#include "misc_int.h"

int ggiSetSplitline(ggi_visual_t vis,int y)
{	return LIBGGI_MISCEXT(vis)->setsplitline(vis,y); }

int ggiGetRayPos (ggi_visual_t vis,sint32 *x,sint32 *y)
{	return LIBGGI_MISCEXT(vis)->getraypos(vis,x,y); }

int ggiWaitRayPos(ggi_visual_t vis,sint32 *x,sint32 *y)
{	return LIBGGI_MISCEXT(vis)->waitraypos(vis,x,y); }
