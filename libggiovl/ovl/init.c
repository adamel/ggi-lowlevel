/* $Id: init.c,v 1.23 2005/09/02 18:51:58 cegger Exp $
******************************************************************************

   LibOVL: extension initialization.

   Copyright (C) 2000 Christoph Egger   [Christoph_Egger@t-online.de]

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
#include <ggi/internal/ovl.h>
#include <ggi/internal/ovl_debug.h>

#include <ggi/gg.h> /* We use LibGG to manage config files */

#include <ggi/galloc.h>

/* Static variables 
 */
static int 	 _ovlLibIsUp       = 0;
static void	*_ovlConfigHandle  = NULL;
static char      _ovlconfstub[512] = OVLCONFDIR;
static char     *_ovlconfdir       = _ovlconfstub+OVLTAGLEN;

static ggiGA_resource_list reqdummy = NULL;


uint32_t _ovlDebug = 0;



/* Extension ID. Defaulting to -1 should make segfault on abuse more likely...
 * This is exported so that sublibs can use it.
 */
ggi_extid _ovlID = -1;

#define SUBLIB_PREFIX	"OVLdl_"


/* 
 * Returns the directory where global config files are kept
 */

const char *ggiOvlGetConfDir(void)
{
#if defined(__WIN32__) && !defined(__CYGWIN__)
	/* On Win32 we allow overriding of the compiled in path. */
	const char *envdir = getenv("GGI_CONFDIR");
	if (envdir) return envdir;
#endif
	return _ovlconfdir;
}


/* Dummy function which returns -1
   We use this to reset the function pointers */
static int dummyfunc(void)
{
	DPRINT_CORE("dummyfunc() of LibOVL called\n");

	return GALLOC_EUNAVAILABLE;
}	/* dummyfunc */


/* Reset all function pointers to dummyfunc */
static void clearfuncs(ovlpriv *priv)
{
	priv->tie = (void *)dummyfunc;

	priv->setimage = (void *)dummyfunc;

	priv->setpos = (void *)dummyfunc;
	priv->setsize = (void *)dummyfunc;
	priv->setlense = (void *)dummyfunc;
	priv->setvals = (void *)dummyfunc;

	priv->setpriority = (void *)dummyfunc;
	priv->setflags = (void *)dummyfunc;

	priv->show = (void *)dummyfunc;
	priv->hide = (void *)dummyfunc;

	priv->enable = (void *)dummyfunc;
	priv->disable = (void *)dummyfunc;
}	/* clearfuncs */


/* This function is called by LibGGI when the API-list changes */
static int changed(ggi_visual_t vis, int whatchanged)
{
	DPRINT_LIBS("changed(%p, 0x%x) of LibOVL called\n",
			vis, whatchanged);

	switch (whatchanged) {
	case GGI_CHG_APILIST: {
		int i;
		ggi_dlhandle *lib;
		struct gg_location_iter match;
		char api[GGI_MAX_APILEN], args[GGI_MAX_APILEN];

		clearfuncs(LIBGGI_OVLEXT(vis));

		match.config = _ovlConfigHandle;
		for (i=0; ggiGetAPI(vis, i, api, args) == 0; i++) {
			ggstrlcat(api,"-ovl",sizeof(api));
			DPRINT_LIBS("Trying #%d: %s(%s)\n", i, api, args);

			match.name = api;
			ggConfigIterLocation(&match);
			GG_ITER_FOREACH(&match) {
				lib = ggiExtensionLoadDL(vis, match.location,
						args, NULL, SUBLIB_PREFIX);
				if (lib != NULL) break;
			}
			GG_ITER_DONE(&match);
		}	/* for */
	}
	break;
	}	/* switch */
                                
	return 0;
}	/* changed */


void _ggiovlInitBuiltins(void);
void _ggiovlExitBuiltins(void);


/* Initialize the extension
 */
