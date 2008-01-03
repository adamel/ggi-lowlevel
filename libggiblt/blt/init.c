/* $Id: init.c,v 1.25 2006/02/04 22:21:06 soyt Exp $
******************************************************************************

   Libggiblt: extension initialization.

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
#include <ggi/errors.h>
#include <ggi/internal/blt.h>
#include <ggi/internal/blt_debug.h>

#include <ggi/internal/gg_replace.h>	/* for snprintf() */


/* The libggiblt API */

static ggfunc_api_op_init ggiblt_init;
static ggfunc_api_op_exit ggiblt_exit;
static ggfunc_api_op_attach ggiblt_attach;
static ggfunc_api_op_detach ggiblt_detach;
/* static ggfunc_api_op_getenv ggiblt_getenv; */
static ggfunc_api_op_plug ggiblt_plug;
static ggfunc_api_op_unplug ggiblt_unplug;

static struct gg_api_ops ggiblt_ops = {
	ggiblt_init,
	ggiblt_exit,
	ggiblt_attach,
	ggiblt_detach,
	NULL, /* ggiblt_getenv, */
	ggiblt_plug,
	ggiblt_unplug
};

static struct gg_api ggiblt = GG_API_INIT("ggiblt", 1, 0, &ggiblt_ops);

struct gg_api * libggiblt = &ggiblt;

/* Static variables */

#ifdef HAVE_CONFFILE
static char _bltconfstub[512] = BLTCONFDIR;
static char *_bltconfdir = _bltconfstub + BLTTAGLEN;
#else
extern const char const *_ggibltbuiltinconf[];
#endif

static struct gg_observer *observer;
static ggiGA_resource_list reqdummy = NULL;

#ifdef PIC
/* Dynamic version */
#define CONF_OFFSET (0)
#define CONF_SIZE (strlen(confdir) + 1 + strlen(BLTCONFFILE) + 1)
#define CONF_FORMAT "%s/%s"
#else /* PIC */
/* Static version, with a config stub to disable dynamic modules */
#define CONF_STUB ".set ignore-dynamic-modules\n.require "
#define CONF_OFFSAET (40)
#define CONF_SIZE (CONF_OFFSET + strlen(CONF_STUB) + \
		   strlen(confdir) + 1 + strlen(BLTCONFFILE) + 2)
#define CONF_FORMAT CONF_STUB "%s/%s\n"
#endif /* PIC */

/*
 * Returns the directory where global config files are kept
 */

const char *ggiBltGetConfDir(void)
{
#ifdef HAVE_CONFFILE
#if defined(__WIN32__) && !defined(__CYGWIN__)
	/* On Win32 we allow overriding of the compiled in path. */
	const char *envdir = getenv("GGI_CONFDIR");
	if (envdir) return envdir;
#endif
	return _bltconfdir;
#else /* HAVE_CONFFILE */
	return NULL;
#endif /* HAVE_CONFFILE */
}


/* Dummy function which returns GGI_ENOFUNC
   We use this to reset the function pointers */
static int dummyfunc(void)
{
	return GGI_ENOFUNC;
}

static struct blt_ops blt_noop = {
	(bltfunc_tie *) dummyfunc,
	(bltfunc_untie *) dummyfunc,
};

static int
_blt_reconfigure(struct blt_context *ctxt)
{
	int i;
	char api[GGI_MAX_APILEN], args[GGI_MAX_APILEN];
	struct gg_stem *stem;
	struct gg_plugin *self;

	DPRINT_CORE("_blt_reconfigure ctxt=%p\n", ctxt);

	stem = ctxt->plugin.stem;

	if (ctxt->plugin.module) {
		/* we already have an implementation */
		DPRINT("Closing current implementation: %s\n",
			ctxt->plugin.module->name);
		ggClosePlugin(&ctxt->plugin);
	}

	for (i = 0; ggiGetAPI(stem, i, api, args) == 0; i++) {
		ggstrlcat(api, "-blt", sizeof(api));
		DPRINT_LIBS("Trying #%d: %s(%s)\n", i, api, args);

		self = ggPlugModule(libggiblt, stem, api, args, NULL);
		if (self) {
			LIB_ASSERT(self == &ctxt->plugin, "plugin mismatch");
			return GGI_OK;
		}
	}

	DPRINT_CORE("! _blt_reconfigure ctxt=%p FAILED!\n", ctxt);
	return GGI_ENOFUNC;
}

