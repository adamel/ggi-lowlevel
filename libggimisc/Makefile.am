AUTOMAKE_OPTIONS = 1.4 foreign

SUBDIRS = include display ggimisc display-shared demos doc m4 dist

ggiconfdatadir = $(sysconfdir)/$(ggi_subdir)
ggiconfdata_DATA = libggimisc.conf

DISTCLEANFILES = libggimisc.conf config.lt

MAINTAINERCLEANFILES = configure aclocal.m4 acinclude.m4 autom4te.cache \
	Makefile.in config.h.in

EXTRA_DIST = autogen.sh checkversion.sh
