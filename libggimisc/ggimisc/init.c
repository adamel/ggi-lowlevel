/* $Id: init.c,v 1.22 2007/04/03 09:19:51 pekberg Exp $
******************************************************************************

   LibGGIMisc extension API header file.

   Copyright (c) 2001 Brian S. Julin		bri@calyx.com
   Copyright (c) 1998 Andreas Beck              becka@ggi-project.org
   Copyright (c) 1997 Uwe Maurer                uwe_maurer@t-online.de
   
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

#include <stdio.h>
#include <string.h>

#include "config.h"
#include <ggi/gg.h> /* We use LibGG to manage config files */
#include <ggi/internal/misc.h>
#include <ggi/internal/misc_debug.h>
#include <ggi/internal/gg_replace.h>	/* for snprintf() */


/* The libggimisc API */

static ggfunc_api_op_init ggimisc_init;
static ggfunc_api_op_exit ggimisc_exit;
static ggfunc_api_op_attach ggimisc_attach;
static ggfunc_api_op_detach ggimisc_detach;
/* static ggfunc_api_op_getenv ggimisc_getenv; */
static ggfunc_api_op_plug ggimisc_plug;
static ggfunc_api_op_unplug ggimisc_unplug;

static struct gg_api_ops ggimisc_ops = {
	ggimisc_init,
	ggimisc_exit,
	ggimisc_attach,
	ggimisc_detach,
	NULL, /* ggimisc_getenv, */
	ggimisc_plug,
	ggimisc_unplug
};

static struct gg_api ggimisc = GG_API_INIT("ggimisc", 1, 0, &ggimisc_ops);

struct gg_api *libggimisc = &ggimisc;

/* Static variables 
 */
#ifdef HAVE_CONFFILE
static char      _ggiMiscconfstub[512] = GGIMISCCONFDIR;
static char     *_ggiMiscconfdir       = _ggiMiscconfstub+GGIMISCTAGLEN;
#else
extern const char const *_ggimisc_builtinconf[];
#endif

static struct gg_observer *observer;

#define SUBLIB_PREFIX   "GGIMISCdl_"


#ifdef PIC
/* Dynamic version */
#define CONF_OFFSET (0)
#define CONF_SIZE (strlen(confdir) + 1 + strlen(GGIMISCCONFFILE) + 1)
#define CONF_FORMAT "%s/%s"
#else /* PIC */
/* Static version, with a config stub to disable dynamic modules */
#define CONF_STUB ".set ignore-dynamic-modules\n.require "
#define CONF_OFFSET (40)
#define CONF_SIZE (CONF_OFFSET + strlen(CONF_STUB) + \
                   strlen(confdir) + 1 + strlen(GGIMISCCONFFILE) + 2)
#define CONF_FORMAT CONF_STUB "%s/%s\n"
#endif /* PIC */


/* 
 * Returns the directory where global config files are kept
 */

const char *ggiMiscGetConfDir(void)
{
#ifdef HAVE_CONFFILE
#if defined(__WIN32__) && !defined(__CYGWIN__)
	/* On Win32 we allow overriding of the compiled in path. */
	const char *envdir = getenv("GGI_CONFDIR");
	if (envdir) return envdir;
#endif
	return _ggiMiscconfdir;
#else /* HAVE_CONFFILE */
	return NULL;
#endif /* HAVE_CONFFILE */
}


/* Dummy function which returns -1
   We use this to reset the function pointers */
static int dummyfunc(void)
{
	return GGI_ENOFUNC;
}	/* dummyfunc */


static struct misc_context_ops misc_noop = {
	(miscfunc_waitraypos *) dummyfunc,
	(miscfunc_getraypos *) dummyfunc,
	(miscfunc_setsplitline *) dummyfunc,
};


#if 0
/* This function is called by LibGGI when the API-list changes */
static int changed(ggi_visual_t vis, int whatchanged)
{
	DPRINT("changed(%p, 0x%x) of LibGGIMisc called\n",
	       vis, whatchanged);

	switch (whatchanged) {
	case GGI_CHG_APILIST: {
		int i;
		ggi_dlhandle *lib;
		char api[GGI_MAX_APILEN], args[GGI_MAX_APILEN];

		clearfuncs(LIBGGI_GGIMISCEXT(vis));

		for(i=0; ggiGetAPI(vis, i, api, args) == 0; i++) {
			ggstrlcat(api,"-ggimisc", sizeof(api));
			DPRINT_LIBS("Trying #%d: %s(%s)\n", i, api, args);

			lib = ggiExtensionLoadDL(vis, _ggiMiscConfigHandle,
					api, args, NULL, SUBLIB_PREFIX);
			if (lib != NULL) break;
		}	/* for */
		}
		break;
	}	/* switch */

	return 0;
}	/* changed */
#endif

