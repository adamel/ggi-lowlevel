builtins_libs =

include $(srcdir)/builtins.am

AM_CPPFLAGS += -DBUILDING_LIBGGIMISC -DDEBUG_NAMESPACE='"libggimisc"'
INCLUDES  = -I$(top_srcdir)/include
libggimisc_la_LIBADD = $(builtins_libs) -lggi -lgg

lib_LTLIBRARIES = libggimisc.la

libggimisc_la_SOURCES = builtins.c init.c stubs.c
BUILT_SOURCES = $(top_builddir)/ggimisc/builtins.inc
libggimisc_la_LDFLAGS = $(extra_libraries) -version-info 3:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS

MOSTLYCLEANFILES = builtins.inc
MAINTAINERCLEANFILES = Makefile.in

$(top_builddir)/ggimisc/builtins.inc: $(top_srcdir)/libggimisc.conf.in
	SED=$(SED) $(srcdir)/genconf.sh $(top_srcdir) libggimisc.conf.in >$@