static int
_blt_setup_for_ggi_visual(struct blt_context *ctxt, struct ggi_visual *vis)
{
	DPRINT_CORE("_blt_setup_for_ggi_visual ctxt=%p vis=%p\n", ctxt, vis);
	LIB_ASSERT(ctxt != NULL, "NULL context\n");
	LIB_ASSERT(vis != NULL, "NULL visual\n");
	LIB_ASSERT(ctxt->vis == NULL, "blt context already bound to a visual\n");
	ctxt->vis = vis;
	return GGI_OK;
}


/* */
static int
ggiblt_attach(struct gg_api *api, struct gg_stem *stem)
{
	struct gg_api *_api;
	struct blt_context *ctxt;

	BLT_PRIV(stem) = ctxt = calloc(1, sizeof(*ctxt));
	if (!ctxt)
		return GGI_ENOMEM;

	/*
	 * We are not really a plugin yet, until we are plugged to an
	 * implementation.
	 */

	ctxt->plugin.channel = ggNewChannel(ctxt, NULL);
	ctxt->plugin.stem = stem;
	ctxt->ops = &blt_noop;

	/*
	 * XXX Should libgalloc not attaich ggi itself, but it
	 * should just react on ggi attachment and mode changes.
	 */
#if 0
	rc = ggiAttach(stem);
	if (rc < 0) {
		ggDelChannel(ctxt->plugin.channel);
		BLT_PRIV(stem) = NULL;
		free(ctxt);
		return rc;
	}
#endif

	_api = ggGetAPIByName("ggi");
	if (_api != NULL && STEM_HAS_API(stem, _api) &&
	   GGI_VISUAL(stem) != NULL)
	{
		/*
		 * Libggi is already attached when libggiblt was attached.
		 * If the visual is already opened, we must (re)open the
		 * galloc implementation.
		 */
		DPRINT("GGI already attached and opened\n");
		/* XXX what if that fails? do we report it? */
		_blt_setup_for_ggi_visual(ctxt, GGI_VISUAL(stem));
		_blt_reconfigure(ctxt);
	}

	return GGI_OK;
}


static void
_blt_tear_down_ggi_visual(struct blt_context *ctxt, struct ggi_visual *vis)
{
	DPRINT_CORE("_blt_tear_down_ggi_visual ctxt=%p vis=%p\n", ctxt, vis);

	LIB_ASSERT(ctxt != NULL, "NULL context\n");
	LIB_ASSERT(ctxt->vis == vis, "wrong visual\n");

	if (vis == NULL)
		return;

	if (ctxt->plugin.module)
		ggClosePlugin(&ctxt->plugin);

	ctxt->vis = NULL;
}


/* */
static void
ggiblt_detach(struct gg_api *api, struct gg_stem *stem)
{
	struct blt_context *ctxt;

	DPRINT_CORE("ggiblt_detach(%p, %p)\n", api, stem);

	ctxt = BLT_CONTEXT(stem);

	if (ctxt->vis)
		_blt_tear_down_ggi_visual(ctxt, ctxt->vis);

	free(ctxt);

	BLT_PRIV(stem) = NULL;
}

static int
_blt_observe_visual(void *arg, uint32_t msg, void *data)
{
        struct blt_context *ctxt;
        struct ggi_visual *vis;

        ctxt = arg;

        switch (msg) {
        case GGI_OBSERVE_VISUAL_OPENED:
                DPRINT("_blt_observe_visual: visual opened\n");
                vis = data;
                _blt_setup_for_ggi_visual(ctxt, vis);
                _blt_reconfigure(ctxt);
                break;

        case GGI_OBSERVE_VISUAL_CLOSED:
                DPRINT("_blt_observe_visual: visual closed %p\n", data);
                vis = data;
                _blt_tear_down_ggi_visual(ctxt, vis);
                break;

        case GGI_OBSERVE_VISUAL_APILIST:
                DPRINT("_blt_observe_visual: visual apilist change\n");
                _blt_reconfigure(ctxt);
                break;
        }
        return 0;
}


