/*
******************************************************************************

   LibGGIMisc extension API header file.

   Copyright (c) 1998 Andreas Beck      becka@ggi-project.org
   Copyright (c) 1999 Marcus Sundberg   marcus@ggi-project.org
   Copyright (c) 2001 Brian S. Julin	bri@calyx.com
   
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

#ifndef _GGI_GGIMISC_H
#define _GGI_GGIMISC_H

#include <ggi/ggi.h>

__BEGIN_DECLS

#define GGI_RP_BORDER	(1 << 27)
#define GGI_RP_BLANK	(1 << 28)
#define GGI_RP_SYNC	(1 << 29)
#define GGI_RP_DONTCARE	(1 << 30)


/* Extension management
 */
int ggiMiscInit(void);
int ggiMiscExit(void);

int ggiMiscAttach(ggi_visual_t vis);
int ggiMiscDetach(ggi_visual_t vis);


/* API functions -- obseleted!
 * Note, these three functions are deprecated and are only held for 
 * backward-compatibility. They are going to be removed for
 * libggimisc version 3.0! New programs should consider to
 * use the functions below. The API name change is only
 * for clean namespace. No difference in functionality.
 */
int ggiWaitRayPos(ggi_visual_t vis, sint32 *x, sint32 *y);
int ggiGetRayPos(ggi_visual_t vis, sint32 *x, sint32 *y);
int ggiSetSplitline(ggi_visual_t vis, int y);



/* API functions
 */
int ggiMiscWaitRayPos(ggi_visual_t vis, sint32 *x, sint32 *y);
int ggiMiscGetRayPos(ggi_visual_t vis, sint32 *x, sint32 *y);
int ggiMiscSetSplitline(ggi_visual_t vis, int y);


__END_DECLS

#endif /* _GGI_MISC_H */
