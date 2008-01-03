/* $Id: init.c,v 1.37 2006/02/04 22:21:06 soyt Exp $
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
#include <ggi/errors.h>
#include <ggi/internal/buf.h>
#include <ggi/internal/buf_debug.h>

#include <ggi/internal/gg_replace.h>	/* for snprintf() */


/* The libggibuf API */

static ggfunc_api_op_init ggibuf_init;
static ggfunc_api_op_exit ggibuf_exit;
static ggfunc_api_op_attach ggibuf_attach;
static ggfunc_api_op_detach ggibuf_detach;
/* static ggfunc_api_getenv ggibuf_getenv; */
static ggfunc_api_op_plug ggibuf_plug;
static ggfunc_api_op_unplug ggibuf_unplug;

static struct gg_api_ops ggibuf_ops = {
	ggibuf_init,
	ggibuf_exit,
	ggibuf_attach,
	ggibuf_detach,
	NULL, /* ggibuf_getenv, */
	ggibuf_plug,
	ggibuf_unplug
};

static struct gg_api ggibuf = GG_API_INIT("ggibuf", 1, 0, &ggibuf_ops);

struct gg_api *libggibuf = &ggibuf;

/* Static variables */

#ifdef HAVE_CONFFILE
static char      _bufconfstub[512] = BUFCONFDIR;
static char     *_bufconfdir       = _bufconfstub+BUFTAGLEN;
#else
extern const char const *_ggibufbuiltinconf[];
#endif

static struct gg_observer *observer;
static ggiGA_resource_list reqdummy = NULL;

#ifdef PIC
/* Dynamic version */
#define CONF_OFFSET (0)
#define CONF_SIZE (strlen(confdir) + 1 + strlen(BUFCONFFILE) + 1)
#define CONF_FORMAT "%s/%s"
#else /* PIC */
/* Static version, with a config stub to disable dynamic modules */
#define CONF_STUB ".set ignore-dynamic-modules\n.require "
#define CONF_OFFSAET (40)
#define CONF_SIZE (CONF_OFFSET + strlen(CONF_STUB) + \
                   strlen(confdir) + 1 + strlen(BUFCONFFILE) + 2)
#define CONF_FORMAT CONF_STUB "%s/%s\n"
#endif /* PIC */


/* 
 * Returns the directory where global config files are kept
 */

const char *ggiBufGetConfDir(void)
{
#ifdef HAVE_CONFFILE
#if defined(__WIN32__) && !defined(__CYGWIN__)
        /* On Win32 we allow overriding of the compiled in path. */
        const char *envdir = getenv("GGI_CONFDIR");
        if (envdir) return envdir;
#endif
        return _bufconfdir;
#else /* HAVE_CONFFILE */
        return NULL;
#endif /* HAVE_CONFFILE */
}


/* Dummy function which returns GGI_ENOFUNC 
   We use this to reset the function pointers */
static int dummyfunc(void)
{
	return GGI_ENOFUNC;
}	/* dummyfunc */


static struct buf_ops buf_noop = {
	(buffunc_strip *)dummyfunc,
	(buffunc_untie *)dummyfunc,
	(buffunc_clad *)dummyfunc,
	(buffunc_tie *)dummyfunc,
};


static int
_buf_reconfigure(struct buf_context *ctxt)
{
        int i;
        char api[GGI_MAX_APILEN], args[GGI_MAX_APILEN];
        struct gg_stem *stem;
        struct gg_plugin *self;

        DPRINT_CORE("_buf_reconfigure ctxt=%p\n", ctxt);

        stem = ctxt->plugin.stem;

        if (ctxt->plugin.module) {
                /* we already have an implementation */
                DPRINT("Closing current implementation: %s\n",
                        ctxt->plugin.module->name);
                ggClosePlugin(&ctxt->plugin);
        }

        for (i = 0; ggiGetAPI(stem, i, api, args) == 0; i++) {
                ggstrlcat(api, "-buf", sizeof(api));
                DPRINT_LIBS("Trying #%d: %s(%s)\n", i, api, args);

                self = ggPlugModule(libggibuf, stem, api, args, NULL);
                if (self) {
                        LIB_ASSERT(self == &ctxt->plugin, "plugin mismatch");
                        return GGI_OK;
                }
        }

        DPRINT_CORE("! _buf_reconfigure ctxt=%p FAILED!\n", ctxt);
        return GGI_ENOFUNC;
}

