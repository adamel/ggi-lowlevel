AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libggiblt.display.stubs"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)
stubs_blt_la_LIBADD = $(top_builddir)/blt/libggiblt.la -lggi -lggigalloc
stubs_blt_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = stubs_blt.la

stubs_blt_la_SOURCES = init.c funcs.c batchop.c sink.c

sublibdir = $(libdir)/ggi/blt/display

EXTRA_DIST = EXPSYMS stubsblt.h
