AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggiovl.display.X"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes) $(X_CFLAGS)

libX_ovl_la_LIBADD = $(X_LIBS) -lX11 -lXext -lm $(X_EXTRA_LIBS)

noinst_LTLIBRARIES = libX_ovl.la

libX_ovl_la_SOURCES = init.c funcs.c sprite.c

EXTRA_DIST = EXPSYMS xovl.h
