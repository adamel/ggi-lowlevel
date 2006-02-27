builtins_libs =

include $(srcdir)/builtins.am


AM_CPPFLAGS += -DBUILDING_LIBOVL -DDEBUG_NAMESPACE='"libggiovl"'
INCLUDES  = -I$(top_srcdir)/include $(extra_includes)
libggiovl_la_LIBADD = $(builtins_libs) -lggigalloc -lggi -lgg

lib_LTLIBRARIES = libggiovl.la

libggiovl_la_SOURCES = alloc.c builtins.c cb.c init.c ovl.c stubs.c
libggiovl_la_LDFLAGS = $(extra_libraries) -version-info 1:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
