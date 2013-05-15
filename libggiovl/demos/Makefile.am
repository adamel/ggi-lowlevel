AM_CPPFLAGS =
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

LDADD = $(top_builddir)/ovl/libggiovl.la -lggigalloc -lggi

noinst_PROGRAMS = ovltest ovlsimple

LIBOVL = $(top_builddir)/ovl/libggiovl.la -lggigalloc -lggi

ovltest = $(LIBOVL) -lgg
ovlsimple = $(LIBOVL) -lgg
