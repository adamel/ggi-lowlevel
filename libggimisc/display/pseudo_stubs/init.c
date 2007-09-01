/* $Id: init.c,v 1.12 2007/04/03 09:21:24 pekberg Exp $
******************************************************************************

   LibGGIMisc implementation for "pseudo_stubs" target -- Initialization.

   Copyright (c) 2004      Peter Ekberg         peda@lysator.liu.se
   Copyright (c) 2001      Brian S. Julin	bri@calyx.com
   Copyright (c) 1998-2000 Marcus Sundberg      marcus@ggi-project.org 
   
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

#include "config.h"
#include "pseudostubsggimisc.h"
#include <ggi/internal/misc_debug.h>

static struct misc_context_ops misc_pseudo_ops = {
	MISC_pseudo_stubs_waitraypos,
	MISC_pseudo_stubs_getraypos,
	MISC_pseudo_stubs_setsplitline,
};

static int
MISC_pseudo_stubs_init(struct misc_context *ctxt,
		const char *target, const char *args, void *argptr)
{
	struct pseudo_priv *priv;

	priv = calloc(1, sizeof(*priv));
	if (!priv)
		return GGI_ENOMEM;

	priv->parent = NULL;
	sscanf(args, "%p", (void **)&priv->parent_stem);
	if (priv->parent_stem == NULL)
		return GGI_EARGREQ;

	ggiMiscAttach(priv->parent_stem);
	priv->parent = MISC_CONTEXT(priv->parent_stem);
	LIB_ASSERT(priv->parent, "priv->parent == NULL\n");

	ctxt->ops = &misc_pseudo_ops;

#if 0
	ctxt->flags = _ggiMiscGetFlags(priv->parent);
#endif

	ctxt->priv = priv;
	return 0;
}


static int MISC_pseudo_stubs_exit(struct misc_context *ctxt)
{
	struct pseudo_priv *priv = MISC_PSEUDO_PRIV(ctxt);

	if (!priv)
		return 0;

	if (priv->parent_stem) {
		ggiMiscDetach(priv->parent_stem);
		priv->parent_stem = NULL;
	}

	free(ctxt->priv);
	ctxt->priv = NULL;

	return 0;
}

struct misc_module_context MISC_pseudo_stubs = {
	GG_MODULE_INIT("generic-pseudo-stubs-ggimisc", 0, 1, MISC_MODULE_CONTEXT),
	MISC_pseudo_stubs_init,
	MISC_pseudo_stubs_exit
};

static struct misc_module_context *_MISCdl_pseudo_stubs[] = {
	&MISC_pseudo_stubs,
	NULL
};


EXPORTFUNC
int MISCdl_pseudo_stubs(int item, void **itemptr);

int MISCdl_pseudo_stubs(int item, void **itemptr)
{
	struct misc_module_context ***modulesptr;

	switch (item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct misc_module_context ***)itemptr;
		*modulesptr = _MISCdl_pseudo_stubs;
		return GGI_OK;
	default:
		*itemptr = NULL;
	}
	return GGI_ENOTFOUND;
}
