INCLUDES = -I$(top_srcdir)/extensions/misc/ggimisc \
	-I$(top_srcdir)/include $(extra_includes)
svgalib_misc_la_LIBADD = $(top_builddir)/ggi/libggi.la -lgg \
	$(top_builddir)/extensions/misc/ggimisc/libggimisc.la \
	-lvga
svgalib_misc_la_LDFLAGS = $(extra_libraries) -module -no-undefined \
	-avoid-version -export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = svgalib_misc.la

svgalib_misc_la_SOURCES = mode.c visual.c

sublibdir = $(libdir)/ggi/display

EXTRA_DIST = EXPSYMS svgamisc.h
