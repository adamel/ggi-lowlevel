/*
******************************************************************************

   LibBuf extension API header file.

   Copyright (c) Wed Aug 29 2001 by: 
	Brian S. Julin		bri@tull.umassp.edu

  
   
This software may be redistributed under the terms of the GNU Library
(a.k.a. "Lesser") Public License -- see the file COPYING in the parent 
directory of the source code.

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

#include <ggi/internal/buf.h>

#include <ggi/gg.h> /* We use LibGG to manage config files */


/* Static variables 
 */
static int 	 _BufLibIsUp       = 0;
static void	*_BufConfigHandle  = NULL;
static char      _Bufconfstub[512] = BUFCONFFILE;
static char     *_Bufconffile      = _Bufconfstub+BUFTAGLEN;

/* Extension ID. Defaulting to -1 should make segfault on abuse more likely...
   This is exported so that sublibs can use it.
 */
EXPORTVAR ggi_extid _BufID = -1;


/* Dummy function which returns -1
   We use this to reset the function pointers */
static int dummyfunc(void)
{
	printf("LibBuf: dummyfunc() of LibBuf called\n");

	return -1;
}

/*-* Reset all function pointers to dummyfunc */
static void clearfuncs(Bufpriv *priv)
{
	priv->strip  = (void *) dummyfunc;
	priv->_untie = (void *) dummyfunc;
	priv->_clad  = (void *) dummyfunc;
	priv->tie    = (void *) dummyfunc;
}


/* This function is called by LibGGI when the API-list changes */
static int changed(ggi_visual_t vis, int whatchanged)
{
	printf("LibBuf: changed(%p, 0x%x) of LibBuf called\n",
	       vis, whatchanged);

	switch (whatchanged) {
	case GGI_CHG_APILIST: {
		int i;
		const char *fname;
		ggi_dlhandle *lib;
		char api[GGI_MAX_APILEN], args[GGI_MAX_APILEN];

		clearfuncs(LIBGGI_BUFEXT(vis));

		for(i=0; ggiGetAPI(vis, i, api, args) == 0; i++) {
			strcat(api,"-buf");
			fname = ggMatchConfig(_BufConfigHandle, api, NULL);
			if (fname == NULL) {
				/* No special implementation for this sublib */
				continue;
			}
			lib = ggiExtensionLoadDL(vis, fname, args, NULL, 
						 "BUFdl_");
		}
	}
	break;
	}
                                
	return 0;
}


/* Initialize the extension
 */
int ggiBufInit(void)
{
	int err;

	_BufLibIsUp++;
	if (_BufLibIsUp > 1) return 0; /* Initialize only at first call. */

	err = ggLoadConfig(_Bufconffile, &_BufConfigHandle);
	if (err != GGI_OK) {
		fprintf(stderr,"LibBuf: couldn't open %s\n",
			_Bufconffile);
		_BufLibIsUp--;
		return err;
	}

	_BufID = ggiExtensionRegister("BUF", sizeof(Bufpriv), changed);

	if (_BufID < 0) {
		fprintf(stderr,
			"LibBuf: failed to register as extension.\n");
		_BufLibIsUp--;
		ggFreeConfig(_BufConfigHandle);
		return _BufID;
	}

	return 0;
}


/* Deinitialize the extension
 */
int ggiBufExit(void)
{
	int rc;
    
	if (!_BufLibIsUp) return -1;

	if (_BufLibIsUp > 1) {
		/* Exit only at last call */
		_BufLibIsUp--;
		return 0;
	}
	
	rc = ggiExtensionUnregister(_BufID);
	ggFreeConfig(_BufConfigHandle);

	_BufLibIsUp = 0;

	return rc;
}


/* Attach the extension to a visual
 */
int ggiBufAttach(ggi_visual_t vis)
{
	int rc;

	printf("LibBuf: BufAttach(%p) called\n", vis);

	rc = ggiExtensionAttach(vis, _BufID);
	if (rc == 0) {
		/* We are actually creating the primary instance. */
		memset(LIBGGI_BUFEXT(vis), 0, sizeof(Bufpriv));

		/*-* Apply initial values */
		LIBGGI_BUFEXT(vis)->is_clad = 0;
		LIBGGI_BUFEXT(vis)->old_opdraw = NULL;
		LIBGGI_BUFEXT(vis)->abuf = NULL;
		LIBGGI_BUFEXT(vis)->zbuf = NULL;

		/* Now fake an "API change" so the right libs get loaded */
		changed(vis, GGI_CHG_APILIST);
	}

	return rc;
}


/* Detach the extension from a visual
 */
int ggiBufDetach(ggi_visual_t vis)
{
	Bufpriv *priv;
	
	priv = LIBGGI_BUFEXT(vis);
	if (priv->old_opdraw != NULL) {
		if (priv->is_clad)
		/* Restore the visual's drawing primitives. */
			memcpy(vis->opdraw, priv->old_opdraw, 
			       sizeof(struct ggi_visual_opdraw));
		free(priv->old_opdraw);
	}
	return ggiExtensionDetach(vis, _BufID);
}	/* ggiBufDetach */

/* This should be included by exactly _one_ file in each extension library. */
#include <ggi/internal/ggilibinit.h>

