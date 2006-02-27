AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggimisc.display.svgalib"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)

libsvgalib_ggimisc_la_LIBADD = -lvga
noinst_LTLIBRARIES = libsvgalib_ggimisc.la

libsvgalib_ggimisc_la_SOURCES = init.c funcs.c

EXTRA_DIST = EXPSYMS svgalibggimisc.h
