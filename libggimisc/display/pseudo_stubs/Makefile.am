AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libggimisc.display.pseudo_stubs"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)
pseudo_stubs_ggimisc_la_LIBADD = $(top_builddir)/ggimisc/libggimisc.la
pseudo_stubs_ggimisc_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = pseudo_stubs_ggimisc.la

pseudo_stubs_ggimisc_la_SOURCES = init.c funcs.c

sublibdir = $(libdir)/ggi/ggimisc/display

EXTRA_DIST = EXPSYMS pseudostubsggimisc.h
