AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libggimisc.display.fbdev"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)
fbdev_ggimisc_la_LIBADD = $(top_builddir)/ggimisc/libggimisc.la
fbdev_ggimisc_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = fbdev_ggimisc.la

fbdev_ggimisc_la_SOURCES = init.c funcs.c

sublibdir = $(libdir)/ggi/ggimisc/display

EXTRA_DIST = EXPSYMS fbdevggimisc.h
