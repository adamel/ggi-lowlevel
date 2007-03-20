AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggimisc.display.X"'
INCLUDES = -I$(top_srcdir)/include $(X_CFLAGS)

libx_ggimisc_la_LIBADD = $(X_LIBS) -lX11 -lXext $(X_EXTRA_LIBS)
noinst_LTLIBRARIES = libx_ggimisc.la

libx_ggimisc_la_SOURCES = init.c funcs.c

EXTRA_DIST = EXPSYMS xggimisc.h

MAINTAINERCLEANFILES = Makefile.in
