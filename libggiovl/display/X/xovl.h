/* $Id: pixel.c,v 1.3 2001/10/06 04:26:39 skids Exp $
******************************************************************************

   LibOvl implementation for X target - header.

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

#include "config.h"
#include <ggi/internal/ovl.h>
#include <ggi/internal/ovl_debug.h>
#include <ggi/display/x_galloc.h>

/*
 *	"exported" Function prototypes
 */
OvlTie		OVL_X_tie;

OvlSetPos	OVL_X_setpos;
OvlSetSize	OVL_X_setsize;
OvlSetLense	OVL_X_setlense;
OvlSetVals	OVL_X_setvals;

OvlSetPriority	OVL_X_setpriority;
OvlSetFlags	OVL_X_setflags;

OvlShow		OVL_X_show;
OvlHide		OVL_X_hide;

OvlEnable	OVL_X_enable;
OvlDisable	OVL_X_disable;

/* Structure holding private data.
 */
struct xovl_priv {
  void *dummy;
};

#define XOVL_PRIV(vis) ((struct xovl_priv *)(LIBGGI_OVLEXT(vis)->priv))
