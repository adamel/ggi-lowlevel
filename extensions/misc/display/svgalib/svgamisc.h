/* $Id: svgamisc.h,v 1.4 1998/12/18 21:36:24 marcus Exp $
******************************************************************************

   Misc extension for LibGGI SVGAlib-target

   Copyright (C) 1998-1999 Marcus Sundberg	[marcus@ggi-project.org]
 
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

#ifndef _GGI_SVGAMISC_H
#define _GGI_SVGAMISC_H

/*
******************************************************************************
   Things you might want to change.
******************************************************************************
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
******************************************************************************
   Do not change anything below this line.
******************************************************************************
*/

#include <ggi/internal/ggi-dl.h>
#include <ggi/display/svgalib.h>
#include "misc_int.h"

ggimiscfunc_setsplitline  GGI_svga_setsplitline;
ggimiscfunc_waitraypos GGI_svga_waitraypos;

struct svgamisc_priv
{
	unsigned short CRTI,CRTD;
};
#define SVGAMISC_PRIV(vis) ((struct svgamisc_priv*) \
	(LIBGGI_MISCEXT(vis)->private))

#endif /* _GGI_SVGAMISC_H */
