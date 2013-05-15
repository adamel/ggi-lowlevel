builtins_libs =

include $(srcdir)/builtins.am

AM_CPPFLAGS =
AM_CPPFLAGS += -DBUILDING_LIBBLT
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggiblt"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libggiblt_la_LIBADD = $(builtins_libs) -lggi -lgg -lggigalloc -lmmutil

lib_LTLIBRARIES = libggiblt.la

libggiblt_la_SOURCES = builtins.c init.c stubs.c blt.c
libggiblt_la_LDFLAGS = $(extra_libraries) -version-info 1:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
