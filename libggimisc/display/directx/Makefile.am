AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libggimisc.display.directx"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)
directx_ggimisc_la_LIBADD = $(top_builddir)/ggimisc/libggimisc.la  -lddraw
directx_ggimisc_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = directx_ggimisc.la

directx_ggimisc_la_SOURCES = init.c funcs.c

sublibdir = $(libdir)/ggi/ggimisc/display

EXTRA_DIST = EXPSYMS directxggimisc.h
