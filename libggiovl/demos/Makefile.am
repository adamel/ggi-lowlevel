INCLUDES = -I$(top_srcdir)/include
LDADD = $(top_builddir)/ovl/libggiovl.la -lggigalloc -lggi

noinst_PROGRAMS = ovltest ovlsimple

LIBOVL = $(top_builddir)/ovl/libggiovl.la -lggigalloc -lggi

ovltest = $(LIBOVL) -lgg
ovlsimple = $(LIBOVL) -lgg