static int reopen(struct misc_context *ctxt)
{
	int i;
	char api[GGI_MAX_APILEN], args[GGI_MAX_APILEN];
	struct gg_stem *stem;
	struct gg_plugin *self;

	stem = ctxt->plugin.stem;

        if (ctxt->plugin.module) {
                /* we already have an implementation */
                ggClosePlugin(&ctxt->plugin);
        }
        
        for(i=0; ggiGetAPI(stem, i, api, args)==0; i++) {
                ggstrlcat(api, "-ggimisc", sizeof(api));
                DPRINT_LIBS("Trying #%d: %s(%s)\n", i, api, args);
                
                self = ggPlugModule(libggimisc, stem, api, args, NULL);
                if(self) {
                        LIB_ASSERT(self == &ctxt->plugin, "plugin mismatch");
                        break;
                }
        }
        /* couldn't find a working implementation */
        return GGI_ENOFUNC;
}


static void
_misc_attach_finalize(struct gg_stem *stem)
{
        struct misc_context *ctxt = MISC_CONTEXT(stem);

        DPRINT_CORE("attach_finalize %p\n", stem);

        ctxt->vis = GGI_VISUAL(stem);

        reopen(ctxt);
}


static int
ggimisc_attach(struct gg_api *api, struct gg_stem *stem)
{
        struct ggi_visual *vis;
        struct misc_context *ctxt;
        int rc;

        MISC_PRIV(stem) = ctxt = calloc(1, sizeof(*ctxt));
        if (!ctxt)
                return GGI_ENOMEM;

        /*
         * We are not really a plugin yet, until we are plugged to an
         * implementation.
         */

        ctxt->plugin.channel = ggNewChannel(ctxt, NULL);
        ctxt->plugin.stem = stem;
        ctxt->ops = &misc_noop;

        /*
         * XXX is it necessary?  do we really want to depend on ggi
         * now?  We could just observe and react to ggi
         * addition/deletion.
         */
        rc = ggiAttach(stem);
        if (rc < 0) {
                ggDelChannel(ctxt->plugin.channel);
                MISC_PRIV(stem) = NULL;
                free(ctxt);
                return rc;
        }

        vis = GGI_VISUAL(stem);

        if (!vis) {
                /* defer until visual is opened */
                return 0;
        }

        _misc_attach_finalize(stem);

        return 0;
}


static void
_misc_detach_prepare(struct gg_stem *stem)
{
        struct ggi_visual *vis;
        struct misc_context *ctxt;

        DPRINT_CORE("_misc_detach_prepare %p\n", stem);

        vis = GGI_VISUAL(stem);
        ctxt = MISC_CONTEXT(stem);

        if (!vis)
                return;

        if (!ctxt)
                return;

        if (ctxt->plugin.module) {
                ggClosePlugin(&ctxt->plugin);
        }
}


static void
ggimisc_detach(struct gg_api *api, struct gg_stem *stem)
{
        struct misc_context *ctxt;

        DPRINT_CORE("ggimisc_detach(%p, %p)\nA", api, stem);

        ctxt = MISC_CONTEXT(stem);
        _misc_detach_prepare(stem);

        free(ctxt);

        MISC_PRIV(stem) = NULL;
        ggiDetach(stem);
}


static int
observe_visuals(void *arg, uint32_t flag, void *data)
{
        struct gg_message_api_stem *msg;
        struct ggi_visual *vis;

        switch (flag) {
        case GG_MESSAGE_API_ATTACH:
                msg = data;
                /*
                 * msg->api is necessarily libggi, since the observer
                 * was registered on libggi->channel
                 */
                DPRINT("API \"%s\" attached to stem %p\n",
                        msg->api->name, msg->stem);
                if (STEM_HAS_API(msg->stem, libggimisc)) {
                        _misc_attach_finalize(msg->stem);
                }
                break;

        case GG_MESSAGE_API_DETACH:
                msg = data;
                DPRINT("API \"%s\" detached from stem %p\n",
                        msg->api->name, msg->stem);
                if (STEM_HAS_API(msg->stem, libggimisc)) {
                        _misc_detach_prepare(msg->stem);
                }
                break;

        case GG_MESSAGE_API_EXIT:
                /* We don't care because we must have been detach already */
                break;

                /*
                 * Should these messgages really be posted to this channel?
                 * XXX clarify this in libggi.
                 */

        case GGI_OBSERVE_VISUAL_OPENED:
                DPRINT("visual opened\n");
                vis = data;
                if (STEM_HAS_API(vis->instance.stem, libggimisc)) {
                        _misc_attach_finalize(vis->instance.stem);
                }
                break;

        case GGI_OBSERVE_VISUAL_CLOSED:
                DPRINT("visual closed\n");
                vis = data;
                if (STEM_HAS_API(vis->instance.stem, libggimisc)) {
                        _misc_detach_prepare(vis->instance.stem);
                }
                break;

        case GGI_OBSERVE_VISUAL_APILIST:
                DPRINT("visual apilist change\n");
                vis = data;
                if (STEM_HAS_API(vis->instance.stem, libggimisc)) {
                        reopen(MISC_CONTEXT(vis->instance.stem));
                }
                break;
        }

        return 0;
}


