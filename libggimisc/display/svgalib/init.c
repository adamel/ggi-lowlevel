/* $Id: init.c,v 1.12 2007/03/30 19:40:16 cegger Exp $
******************************************************************************

   LibGGIMisc implementation for "svgalib" target -- Initialization.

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
#include "svgalibggimisc.h"

static struct misc_context_ops misc_svga_ops = {
	MISC_svga_waitraypos,
	NULL, /* MISC_svga_getraypos, */
	NULL, /* MISC_svga_setsplitline, */
};

#if defined(__linux__) && defined (WANT_DANGEROUS_SPLITLINE)
#include <asm/io.h>
#define MISCr   0x03CC
#define MISCw   0x03C2
#define CRTIm   0x03B4
#define CRTIc   0x03D4
#define CRTDm   0x03B5
#define CRTDc   0x03D5
#define MISC_COLOR_IO   0x01
#endif

static int
MISC_svga_init(struct misc_context *ctxt,
		const char *target, const char *args, void *argptr)
{
	struct misc_svga_priv *priv;

	/*-* Initialize target-private data structure */
	priv = calloc(1, sizeof(struct misc_svga_priv));
	if (priv == NULL) {
		return GGI_ENOMEM;
	}
	ctxt->priv = priv;

	/*-* Hook in target functions */
	ctxt->ops = &misc_svga_ops;

#if defined(__linux__) && defined (WANT_DANGEROUS_SPLITLINE)
        {
		int tmp = inb(MISCr);
		outb(tmp, MISCw);
		if (tmp & MISC_COLOR_IO) { 
			SVGAMISC_PRIV(vis)->CRTI = CRTIc;
			SVGAMISC_PRIV(vis)->CRTD = CRTDc; 
		} else {
			SVGAMISC_PRIV(vis)->CRTI = CRTIm;
			SVGAMISC_PRIV(vis)->CRTD = CRTDm;
		}	/* if */
        }
	LIBGGI_GGIMISCEXT(vis)->setsplitline = GGIMISC_Svgalib_SetSplitline;
#endif

	/*-* Apply initial values */

	return 0;
}	/* MISC_svga_init */


static int
MISC_svga_exit(struct misc_context *ctxt)
{
	struct misc_svga_priv *priv = MISC_SVGA_PRIV(ctxt);

	if (!priv)
		return 0;

	free(priv);
	ctxt->priv = NULL;

	return 0;
}	/* MISC_svga_exit */


struct misc_module_context MISC_svga = {
	GG_MODULE_INIT("display-svga-ggimisc", 0, 1, MISC_MODULE_CONTEXT),
	MISC_svga_init,
	MISC_svga_exit
};

static struct misc_module_context *_MISCdl_svga[] = {
	&MISC_svga,
	NULL
};


EXPORTFUNC
int MISCdl_svga(int item, void **itemptr);

int MISCdl_svga(int item, void **itemptr)
{
	struct misc_module_context ***modulesptr;

	switch (item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct misc_module_context ***)itemptr;
		*modulesptr = _MISCdl_svga;
		return GGI_OK;
	default:
		*itemptr = NULL;
	}
	return GGI_ENOTFOUND;
}
