AM_CPPFLAGS = -DBUILDING_LIBGGIMISC -DDEBUG_NAMESPACE='"libggimisc"'
INCLUDES  = -I$(top_srcdir)/include $(extra_includes)
libggimisc_la_LIBADD = -lggi -lgg

lib_LTLIBRARIES = libggimisc.la

libggimisc_la_SOURCES = init.c stubs.c
libggimisc_la_LDFLAGS = $(extra_libraries) -version-info 2:2:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