static int
_blt_observe_libggi(void *arg, uint32_t msg, void *data)
{
	struct gg_message_api_stem *apistem;
	struct ggi_visual *vis;

	switch (msg) {
	case GG_MESSAGE_API_ATTACH:
		apistem = data;
		/*
		 * apistem->api is necessarily libggi, since the observer
		 * was registered on libggi->channel
		 */
		DPRINT("_blt_observe_libggi: \"%s\" attached to stem %p\n",
			apistem->api->name,
			apistem->stem);
		if (STEM_HAS_API(apistem->stem, libggiblt)) {
			_blt_setup_for_ggi_visual(
				BLT_CONTEXT(apistem->stem),
				GGI_VISUAL(apistem->stem));
			_blt_reconfigure(BLT_CONTEXT(apistem->stem));
		}
		break;

	case GG_MESSAGE_API_DETACH:
		apistem = data;
		DPRINT("_blt_observe_libggi: \"%s\" detached from stem %p\n",
			apistem->api->name,
			apistem->stem);
		if (STEM_HAS_API(apistem->stem, libggiblt)) {
			_blt_tear_down_ggi_visual(
				BLT_CONTEXT(apistem->stem),
				GGI_VISUAL(apistem->stem));
		}
		break;

	case GG_MESSAGE_API_EXIT:
		/* We don't care because we must have been detached already */
		break;

	case GGI_OBSERVE_VISUAL_OPENED:
	case GGI_OBSERVE_VISUAL_CLOSED:
	case GGI_OBSERVE_VISUAL_APILIST:
		/*
		 * XXX Should these messages really be posted to this
		 * channel?  I think not; clarify this in libggi. For
		 * now, we do as if the observer was installed on the
		 * ggi attachment.
		 */
		vis = data;
		if (STEM_HAS_API(vis->instance.stem, libggiblt))
			_blt_observe_visual(
				BLT_CONTEXT(vis->instance.stem),
				msg, vis);
		break;
	}

	return GGI_OK;
}

static int
ggiblt_unplug(struct gg_api *api, struct gg_plugin *plugin)
{
        struct blt_context *ctxt;
        struct blt_module_context *module;

        DPRINT_CORE("ggiblt_unplug(%p)\n", plugin);

        LIB_ASSERT(plugin->module->klass == BLT_MODULE_CONTEXT, "bad module!");
        module = (struct blt_module_context *)plugin->module;

        ctxt = (struct blt_context *)plugin;

        if (ctxt->flags & BLT_CONTEXTFLAG_CLOSING) {
                DPRINT_CORE("! plugin is already being closed.\n");
                return GGI_EBUSY;
        }

        /* forbid further registration on this module */
        ctxt->flags |= BLT_CONTEXTFLAG_CLOSING;

        if (module->exit)
                module->exit(ctxt);

        ctxt->ops = &blt_noop;
        ctxt->plugin.module = NULL;

        return GGI_OK;
}


/* */
static int
ggiblt_plug(struct gg_api *api, struct gg_module *_module,
            struct gg_stem *stem, 
            const char *argstr,
            void *argptr,
            struct gg_instance **res)
{
	struct blt_module_context *module;
	struct blt_context *ctxt;
	int err;

	LIB_ASSERT(_module->klass = BLT_MODULE_CONTEXT, "already plugged!");
	module = (struct blt_module_context *)_module;

	ctxt = BLT_CONTEXT(stem);

	LIB_ASSERT(ctxt->plugin.module == NULL, "already plugged!");

	ctxt->plugin.module = _module;
	err = module->init(ctxt, _module->name, argstr, argptr);
	if (err < 0) {
		DPRINT_CORE("! init failed\n");
		ctxt->ops = &blt_noop;
		ctxt->plugin.module = NULL;
		return err;
	}
	*res = &ctxt->plugin;

	return GGI_OK;
}


void _ggibltInitBuiltins(void);
void _ggibltExitBuiltins(void);


