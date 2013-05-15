AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggimisc.display.fbdev"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libfbdev_ggimisc_la_LIBADD =
noinst_LTLIBRARIES = libfbdev_ggimisc.la

libfbdev_ggimisc_la_SOURCES = funcs.c init.c

EXTRA_DIST = EXPSYMS fbdevggimisc.h

MAINTAINERCLEANFILES = Makefile.in
