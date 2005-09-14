/* $Id: init.c,v 1.29 2005/09/07 20:12:39 cegger Exp $
******************************************************************************

   LibGGIBUF: plain functions

   Copyright (C) 2001 Brian S. Julin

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

#include <stdio.h>
#include <string.h>

#include "config.h"
#include <ggi/internal/buf.h>
#include <ggi/internal/buf_debug.h>

#include <ggi/gg.h> /* We use LibGG to manage config files */


/* Static variables 
 */
static int 	 _BufLibIsUp       = 0;
static void	*_BufConfigHandle  = NULL;
static char      _Bufconfstub[512] = BUFCONFDIR;
static char     *_Bufconfdir       = _Bufconfstub+BUFTAGLEN;

static ggiGA_resource_list reqdummy = NULL;

uint32_t _bufDebug = 0;



/* Extension ID. Defaulting to -1 should make segfault on abuse more likely...
   This is exported so that sublibs can use it.
 */
ggi_extid _BufID = -1;


#define SUBLIB_PREFIX   "BUFdl_"


/* 
 * Returns the directory where global config files are kept
 */

const char *ggiBufGetConfDir(void)
{
#if defined(__WIN32__) && !defined(__CYGWIN__)
	/* On Win32 we allow overriding of the compiled in path. */
	const char *envdir = getenv("GGI_CONFDIR");
	if (envdir) return envdir;
#endif
	return _Bufconfdir;
}


/* Dummy function which returns -1
   We use this to reset the function pointers */
static int dummyfunc(void)
{
	DPRINT_CORE("dummyfunc() of LibBUF called\n");
	return -1;
}	/* dummyfunc */


/*-* Reset all function pointers to dummyfunc */
static void clearfuncs(bufpriv *priv)
{
	priv->strip	= (void *) dummyfunc;
	priv->_untie	= (void *) dummyfunc;
	priv->_clad	= (void *) dummyfunc;
	priv->_tie	= (void *) dummyfunc;
}	/* clearfuncs */


/* This function is called by LibGGI when the API-list changes */
static int changed(ggi_visual_t vis, int whatchanged)
{
	DPRINT_LIBS("changed(%p, 0x%x) of LibBUF called\n",
		       vis, whatchanged);

	switch (whatchanged) {
	case GGI_CHG_APILIST: {
		int i;
		ggi_dlhandle *lib;
		struct gg_location_iter match;
		char api[GGI_MAX_APILEN], args[GGI_MAX_APILEN];
		bufpriv *priv;

		priv = LIBGGI_BUFEXT(vis);
		clearfuncs(priv);

		match.config = _BufConfigHandle;
		/* We use the old getapi hook, avoiding recursion. */
		for (i=0; priv->getapi(vis, i, api, args) == 0; i++) {
			ggstrlcat(api,"-buf", sizeof(api));
			DPRINT_LIBS("Trying #%d: %s(%s)\n", i, api, args);

			match.name = api;
			ggConfigIterLocation(&match);
			GG_ITER_FOREACH(&match) {
				lib = ggiExtensionLoadDL(vis, match.location,
						args, NULL, SUBLIB_PREFIX);
				if (lib != NULL) break;
			}
			GG_ITER_DONE(&match);
		}
	}
	break;
	}	/* switch */
                                
	return 0;
}	/* changed */



void _ggibufInitBuiltins(void);
void _ggibufExitBuiltins(void);


/* Initialize the extension
 */
int ggiBufInit(void)
{
	int err;
	char *str;
	char *conffile;

	_BufLibIsUp++;
	if (_BufLibIsUp > 1) return 0; /* Initialize only at first call. */

	str = getenv("BUF_DEBUGSYNC");
	if (str != NULL) {
		_bufDebug |= DEBUG_SYNC;
	}
	
	str = getenv("BUF_DEBUG");
	if (str != NULL) {
		_bufDebug |= atoi(str) & DEBUG_ALL;
		DPRINT_CORE("%s Debugging=%d\n",
			       DEBUG_ISSYNC ? "sync" : "async",
			       _bufDebug);
	}

	conffile = malloc(strlen(ggiBufGetConfDir()) + 1
			  + strlen(BUFCONFFILE) +1);
	if (conffile == NULL) {
		fprintf(stderr,"LibBuf: unable to allocate memory for config filename.\n");
		return GGI_ENOMEM;
	}
	sprintf(conffile, "%s/%s",
		ggiBufGetConfDir(), BUFCONFFILE);
	err = ggLoadConfig(conffile, &_BufConfigHandle);
	if (err != GGI_OK) {
		fprintf(stderr,"LibBuf: couldn't open %s\n",
			conffile);
		free(conffile);
		_BufLibIsUp--;
		return err;
	}	/* if */
	free(conffile);

	_BufID = ggiExtensionRegister("BUF", sizeof(bufpriv), changed);

	if (_BufID < 0) {
		fprintf(stderr,
			"LibBuf: failed to register as extension.\n");
		_BufLibIsUp--;
		ggFreeConfig(_BufConfigHandle);
		return _BufID;
	}	/* if */

	DPRINT_CORE("LibBUF Initialized.  Now Initializing LibGAlloc\n");

	if (ggiGAInit() != GGI_OK) {
		DPRINT_CORE("Failure when initializing LibGAlloc\n");
		ggiBufExit();
		return GGI_EFATAL;
	}

	_ggibufInitBuiltins();

	return 0;
}	/* ggiBufInit */


