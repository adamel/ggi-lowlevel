AM_CPPFLAGS = -DBUILDING_LIBOVL -DDEBUG_NAMESPACE='"libggiovl"'
INCLUDES  = -I$(top_srcdir)/include $(extra_includes)
libggiovl_la_LIBADD = -lggigalloc -lggi -lgg

lib_LTLIBRARIES = libggiovl.la

libggiovl_la_SOURCES = init.c stubs.c alloc.c ovl.c cb.c
libggiovl_la_LDFLAGS = $(extra_libraries) -version-info 1:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
