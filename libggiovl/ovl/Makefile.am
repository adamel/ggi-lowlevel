INCLUDES = -DBUILDING_LIBOVL  -I$(top_srcdir)/include $(extra_includes)
libovl_la_LIBADD = -lggi -lgg

lib_LTLIBRARIES = libovl.la

libovl_la_SOURCES = init.c stubs.c alloc.c ovl.c
libovl_la_LDFLAGS = $(extra_libraries) -version-info 1:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
