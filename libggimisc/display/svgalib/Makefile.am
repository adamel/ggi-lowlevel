AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libggimisc.display.svgalib"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)
svgalib_ggimisc_la_LIBADD = $(top_builddir)/ggimisc/libggimisc.la  -lvga
svgalib_ggimisc_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = svgalib_ggimisc.la

svgalib_ggimisc_la_SOURCES = init.c funcs.c

sublibdir = $(libdir)/ggi/ggimisc/display

EXTRA_DIST = EXPSYMS svgalibggimisc.h