static int
_buf_setup_for_ggi_visual(struct buf_context *ctxt, struct ggi_visual *vis)
{
        DPRINT_CORE("_buf_setup_for_ggi_visual ctxt=%p vis=%p\n", ctxt, vis);
        LIB_ASSERT(ctxt != NULL, "NULL context\n");
        LIB_ASSERT(vis != NULL, "NULL visual\n");
        LIB_ASSERT(ctxt->vis == NULL, "buf context already bound to a visual\n")
;
        ctxt->vis = vis;
        return GGI_OK;
}


/* */
static int
ggibuf_attach(struct gg_api *api, struct gg_stem *stem)
{
        struct gg_api *_api;
        struct buf_context *ctxt;

        BUF_PRIV(stem) = ctxt = calloc(1, sizeof(*ctxt));
        if (!ctxt)
                return GGI_ENOMEM;

        /*
         * We are not really a plugin yet, until we are plugged to an
         * implementation.
         */

        ctxt->plugin.channel = ggNewChannel(ctxt, NULL);
        ctxt->plugin.stem = stem;
        ctxt->ops = &buf_noop;

        /*
         * XXX Should libgalloc not attaich ggi itself, but it
         * should just react on ggi attachment and mode changes.
         */
#if 0
        rc = ggiAttach(stem);
        if (rc < 0) {
                ggDelChannel(ctxt->plugin.channel);
                BUF_PRIV(stem) = NULL;
                free(ctxt);
                return rc;
        }
#endif

        _api = ggGetAPIByName("ggi");
        if (_api != NULL && STEM_HAS_API(stem, _api) &&
           GGI_VISUAL(stem) != NULL)
        {
                /*
                 * Libggi is already attached when libggibuf was attached.
                 * If the visual is already opened, we must (re)open the
                 * galloc implementation.
                 */
                DPRINT("GGI already attached and opened\n");
                /* XXX what if that fails? do we report it? */
                _buf_setup_for_ggi_visual(ctxt, GGI_VISUAL(stem));
                _buf_reconfigure(ctxt);
        }

        return GGI_OK;
}


