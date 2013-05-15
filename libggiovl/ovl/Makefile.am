builtins_libs =

include $(srcdir)/builtins.am

AM_CPPFLAGS =
AM_CPPFLAGS += -DBUILDING_LIBOVL
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggiovl"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libggiovl_la_LIBADD = $(builtins_libs) -lggigalloc -lggi -lgg

lib_LTLIBRARIES = libggiovl.la

libggiovl_la_SOURCES = alloc.c builtins.c cb.c init.c ovl.c stubs.c
libggiovl_la_LDFLAGS = $(extra_libraries) -version-info 1:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
