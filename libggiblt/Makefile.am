ACLOCAL_AMFLAGS = -I m4

SUBDIRS = include display blt display-shared demos doc m4

ggiconfdatadir = $(sysconfdir)/$(ggi_subdir)
ggiconfdata_DATA = libggiblt.conf

DISTCLEANFILES = libggiblt.conf config.lt

MAINTAINERCLEANFILES = configure aclocal.m4 \
	Makefile.in config.h.in

EXTRA_DIST = autogen.sh checkversion.sh