/* Deinitialize the extension
 */
int ggiBufExit(void)
{
	int rc;

	if (!_BufLibIsUp) return -1;

	if (_BufLibIsUp > 1) {
		DPRINT_CORE("LibBUF exiting this instance.\n");
		/* Exit only at last call */
		_BufLibIsUp--;
		return 0;
	}	/* if */

	_ggibufExitBuiltins();

	DPRINT_CORE("LibBUF exiting last instance.\n");
	rc = ggiExtensionUnregister(_BufID);
	ggFreeConfig(_BufConfigHandle);

	_BufLibIsUp = 0;

	ggiGAExit();

	return rc;
}	/* ggiBufExit */


/* Attach the extension to a visual
 */
int ggiBufAttach(ggi_visual_t vis, ggiGA_resource_list *reqlist)
{
	int rc;

	DPRINT_CORE("ggiBufAttach(%p) called\n", vis);

	rc = ggiExtensionAttach(vis, _BufID);
	if (rc < 0) {
		DPRINT_CORE("Failed to attach myself to this visual.\n");
		goto err0;
	}	/* if */

	if (rc == 0) {
		rc = ggiGAAttach(vis);
		if (rc < 0) {
			DPRINT_CORE("LibGAlloc Failed to attach to this visual.\n");
			goto err1;
		}	/* if */
		rc = 0;

		/* We are actually creating the primary instance. */
		memset(LIBGGI_BUFEXT(vis), 0, sizeof(bufpriv));
		LIBGGI_BUFEXT(vis)->priv = NULL;

		/*-* Apply initial values */
		LIBGGI_BUFEXT(vis)->is_clad = 0;
		LIBGGI_BUFEXT(vis)->old_opdraw = NULL;
		LIBGGI_BUFEXT(vis)->abuf = NULL;
		LIBGGI_BUFEXT(vis)->zbuf = NULL;
		LIBGGI_BUFEXT(vis)->getapi = vis->opdisplay->getapi;
		LIBGGI_BUFEXT(vis)->cfghand = _BufConfigHandle;
		LIBGGI_BUFEXT(vis)->achannel = 0;
	
		if (reqlist == NULL) {
			LIBGGI_BUFEXT(vis)->reqlist = &reqdummy;
		} else {
			LIBGGI_BUFEXT(vis)->reqlist = reqlist;
		}	/* if */

		/* Now fake an "API change" so the right libs get loaded */
		changed(vis, GGI_CHG_APILIST);
	}	/* if */

	return rc;

err1:
	ggiExtensionDetach(vis, _BufID);
err0:
	return rc;
}	/* ggiBufAttach */


/* Detach the extension from a visual
 */
int ggiBufDetach(ggi_visual_t vis)
{
	int rc;
	ggiGA_resource_list list = NULL;
	ggiGA_resource_handle current = NULL;
	ggiGA_resource_handle next = NULL;

	int type;
	bufpriv *priv = NULL;

	priv = LIBGGI_BUFEXT(vis)->priv;

	DPRINT_CORE("ggiBufDetach(%p) called\n", vis);

	rc = ggiExtensionDetach(vis, _BufID);
	if (rc != 0) return rc;

	rc = ggiGAGet(vis, &list);
	LIB_ASSERT(rc == GALLOC_OK, "ggiGAGet() failed");

	current = list;
	while (current != NULL) {
		if (ggiGAGetVisual(current) != vis) {
			current = ggiGAGetNext(current);
			continue;
		}	/* if */

		next = ggiGAGetNext(current);
                
		/* Release all types of buffers here */
		type = (ggiGAGetType(current) & GA_RT_TYPE_MASK);
		if (type == GA_RT_BUFFER) {
			rc = ggiGARelease(vis, &list, &current);
			LIB_ASSERT(rc == GALLOC_OK, "ggiGARelease() failed");
		}	/* if */

		current = next;
	}	/* while */

	if (priv != NULL) {
		if (priv->old_opdraw != NULL) {
			if (priv->is_clad) {
				/* Restore the visual's drawing primitives. */
				memcpy(vis->opdraw, priv->old_opdraw, 
				       sizeof(struct ggi_visual_opdraw));
			}	/* if */

			free(priv->old_opdraw);
		}	/* if */

		free(priv);
	}	/* if */

	ggiGADetach(vis);

	return rc;
}	/* ggiBufDetach */


/* This should be included by exactly _one_ file in each extension library. */
#include <ggi/internal/ggilibinit.h>