static int
ggimisc_unplug(struct gg_api *api, struct gg_plugin *plugin)
{
        struct misc_context *ctxt;
        struct misc_module_context *module;

        DPRINT_CORE("ggimisc_unplug(%p)\n", plugin);

        LIB_ASSERT(plugin->module->class == MISC_MODULE_CONTEXT, "bad module!");
        module = (struct misc_module_context *)plugin->module;

        ctxt = (struct misc_context *)plugin;

        if (ctxt->flags & MISC_CONTEXTFLAG_CLOSING) {
                DPRINT_CORE("! plugin is already being closed.\n");
                return GGI_EBUSY;
        }

        /* forbid further registration on this module */
        ctxt->flags |= MISC_CONTEXTFLAG_CLOSING;

        if (module->exit)
                module->exit(ctxt);
        ctxt->ops = &misc_noop;
        ctxt->plugin.module = NULL;

        return GGI_OK;
}


static int
ggimisc_plug(struct gg_api *api, struct gg_module *_module,
                struct gg_stem *stem,
                const char *argstr,
                void *argptr,
                struct gg_instance **res)
{
        struct misc_module_context *module;
        struct misc_context *ctxt;
        int err;

        LIB_ASSERT(_module->class == MISC_MODULE_CONTEXT, "already plugged!");
        module = (struct misc_module_context *)_module;

        ctxt = MISC_CONTEXT(stem);

        LIB_ASSERT(ctxt->plugin.module == NULL, "already plugged!");

        ctxt->plugin.module = _module;
        err = module->init(ctxt, _module->name, argstr, argptr);
        if (err < 0) {
                DPRINT_CORE("! init failed\n");
                ctxt->ops = &misc_noop;
                ctxt->plugin.module = NULL;
                return err;
        }
        *res = &ctxt->plugin;

        return GGI_OK;
}


void _ggimiscInitBuiltins(void);
void _ggimiscExitBuiltins(void);


/* Initialize the extension
 */
int ggiMiscInit(void)
{
	return ggInitAPI(libggimisc);
}

static int
ggimisc_init(struct gg_api *api)
{
	int err;
	const char *str;
#ifdef HAVE_CONFFILE
	const char *confdir;
	char *conffile;
#endif

	str = getenv("MISC_DEBUGSYNC");
	if (str != NULL) {
		_miscDebug |= DEBUG_SYNC;
	}

	str = getenv("MISC_DEBUG");
	if (str != NULL) {
		_miscDebug |= atoi(str) & DEBUG_ALL;
		DPRINT_CORE("%s Debugging=%d\n",
				DEBUG_ISSYNC ? "sync" : "async",
				_miscDebug);
	}

#ifdef HAVE_CONFFILE
        confdir = ggiMiscGetConfDir();
        /* two extra bytes needed. One for the slash and one for the
         * terminator (\0)
         */
        conffile = malloc(CONF_SIZE);
        if (!conffile) {
                fprintf(stderr, "LibGGIMISC: unable to allocate memory for config filename.\n");
                err = GGI_ENOMEM;
                goto err0;
        }
#ifndef PIC
        snprintf(conffile, CONF_OFFSET, "string@%p", conffile + CONF_OFFSET);
#endif
        snprintf(conffile + CONF_OFFSET, CONF_SIZE - CONF_OFFSET,
                CONF_FORMAT, confdir, GGIMISCCONFFILE);

        err = ggLoadConfig(conffile, &api->config);
        free(conffile);
        if (err != GGI_OK) {
                fprintf(stderr,"LibGGIMISC: couldn't open %s\n",
                        conffile);
		goto err0;
	}
#else /* HAVE_CONFFILE */
        do {
                char arrayconf[40];
                snprintf(arrayconf, sizeof(arrayconf),
                        "array@%p", (const void *)_ggimiscbuiltinconf);
                err = ggLoadConfig(arrayconf, &api->config);
                if (err != GGI_OK) {
                        fprintf(stderr, "LibGGIMISC: fatal error - "
                                "could not load builtin config\n");
                        goto err1;
                }
        } while (0);
#endif /* HAVE_CONFFILE */

        ggiInit();
        observer = ggObserve(libggi->channel, observe_visuals, NULL);

        _ggimiscInitBuiltins();

        return GGI_OK;

#ifndef HAVE_CONFFILE
err1:
        ggFreeConfig(api->config);
        api->config = NULL;
#else
err0:
#endif
        return err;
}       /* ggiMiscInit */


/* Deinitialize the extension
 */
int ggiMiscExit(void)
{
	return ggExitAPI(libggimisc);
}

static void
ggimisc_exit(struct gg_api *api)
{
	_ggimiscExitBuiltins();
	
	ggDelObserver(observer);
	ggiExit();
	ggFreeConfig(api->config);
	api->config = NULL;

	return;
}	/* ggiMiscExit */


/* Attach the extension to a visual
 */
int ggiMiscAttach(struct gg_stem *stem)
{
	return ggAttach(libggimisc, stem);
}


/* Detach the extension from a visual
 */
int ggiMiscDetach(struct gg_stem *stem)
{
	return ggDetach(libggimisc, stem);
}	/* ggiMiscDetach */
