AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libggimisc.display.X"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)  $(X_CFLAGS)
x_ggimisc_la_LIBADD = $(top_builddir)/ggimisc/libggimisc.la  $(X_LIBS) -lX11 -lXext $(X_EXTRA_LIBS)
x_ggimisc_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = x_ggimisc.la

x_ggimisc_la_SOURCES = init.c funcs.c

sublibdir = $(libdir)/ggi/ggimisc/display

EXTRA_DIST = EXPSYMS xggimisc.h