static void
_buf_tear_down_ggi_visual(struct buf_context *ctxt, struct ggi_visual *vis)
{
        DPRINT_CORE("_buf_tear_down_ggi_visual ctxt=%p vis=%p\n", ctxt, vis);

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
ggibuf_detach(struct gg_api *api, struct gg_stem *stem)
{
        struct buf_context *ctxt;

        DPRINT_CORE("ggibuf_detach(%p, %p)\n", api, stem);

        ctxt = BUF_CONTEXT(stem);

        if (ctxt->vis)
                _buf_tear_down_ggi_visual(ctxt, ctxt->vis);

        free(ctxt);

        BUF_PRIV(stem) = NULL;
}


static int
_buf_observe_visual(void *arg, uint32_t msg, void *data)
{
        struct buf_context *ctxt;
        struct ggi_visual *vis;

        ctxt = arg;

        switch (msg) {
        case GGI_OBSERVE_VISUAL_OPENED:
                DPRINT("_buf_observe_visual: visual opened\n");
                vis = data;
                _buf_setup_for_ggi_visual(ctxt, vis);
                _buf_reconfigure(ctxt);
                break;

        case GGI_OBSERVE_VISUAL_CLOSED:
                DPRINT("_buf_observe_visual: visual closed %p\n", data);
                vis = data;
                _buf_tear_down_ggi_visual(ctxt, vis);
                break;

        case GGI_OBSERVE_VISUAL_APILIST:
                DPRINT("_buf_observe_visual: visual apilist change\n");
                _buf_reconfigure(ctxt);
                break;
        }
        return 0;
}


static int
_buf_observe_libggi(void *arg, uint32_t msg, void *data)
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
                DPRINT("_buf_observe_libggi: \"%s\" attached to stem %p\n",
                        apistem->api->name,
                        apistem->stem);
                if (STEM_HAS_API(apistem->stem, libggibuf)) {
                        _buf_setup_for_ggi_visual(
                                BUF_CONTEXT(apistem->stem),
                                GGI_VISUAL(apistem->stem));
                        _buf_reconfigure(BUF_CONTEXT(apistem->stem));
                }
                break;

        case GG_MESSAGE_API_DETACH:
                apistem = data;
                DPRINT("_buf_observe_libggi: \"%s\" detached from stem %p\n",
                        apistem->api->name,
                        apistem->stem);
                if (STEM_HAS_API(apistem->stem, libggibuf)) {
                        _buf_tear_down_ggi_visual(
                                BUF_CONTEXT(apistem->stem),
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
                if (STEM_HAS_API(vis->instance.stem, libggibuf))
                        _buf_observe_visual(
                                BUF_CONTEXT(vis->instance.stem),
                                msg, vis);
                break;
        }

        return GGI_OK;
}

static int
ggibuf_unplug(struct gg_api *api, struct gg_plugin *plugin)
{
        struct buf_context *ctxt;
        struct buf_module_context *module;

        DPRINT_CORE("ggibuf_unplug(%p)\n", plugin);

        LIB_ASSERT(plugin->module->klass == BUF_MODULE_CONTEXT, "bad module!");
        module = (struct buf_module_context *)plugin->module;

        ctxt = (struct buf_context *)plugin;

        if (ctxt->flags & BUF_CONTEXTFLAG_CLOSING) {
                DPRINT_CORE("! plugin is already being closed.\n");
                return GGI_EBUSY;
        }

        /* forbid further registration on this module */
        ctxt->flags |= BUF_CONTEXTFLAG_CLOSING;

        if (module->exit)
                module->exit(ctxt);

        ctxt->ops = &buf_noop;
        ctxt->plugin.module = NULL;

        return GGI_OK;
}


/* */
static int
ggibuf_plug(struct gg_api *api, struct gg_module *_module,
            struct gg_stem *stem, 
            const char *argstr,
            void *argptr,
            struct gg_instance **res)
{
        struct buf_module_context *module;
        struct buf_context *ctxt;
        int err;

        LIB_ASSERT(_module->klass = BUF_MODULE_CONTEXT, "already plugged!");
        module = (struct buf_module_context *)_module;

        ctxt = BUF_CONTEXT(stem);

        LIB_ASSERT(ctxt->plugin.module == NULL, "already plugged!");

        ctxt->plugin.module = _module;
        err = module->init(ctxt, _module->name, argstr, argptr);
        if (err < 0) {
                DPRINT_CORE("! init failed\n");
                ctxt->ops = &buf_noop;
                ctxt->plugin.module = NULL;
                return err;
        }
        *res = &ctxt->plugin;

        return GGI_OK;
}


void _ggibufInitBuiltins(void);
void _ggibufExitBuiltins(void);


/* Initialize the extension
 */
int ggiBufInit(void)
{
	return ggInitAPI(libggibuf);
}

static int
ggibuf_init(struct gg_api *api)
{
        int err;
        const char *str;
#ifdef HAVE_CONFFILE
        const char *confdir;
        char *conffile;
#endif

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

#ifdef HAVE_CONFFILE
        confdir = ggiBltGetConfDir();
        
        /* two extra bytes needed. One for the slash and one for the
         * terminator (\0)
         */
	conffile = malloc(CONF_SIZE);
	if (conffile == NULL) {
		fprintf(stderr,"LibBuf: unable to allocate memory for config filename.\n");
		err =GGI_ENOMEM;
		goto err0;
	}
#ifndef PIC
        snprintf(conffile, CONF_OFFSET, "string@%p", conffile + CONF_OFFSET);
#endif
        snprintf(conffile + CONF_OFFSET, CONF_SIZE - CONF_OFFSET,
                CONF_FORMAT, confdir, BUFCONFFILE);

        err = ggLoadConfig(conffile, &api->config);
        free(conffile);
        if (err != GGI_OK) {
		fprintf(stderr, "libggibuf: couldn't open %s\n",
			conffile);
		free(conffile);
		goto err0;
	}	/* if */
#else /* HAVE_CONFFILE */
        do {
                char arrayconf[40];
                snprintf(arrayconf, sizeof(arrayconf),
                        "array@%p", (const void *)_ggibufbuiltinconf);
                err = ggLoadConfig(arrayconf, &api->config);
                if (err != GGI_OK) {
                        fprintf(stderr, "Libggibuf: fatal error - "
                                        "could not load builtin config\n");
                        goto err1;
                }
        } while (0);
#endif /* HAVE_CONFFILE */

	ggiInit();
	observer = ggObserve(libggi->channel, _buf_observe_libggi, NULL);

	if (ggiGAInit() != GGI_OK) {
		DPRINT_CORE("Failure when initializing LibGAlloc\n");
		ggiBufExit();
		return GGI_EFATAL;
	}

	_ggibufInitBuiltins();

        return GGI_OK;

#ifndef HAVE_CONFFILE
err1:
        ggFreeConfig(api->config);      
        api->config = NULL;
#else
err0:
#endif
        return err;
}

/* Deinitialize the extension
 */
int ggiBufExit(void)
{
	return ggExitAPI(libggibuf);
}

/* Bring down interface */
static void
ggibuf_exit(struct gg_api *api)
{
	_ggibufExitBuiltins();

        ggDelObserver(observer);
        ggiExit();
        ggFreeConfig(api->config);

        ggiGAExit();
        api->config = NULL;
        return;
}


/* Attach the extension to a visual
 */
int ggiBufAttach(struct gg_stem *stem, ggiGA_resource_list *reqlist)
{
	int rc;

	DPRINT_CORE("ggiBufAttach(%p) called\n", stem);

	rc = ggAttach(libggibuf, stem);
	if (rc < 0) {
		DPRINT_CORE("ggAttach() failed with error %i\n", rc);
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
		memset(LIBGGI_BUFEXT(vis), 0, sizeof(bufpriv));
#endif
		BUF_CONTEXT(stem)->priv = NULL;

		/*-* Apply initial values */
		BUF_CONTEXT(stem)->is_clad = 0;
		BUF_CONTEXT(stem)->old_opdraw = NULL;
		BUF_CONTEXT(stem)->abuf = NULL;
		BUF_CONTEXT(stem)->zbuf = NULL;
		BUF_CONTEXT(stem)->getapi = GGI_VISUAL(stem)->opdisplay->getapi;
		BUF_CONTEXT(stem)->cfghand = NULL;
		BUF_CONTEXT(stem)->achannel = 0;
	
		if (reqlist == NULL) {
			BUF_CONTEXT(stem)->reqlist = &reqdummy;
		} else {
			BUF_CONTEXT(stem)->reqlist = reqlist;
		}	/* if */
	}	/* if */

	return rc;

err1:
        ggDetach(libggibuf, stem);
err0:
        return rc;
}	/* ggiBufAttach */


/* Detach the extension from a visual
 */
int ggiBufDetach(struct gg_stem *stem)
{
	int rc;
	void *priv;

	ggiGA_resource_list list = NULL;
	ggiGA_resource_handle current = NULL;
	ggiGA_resource_handle next = NULL;

	int type;

	priv = BUF_CONTEXT(stem)->priv;

	DPRINT("ggiBufDetach(%p) called\n", stem);

	rc = ggDetach(libggibuf, stem);
	if (rc != 0) return rc;

	rc = ggiGAGet(stem, &list);
	LIB_ASSERT(rc == GALLOC_OK, "ggiGAGet() failed");

	current = ggiGAGetFirst(list);
	while (current != NULL) {
		if (ggiGAGetVisual(current) != stem) {
			current = ggiGAGetNext(current);
			continue;
		}	/* if */

		next = ggiGAGetNext(current);
                
		/* Release all types of buffers here */
		type = (ggiGAGetType(current) & GA_RT_TYPE_MASK);
		if (type == GA_RT_BUFFER) {
			rc = ggiGARelease(stem, &list, &current);
			LIB_ASSERT(rc == GALLOC_OK, "ggiGARelease() failed");
		}	/* if */

		current = next;
	}	/* while */

	if (priv != NULL) {
		if (BUF_CONTEXT(stem)->old_opdraw != NULL) {
			if (BUF_CONTEXT(stem)->is_clad) {
				/* Restore the visual's drawing primitives. */
				memcpy(GGI_VISUAL(stem)->opdraw,
					BUF_CONTEXT(stem)->old_opdraw, 
				        sizeof(struct ggi_visual_opdraw));
			}	/* if */

			free(BUF_CONTEXT(stem)->old_opdraw);
		}	/* if */
		free(priv);
	}	/* if */

	ggiGADetach(stem);

	return rc;
}	/* ggiBufDetach */
