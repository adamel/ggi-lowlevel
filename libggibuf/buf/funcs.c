
#include <ggi/internal/buf.h>

int ggiBufAdd(ggi_visual_t vis,
              enum ggiGA_resource_type subtype,
              struct ggiGA_resource_props *props,
              ggiGA_resource_handle tothis,
              ggiGA_resource_list *reqlist,
              ggiGA_resource_handle *handle)
{
  /* LibGAlloc related code */
  return 0;
}

int ggiBufAddRaw(ggi_visual_t vis, enum ggiGA_storage_type sneed,
		 ggi_graphtype gt, int sign, size_t size,
		 ggiGA_resource_handle tothis,
		 ggiGA_resource_list *reqlist,
		 ggiGA_resource_handle *handle)
{
  /* LibGAlloc related code */
  return 0;
}

int ggiBufAddZ(ggi_visual_t vis,
               enum ggiGA_storage_type sneed,
               int depth, int sign,
               ggiGA_resource_handle tothis,
               ggiGA_resource_list *reqlist,
               ggiGA_resource_handle *handle)
{
  /* LibGAlloc related code */
  return 0;
}

int ggiBufAddAlpha(ggi_visual_t vis,
                   enum ggiGA_storage_type sneed,
                   int depth, int sign,
                   ggiGA_resource_handle tothis,
                   ggiGA_resource_list *reqlist,
                   ggiGA_resource_handle *handle)
{
  /* LibGAlloc related code */
  return 0;
}       /* ggiBufAddAlpha */


int ggiBufAddSwatch(ggi_visual_t vis,
                    enum ggiGA_storage_type sneed,
                    size_t numpixels,
                    ggiGA_resource_handle tothis,
                    ggiGA_resource_list *reqlist,
                    ggiGA_resource_handle *handle)
{
  /* LibGAlloc related code */
  return 0;
}   

/* Allocate a Z channel for a running resource.  If "forthis" is NULL, then
 * it is treated as though "forthis" == vis. (This allows us to get rid of
 * the void * we were thinking of using.)
 */
ggiBuf_t ggiBufCreateZ(ggi_visual_t vis, ggiBuf_t forthis,
		       enum ggiGA_storage_type stype,
		       int depth, int sign)
{
  ggiBuf_t result;

  fprintf(stderr, "CreateZ called\n");
  /* LibGAlloc related code */
  /* Here we are punting to get something up and running for the stubs, 
     instead of using LibGAlloc.  This is only implemented for the visual, 
     not for compound ggiBuf_t's, and since we are using stubs we are 
     emulating the Z buffer in ram */
  if (forthis == NULL) {
    fprintf(stderr, "Creating Z\n");
    result = calloc(1, sizeof(struct ggiBuf));
    result->vis = vis;
    result->w = LIBGGI_VIRTX(vis);
    result->h = LIBGGI_VIRTY(vis);
    result->stride = LIBGGI_VIRTX(vis);
    result->read = 
      calloc(LIBGGI_VIRTX(vis) * LIBGGI_VIRTY(vis), (depth + 7) / 8);
    result->write = result->read;
    if (sign > 0) {
      result->fg_val = 1 << (depth - 2);
      result->bg_val = 0;
    }
    else {
      result->fg_val = 0;
      result->bg_val = 0 - (1 << (depth - 2));
    }
    result->type = GA_RT_BUFFER_ZBUFFER;
    result->depth = depth;
    fprintf(stderr, "point a depth = %d\n", depth);
    return result;
  }

  return NULL;
}

/* Same for alpha */
ggiBuf_t ggiBufCreateAlpha(ggi_visual_t vis, ggiBuf_t forthis,
			   enum ggiGA_storage_type stype,
			   int depth, int sign)
{
  ggiBuf_t result;
  /* LibGAlloc related code */
  /* Here we are punting to get something up and running for the stubs, 
     instead of using LibGAlloc.  This is only implemented for the visual, 
     not for compound ggiBuf_t's, and since we are using stubs we are 
     emulating the Z buffer in ram */
  if (forthis == NULL) {
    result = calloc(1, sizeof(struct ggiBuf));
    result->vis = vis;
    result->read = 
      calloc(LIBGGI_VIRTX(vis) * LIBGGI_VIRTY(vis), (depth + 7) / 8);
    result->write = result->read;
    result->type = GA_RT_BUFFER_ABUFFER;
    return result;
  }
  return NULL;

}

/* Same for swatch */
ggiBuf_t ggiBufCreateSwatch(ggi_visual_t vis, ggiBuf_t forthis,
			    enum ggiGA_storage_type stype,
			    size_t numpixels)
{
  /* LibGAlloc related code */
  return NULL;
}

int ggiBufClad(ggiBuf_t buf, int numbufs, ggiBuf_t *bufs, ggiBuf_t *res) {
  return ggiBuf_clad(buf->vis, 0, numbufs, bufs, res);
}

int ggiBufCladVis(ggi_visual_t vis, int numbufs, ggiBuf_t *bufs) {
  return ggiBuf_clad(vis, 1 /* overload the visual */, numbufs, bufs, NULL);
}

ggiGA_resource_handle ggiBufGetHandle(ggiBuf_t buf)
{
  if (buf == NULL) return NULL;

  return buf->res_handle;
}       /* ggiBufGetHandle */

int ggiBufSetGCForeground(ggiBuf_t buf, ggi_bufval val)
{
  if (buf == NULL) return GGI_EARGINVAL;

  buf->fg_val = val;
  return 0;
}       /* ggiBufSetGCForeground */

int ggiBufSetGCBackground(ggiBuf_t buf, ggi_bufval val)
{
  if (buf == NULL) return GGI_EARGINVAL;

  buf->bg_val = val;
  return 0;
}       /* ggiBufSetGCBackground */

int ggiBufGetGCForeground(ggiBuf_t buf, ggi_bufval *val)
{
  if (buf == NULL) return GGI_EARGINVAL;

  val[0] = buf->fg_val;
  return 0;
}       /* ggiBufGetGCForeground */

int ggiBufGetGCBackground(ggiBuf_t buf, ggi_bufval *val)
{
  if (buf == NULL) return GGI_EARGINVAL;

  val[0] = buf->bg_val;
  return 0;
}       /* ggiBufGetGCForeground */

int ggiBufClearBuffer(ggiBuf_t buf)
{
  if (buf == NULL) return GGI_EARGINVAL;

  return ggiBufConst2Buf(buf,     /* dest */
			 0,              /* xoffset */
			 0,              /* yoffset */
			 0,              /* stride */
			 buf->bg_val,    /* bg_val */
			 buf->w, buf->h);
}       /* ggiBufClearBuffer */

