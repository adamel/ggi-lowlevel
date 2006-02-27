AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggiblt.display.X"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes) $(X_CFLAGS)
libX_blt_la_LIBADD = $(X_LIBS) -lX11 -lXext $(X_EXTRA_LIBS)

noinst_LTLIBRARIES = libX_blt.la

libX_blt_la_SOURCES = init.c funcs.c fastblit.c stretchblit.c ropblit.c

EXTRA_DIST = EXPSYMS xblt.h
