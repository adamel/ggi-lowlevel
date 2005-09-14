AUTOMAKE_OPTIONS = 1.4 foreign

SUBDIRS = blt include display demos doc m4

ggiconfdatadir = $(sysconfdir)/$(ggi_subdir)
ggiconfdata_DATA = libggiblt.conf

DISTCLEANFILES = libggiblt.conf config.lt

MAINTAINERCLEANFILES = configure aclocal.m4 acinclude.m4 autom4te.cache \
	Makefile.in config.h.in

EXTRA_DIST = autogen.sh checkversion.sh