/* Interface initialization */
static int
ggiblt_init(struct gg_api *api)
{
	int err;
	const char *str;
#ifdef HAVE_CONFFILE
	const char *confdir;
	char *conffile;
#endif

	str = getenv("BLT_DEBUGSYNC");
	if (str == NULL) str = getenv("BLT_DEBUGSYNC");
	if (str != NULL) {
		_bltDebug |= DEBUG_SYNC;
	}       /* if */

	str = getenv("BLT_DEBUG");
	if (str == NULL) str = getenv("BLT_DEBUG");
	if (str != NULL) {
		_bltDebug |= atoi(str) & DEBUG_ALL;
		DPRINT_CORE("%s Debugging=%d\n",
				DEBUG_ISSYNC ? "sync" : "async",
				_bltDebug);
	}       /* if */

#ifdef HAVE_CONFFILE
	confdir = ggiBltGetConfDir();
	
	/* two extra bytes needed. One for the slash and one for the
	 * terminator (\0)
	 */
	conffile = malloc(CONF_SIZE);
	if (!conffile) {
		fprintf(stderr, "Libggiblt: unable to allocate memory for config
 filename.\n");
		err = GGI_ENOMEM;
		goto err0;
	}
#ifndef PIC
	snprintf(conffile, CONF_OFFSET, "string@%p", conffile + CONF_OFFSET);
#endif
	snprintf(conffile + CONF_OFFSET, CONF_SIZE - CONF_OFFSET,
		CONF_FORMAT, confdir, BLTCONFFILE);

	err = ggLoadConfig(conffile, &api->config);
	free(conffile);
	if (err != GGI_OK) {
		fprintf(stderr,"Libggiblt: couldn't open %s.\n",
			conffile);
		goto err0;
	}
#else /* HAVE_CONFFILE */
	do {
		char arrayconf[40];
		snprintf(arrayconf, sizeof(arrayconf),
			"array@%p", (const void *)_ggibltbuiltinconf);
		err = ggLoadConfig(arrayconf, &api->config);
		if (err != GGI_OK) {
			fprintf(stderr, "Libggiblt: fatal error - "
					"could not load builtin config\n");
			goto err1;
		}
	} while (0);
#endif /* HAVE_CONFFILE */

	ggiInit();
	observer = ggObserve(libggi->channel, _blt_observe_libggi, NULL);

	_ggibltInitBuiltins();

	return GGI_OK;

#ifndef HAVE_CONFFILE
err1:
	ggFreeConfig(api->config);      
	api->config = NULL;
#else
err0:
#endif
	return err;
}	/* ggiblt_init */



/* Initialize the extension
 */
int ggiBltInit(void)
{
	return ggInitAPI(libggiblt);
}	/* ggiBltInit */

/* Bring down interface */
static void
ggiblt_exit(struct gg_api *api)
{
	_ggibltExitBuiltins();

	ggDelObserver(observer);
	ggiExit();
	ggFreeConfig(api->config);

	ggiGAExit();
	api->config = NULL;
	return;
}

/* Deinitialize the extension
 */
int ggiBltExit(void)
{
	return ggExitAPI(libggiblt);
}


/* Attach the extension to a visual
 */
int ggiBltAttach(struct gg_stem *stem, ggiGA_resource_list *reqlist)
{
	int rc;

	DPRINT("libggiblt: ggiBltAttach(%p) called\n", stem);

	rc = ggAttach(libggiblt, stem);
	if (rc < 0) {
		DPRINT("ggAttach() failed with error %i!\n", rc);
		goto err0;
	}	/* if */

	if (rc == 0) {
		rc = ggiGAAttach(stem);
		if (rc < 0) {
			goto err1;
		}	/* if */
		rc = 0;

		/* We are actually creating the primary instance. */
#if 0
		memset(LIBGGI_BLTEXT(vis), 0, sizeof(bltpriv));
#endif
		BLT_CONTEXT(stem)->priv = NULL;
		if (reqlist == NULL) {
			BLT_CONTEXT(stem)->reqlist = &reqdummy;
		} else {
			BLT_CONTEXT(stem)->reqlist = reqlist;
		}	/* if */

	}	/* if */

	return rc;

err1:
	ggDetach(libggiblt, stem);
err0:
	return rc;
}	/* ggiBltAttach */


/* Detach the extension from a visual
 */
int ggiBltDetach(struct gg_stem *stem)
{
	int rc;
	void *priv;
	priv = BLT_CONTEXT(stem)->priv;

	DPRINT("ggiBltDetach(%p) called\n", stem);

	rc = ggDetach(libggiblt, stem);
	if (rc != 0) return rc;	

	if (priv != NULL) {
		free(priv);
	}	/* if */

	ggiGADetach(stem);

	return rc;
}	/* ggiBltDetach */
