
extern ggi_extid ggiMiscID;

typedef struct misc_ext {
	int (*setsplitline)(ggi_visual *vis,int y);                     /* Splitline */
	int (*getraypos)(ggi_visual* vis,sint32 *x,sint32 *y);
	int (*waitraypos)(ggi_visual_t vis,sint32 *x,sint32 *y);
}	miscext;

#define LIBGGI_MISCEXT(vis) ((miscext *)LIBGGI_EXT(vis,ggiMiscID))
