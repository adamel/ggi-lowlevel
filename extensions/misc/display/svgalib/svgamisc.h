/* 
 * Misc extension for LibGGI SVGAlib-target
 * 
 * Copyright (C) 1998 Marcus Sundberg [marcus@ggi-project.org]
 * 
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the Free
 * Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 * 
*/ 

/*
 * ------------------------------------------------------------------------
 * Things you might want to change.
 * ------------------------------------------------------------------------
 */ 

/* Splitline support.
   This is experimental and not guaranteed to work on all
   cards.
   
   It has been successfully tested on CL5430 and Matrox
   Millenium (I and II) in all modes supported by SVGAlib.

   However this does not mean it will work on your card.
   Defining this might cause anything to happen to your
   computer.
   
   Now that you've been warned you're welcome to test it
   and send me bugreports and fixes. Just be sure to sync
   all disks before testing this. */
/*
#define WANT_DANGEROUS_SPLITLINE
*/

/*
 * ------------------------------------------------------------------------
 * Do not change anything below this line.
 * ------------------------------------------------------------------------
 */ 

struct svgamisc_priv
{
	unsigned short CRTI,CRTD;
};
#define SVGAMISC_PRIV(vis) ((struct svgamisc_priv*)(LIBGGI_MISCEXT(vis)->private))
