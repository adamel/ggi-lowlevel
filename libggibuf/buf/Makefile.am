INCLUDES = -DBUILDING_LIBBUF  -I$(top_srcdir)/include $(extra_includes)
libbuf_la_LIBADD = -lggi -lgg  -lgalloc

lib_LTLIBRARIES = libbuf.la

libbuf_la_SOURCES = dl.c init.c stubs.c funcs.c buf.c alloc.c
libbuf_la_LDFLAGS = $(extra_libraries) -version-info 0:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
