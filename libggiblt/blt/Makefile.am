AM_CPPFLAGS = -DBUILDING_LIBBLT -DDEBUG_NAMESPACE='"libggiblt"'
INCLUDES  = -I$(top_srcdir)/include $(extra_includes)
libggiblt_la_LIBADD = -lggi -lgg -lggigalloc -lmmutil

lib_LTLIBRARIES = libggiblt.la

libggiblt_la_SOURCES = init.c stubs.c blt.c
libggiblt_la_LDFLAGS = $(extra_libraries) -version-info 1:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
