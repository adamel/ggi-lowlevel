INCLUDES = -DBUILDING_LIBBUF  -I$(top_srcdir)/include $(extra_includes)
libggibuf_la_LIBADD = -lggi -lgg  -lggigalloc

lib_LTLIBRARIES = libggibuf.la

libggibuf_la_SOURCES = dl.c init.c stubs.c funcs.c buf.c alloc.c
libggibuf_la_LDFLAGS = $(extra_libraries) -version-info 0:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
