/*
******************************************************************************

   Libbuf implementation for "stubs" target -- API functions.

   
  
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
#include "stubsbuf.h"


/* _All_ non-local (ie not declared 'static') functions and variables _must_
   be prefixed with the extension name, and for sublibs also with a unique
   sublib identifier. This is to keep the namespace clean on systems where
   all symbols are exported by default.
*/

/*-* API Implementation */

int BUF_Stubs_ggiBufTie(ggi_visual *vis, 
			ggiGA_resource_handle handle, ggiBuf_t *res) {
	printf("Function BUF_Stubs_ggiBufTie(ggi_visual *vis, handle, ggiBuf_t *res) called.\n");
	return(0);
}


int BUF_Stubs_ggiBuf_untie(ggi_visual *vis, ggiBuf_t *buf) {
	printf("Function BUF_Stubs_ggiBuf_untie(ggi_visual *vis, ggiBuf_t *buf) called.\n");
	return(0);
}


int BUF_Stubs_ggiBufStrip(ggi_visual *vis) {
	printf("Function BUF_Stubs_ggiBufStrip(ggi_visual *vis) called.\n");
	return(0);
}


int BUF_Stubs_ggiBuf_clad(ggi_visual *vis, int flags, int numbufs, ggiBuf_t *bufs, ggiBuf_t *res) {

  int err, idx, have_z, have_a;

  /* Normally we would check the flags, but we are only implementing the
     main framebuffer for proof-of-concept */

  /* kill off the vanilla GGI primitives (we'd save them but I'm in a hurry) 
    and put the braindead stubs in. */
  err = _ggiOpenDL(vis, "generic-stubs", NULL, NULL);
  if (err) {
    fprintf(stderr,"display-memory: Can't open generic-stubs");
    return GGI_EFATAL;
  } else {
    GGIDPRINT_LIBS("Success in loading generic stubs\n");
  }
  have_a = have_z = 0;
  for (idx = 0; idx < numbufs; idx++) {
    if (bufs[idx]->type == GA_RT_BUFFER_ZBUFFER) {
      have_z++;
      LIBGGI_BUFEXT(vis)->zbuf = bufs[idx];
    }
    if (bufs[idx]->type == GA_RT_BUFFER_ABUFFER) have_a++;
  }
  if (have_a && have_z) {
    return GGI_EFATAL;
  }
  else if (have_z) {
    /* Normally we'd construct a string from bitdepth. */
    err = _ggiOpenDL(vis, "linear-16-z8", NULL, NULL);
    if (err) {
      fprintf(stderr,"display-memory: Can't open linear-1-z8");
      return GGI_EFATAL;
    } else {
      GGIDPRINT_LIBS("Success in loading rgba-z\n");
    }
  }

  else { return GGI_EFATAL; }
  

	return(0);
}



