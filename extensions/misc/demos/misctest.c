/*
    Copyright (C) 1997 Uwe Maurer - uwe_maurer@t-online.de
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

#include <ggi/libggi.h>
#include <ggi/libggi_ext.h>
#include "../misc.h"

void main()
{
	ggi_visual_t vis;
	int temp;

	temp=ggiInit();    printf("ggiInit  : %i\n",temp);
	temp=ggiMiscInit();printf("MiscInit : %i\n",temp);

	vis=ggiOpen(NULL);
	ggiSetGraphMode(vis,640,480,640,480,GT_8BIT);
	
	ggiMiscAttach(vis);

	ggiSetGCForeground(vis,1);

	for(temp=0;temp<480;temp+=3) 
		ggiDrawLine(vis,0,temp,639,479-temp);

	for(temp=0;temp<490;temp++) 
	{ 
		ggiSetSplitline(vis,temp);
	}

	ggiMiscDetach(vis);

	ggiClose(vis);

	temp=ggiMiscExit();printf("MiscExit : %i\n",temp);
	temp=ggiExit();    printf("ggiExit  : %i\n",temp);
}
