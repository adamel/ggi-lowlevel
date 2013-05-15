AM_CPPFLAGS =
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

LDADD = $(top_builddir)/buf/libggibuf.la -lggi -lm

noinst_PROGRAMS = buftest bufz bufalpha bufalphaz

EXTRA_DIST = testtime.inc

LIBBUF = $(top_builddir)/buf/libggibuf.la -lggi -lm

buftest_LDADD = $(LIBBUF) -lgg
bufz_LDADD = $(LIBBUF) -lgg
