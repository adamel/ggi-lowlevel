AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libggibuf.display.stubs"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)
stubs_buf_la_LIBADD = $(top_builddir)/buf/libggibuf.la -lggigalloc -lggi -lgg
stubs_buf_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = stubs_buf.la

stubs_buf_la_SOURCES = init.c funcs.c

sublibdir = $(libdir)/ggi/buf/display

EXTRA_DIST = EXPSYMS stubsbuf.h