int ggiOvlInit(void)
{
	int err;
	char *str;
	char *conffile;

	_ovlLibIsUp++;
	if (_ovlLibIsUp > 1) return 0; /* Initialize only at first call. */
	
	
	str = getenv("OVL_DEBUGSYNC");
	if (str != NULL) {
		_ovlDebug |= DEBUG_SYNC;
	}
	
	str = getenv("OVL_DEBUG");
	if (str != NULL) {
		_ovlDebug |= atoi(str) & DEBUG_ALL;
		DPRINT_CORE("%s Debugging=%d\n",
			       DEBUG_ISSYNC ? "sync" : "async",
			       _ovlDebug);
	}

	conffile = malloc(strlen(ggiOvlGetConfDir()) + 1
			  + strlen(OVLCONFFILE) +1);
	if (conffile == NULL) {
		fprintf(stderr,"LibOVL: unable to allocate memory for config filename.\n");
		return GGI_ENOMEM;
	}
	sprintf(conffile, "%s/%s",
		ggiOvlGetConfDir(), OVLCONFFILE);
	err = ggLoadConfig(conffile, &_ovlConfigHandle);
	if (err != GGI_OK) {
		fprintf(stderr,"LibOVL: couldn't open %s\n",
			conffile);
		free(conffile);
		_ovlLibIsUp--;
		return err;
	}	/* if */
	free(conffile);

	_ovlID = ggiExtensionRegister("OVL", sizeof(ovlpriv), changed);

	if (_ovlID < 0) {
		fprintf(stderr,
			"LibOVL: failed to register as extension.\n");
		_ovlLibIsUp--;
		ggFreeConfig(_ovlConfigHandle);
		return _ovlID;
	}	/* if */

	if (ggiGAInit() != GGI_OK) {
		DPRINT_CORE("Failure when initializing LibGAlloc\n");
		ggiOvlExit();
		return GGI_EFATAL;
	}	/* if */

	_ggiovlInitBuiltins();

	return 0;
}	/* ggiOvlInit */


/* Deinitialize the extension
 */
int ggiOvlExit(void)
{
	int rc;
    
	if (!_ovlLibIsUp) return -1;

	if (_ovlLibIsUp > 1) {
		DPRINT_CORE("LibOVL exiting this instance.\n");
		/* Exit only at last call */
		_ovlLibIsUp--;
		return 0;
	}	/* if */

	_ggiovlExitBuiltins();
	
	DPRINT_CORE("LibOVL exiting last instance.\n");
	rc = ggiExtensionUnregister(_ovlID);
	ggFreeConfig(_ovlConfigHandle);

	_ovlLibIsUp = 0;

	ggiGAExit();

	return rc;
}	/* ggiOvlExit */


/* Attach the extension to a visual
 */
int ggiOvlAttach(ggi_visual_t vis, ggiGA_resource_list *reqlist)
{
	int rc;

	DPRINT_CORE("ovlAttach(%p) called\n", vis);

	rc = ggiExtensionAttach(vis, _ovlID);
	if (rc < 0) {
		DPRINT_CORE("Failed to attach myself to this visual.\n");
		goto err0;
	}	/* if */

	if (rc == 0) {
		rc = ggiGAAttach(vis);
		if (rc < 0) {
			goto err1;
		}	/* if */
		rc = 0;

		/* We are actually creating the primary instance. */
		memset(LIBGGI_OVLEXT(vis), 0, sizeof(ovlpriv));
		LIBGGI_OVLEXT(vis)->priv = NULL;
		if (reqlist == NULL) {
			LIBGGI_OVLEXT(vis)->reqlist = &reqdummy;
		} else {
			LIBGGI_OVLEXT(vis)->reqlist = reqlist;
		}	/* if */

		/* Now fake an "API change" so the right libs get loaded */
		changed(vis, GGI_CHG_APILIST);
	}	/* if */

	return rc;

err1:
	ggiExtensionDetach(vis, _ovlID);
err0:
	return rc;
}	/* ggiOvlAttach */


/* Detach the extension from a visual
 */
int ggiOvlDetach(ggi_visual_t vis)
{
	int rc;

	ggiGA_resource_list list = NULL;
	ggiGA_resource_handle current = NULL;
	ggiGA_resource_handle next = NULL;

	int type;
	ovlpriv *priv = NULL;

	priv = LIBGGI_OVLEXT(vis)->priv;

	DPRINT_CORE("ovlDetach(%p) called\n", vis);

	rc = ggiExtensionDetach(vis, _ovlID);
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

		/* Release all sprites/videos/windows here */
		type = (ggiGAGetType(current) & GA_RT_TYPE_MASK);
		if (type == GA_RT_SPRITE ||
			type == GA_RT_WINDOW ||
			type == GA_RT_VIDEO)
		{
			rc = ggiGARelease(vis, &list, &current);
			LIB_ASSERT(rc == GALLOC_OK, "ggiGARelease() failed");
		}	/* if */

		current = next;
	}	/* while */

	rc = ggiGAEmptyList(&list);
	LIB_ASSERT(rc == GALLOC_OK, "ggiGAEmptyList() failed");

	if (priv != NULL) {
		free(priv);
	}	/* if */

	ggiGADetach(vis);

	return rc;
}	/* ggiOvlDetach */

/* This should be included by exactly _one_ file in each extension library. */
#include <ggi/internal/ggilibinit.h>
