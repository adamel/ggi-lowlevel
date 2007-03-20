AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggimisc.display.directx"'
INCLUDES = -I$(top_srcdir)/include

libdirectx_ggimisc_la_LIBADD = -lddraw
noinst_LTLIBRARIES = libdirectx_ggimisc.la

libdirectx_ggimisc_la_SOURCES = init.c funcs.c

EXTRA_DIST = EXPSYMS directxggimisc.h

MAINTAINERCLEANFILES = Makefile.in
