/* $Id: pseudostubsggimisc.h,v 1.4 2007/03/21 15:37:25 cegger Exp $
******************************************************************************

   LibGGIMisc implementation for "pseudo_stubs" target -- header.

   Copyright (c) 2004      Peter Ekberg         peda@lysator.liu.se
   Copyright (c) 2001      Brian S. Julin	bri@calyx.com
   Copyright (c) 1998-1999 Marcus Sundberg      marcus@ggi-project.org  
   
   Permission is hereby granted, free of charge, to any person obtaining a
   copy of this software and associated documentation files (the "Software"),
   to deal in the Software without restriction, including without limitation
   the rights to use, copy, modify, merge, publish, distribute, sublicense,
   and/or sell copies of the Software, and to permit persons to whom the
   Software is furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.

   The above copyright notice applies to all files in this package, unless 
   explicitly stated otherwise in the file itself or in a file named COPYING 
   in the same directory as the file.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

******************************************************************************
*/

#ifndef _GGI_DISPLAY_PSEUDO_STUBS_GGIMISC_H
#define _GGI_DISPLAY_PSEUDO_STUBS_GGIMISC_H

#include <ggi/internal/ggi-dl.h>
#include <ggi/internal/misc.h>


/*-* Function prototypes */

miscfunc_waitraypos   MISC_pseudo_stubs_waitraypos;
miscfunc_getraypos    MISC_pseudo_stubs_getraypos;
miscfunc_setsplitline MISC_pseudo_stubs_setsplitline;

struct pseudo_priv {
	struct misc_context *parent;
	struct gg_stem *parent_stem;
};

#define MISC_PSEUDO_PRIV(ctxt)		((struct pseudo_priv *)(ctxt)->priv)	

#endif /* _GGI_DISPLAY_PSEUDO_STUBS_GGIMISC_H */
