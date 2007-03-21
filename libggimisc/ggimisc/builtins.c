/* $Id: builtins.c,v 1.3 2007/03/10 12:32:40 soyt Exp $
******************************************************************************

   LibGGIMisc builtin target bindings

   Copyright (c) 2005 Christoph Egger
   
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

#include <string.h>

#include "config.h"
#include <ggi/gg.h> /* We use LibGG to manage config files */
#include <ggi/internal/misc.h>
#include <ggi/internal/misc_debug.h>



#ifdef BUILTIN_DISPLAY
extern struct gg_module MISCdl_pseudo_stubs;
#endif
#ifdef BUILTIN_DISPLAY_FBDEV
extern struct gg_module MISCdl_fbdev;
#endif
#ifdef BUILTIN_DISPLAY_SVGALIB
extern struct gg_module MISCdl_svgalib;
#endif
#ifdef BUILTIN_DISPLAY_X
extern struct gg_module MISCdl_x;
#endif
#ifdef BUILTIN_DISPLAY_DIRECTX
extern struct gg_module MISCdl_directx;
#endif


static struct gg_module *modules[] = {

#ifdef BUILTIN_DISPLAY
	&MISCdl_pseudo_stubs,
#endif
#ifdef BUILTIN_DISPLAY_FBDEV
	&MISCdl_fbdev,
#endif
#ifdef BUILTIN_DISPLAY_SVGALIB
	&MISCdl_svgalib,
#endif
#ifdef BUILTIN_DISPLAY_X
	&MISCdl_x,
#endif
#ifdef BUILTIN_DISPLAY_DIRECTX
	&MISCdl_directx,
	{ "GGIMISCdl_directx_ggimisc", &GGIMISCdl_directx_ggimisc },
#endif
	NULL
};


static int
MISCdl(int item, void **itemptr)
{
	struct gg_module ***modulesptr;

	switch (item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct gg_module ***)itemptr;
		*modulesptr = modules;
		return GGI_OK;
	default:
		*itemptr = NULL;
	}
	return GGI_ENOTFOUND;
}

static void *
_builtins_get(void * _, const char *symbol)
{
	if (!strcmp(symbol, "MISCdl")) {
		return (void *)MISCdl;
	}
	DPRINT_LIBS("builtin symbol '%s' not found\n", symbol);
	return NULL;
}

static struct gg_scope *_builtins;

void _ggimiscInitBuiltins(void);
void _ggimiscExitBuiltins(void);

void _ggimiscInitBuiltins(void)
{
	_builtins = ggNewScope("@libggimisc", NULL, &_builtins_get, NULL);
}

void _ggimiscExitBuiltins(void)
{
	ggDelScope(_builtins);
}

#ifndef HAVE_CONFFILE
const char const *_ggimiscbuiltinconf[] = {
#include "builtins.inc"
	NULL
};
#endif /* HAVE_CONFFILE */
