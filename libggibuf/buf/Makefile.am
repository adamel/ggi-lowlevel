builtins_libs =

include $(srcdir)/builtins.am

AM_CPPFLAGS =
AM_CPPFLAGS += -DBUILDING_LIBBUF
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggibuf"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libggibuf_la_LIBADD = $(builtins_libs) -lggi -lgg  -lggigalloc

lib_LTLIBRARIES = libggibuf.la

libggibuf_la_SOURCES = alloc.c buf.c builtins.c funcs.c init.c stubs.c
libggibuf_la_LDFLAGS = $(extra_libraries) -version-info 0:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
