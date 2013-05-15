AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggimisc.display.svgalib"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libsvgalib_ggimisc_la_LIBADD = -lvga
noinst_LTLIBRARIES = libsvgalib_ggimisc.la

libsvgalib_ggimisc_la_SOURCES = funcs.c init.c

EXTRA_DIST = EXPSYMS svgalibggimisc.h

MAINTAINERCLEANFILES = Makefile.in
