AUTOMAKE_OPTIONS = 1.4 foreign

SUBDIRS = include buf display default storage demos doc m4

ggiconfdatadir = $(sysconfdir)/$(ggi_subdir)
ggiconfdata_DATA = libggibuf.conf

DISTCLEANFILES = libggibuf.conf config.lt

MAINTAINERCLEANFILES = configure aclocal.m4 acinclude.m4 autom4te.cache \
	Makefile.in config.h.in

EXTRA_DIST = autogen.sh checkversion.sh
