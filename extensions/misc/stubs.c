/*
    Copyright (C) 1998 Andreas Beck - becka@ggi-project.org

    This program is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program; if not, write to the Free Software
    Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
*/

#include <stdio.h>

#define _BUILDING_LIBGGI

#include <ggi/libggi.h>
#include <ggi/libggi_ext.h>

#include "../../include/internal.h"

#include "misc.h"
#include "misc_int.h"

int ggiSetSplitline(ggi_visual_t vis,int y)
{	return LIBGGI_MISCEXT(vis)->setsplitline(vis,y); }

int ggiGetRayPos (ggi_visual_t vis,sint32 *x,sint32 *y)
{	return LIBGGI_MISCEXT(vis)->getraypos(vis,x,y); }

int ggiWaitRayPos(ggi_visual_t vis,sint32 *x,sint32 *y)
{	return LIBGGI_MISCEXT(vis)->waitraypos(vis,x,y); }
