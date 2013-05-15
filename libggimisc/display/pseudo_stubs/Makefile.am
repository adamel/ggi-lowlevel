AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggimisc.display.pseudo_stubs"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libpseudo_stubs_ggimisc_la_LIBADD =
noinst_LTLIBRARIES = libpseudo_stubs_ggimisc.la

libpseudo_stubs_ggimisc_la_SOURCES = funcs.c init.c

EXTRA_DIST = EXPSYMS pseudostubsggimisc.h

MAINTAINERCLEANFILES = Makefile.in
