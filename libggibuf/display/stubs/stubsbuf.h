/* $Id: pixel.c,v 1.3 2001/10/06 04:26:39 skids Exp $
******************************************************************************

   LibBuf implementation for "stubs" target -- header.

   
  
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

#include "config.h"
#include <ggi/internal/buf.h>
#include <ggi/internal/buf_debug.h>


/*-* Function prototypes */

Buffunc_ggiBuf_tie	BUF_Stubs_ggiBuf_tie;
Buffunc_ggiBuf_untie	BUF_Stubs_ggiBuf_untie;
Buffunc_ggiBufStrip	BUF_Stubs_ggiBufStrip;
Buffunc_ggiBuf_clad	BUF_Stubs_ggiBuf_clad;

ggifunc_getapi		BUF_Stubs_getapi;


/*-* Structure holding private data. */

