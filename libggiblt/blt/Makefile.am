INCLUDES = -DBUILDING_LIBBLT  -I$(top_srcdir)/include $(extra_includes)
libblt_la_LIBADD = -lggi -lgg -lgalloc

lib_LTLIBRARIES = libblt.la

libblt_la_SOURCES = init.c stubs.c blt.c
libblt_la_LDFLAGS = $(extra_libraries) -version-info 1:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
