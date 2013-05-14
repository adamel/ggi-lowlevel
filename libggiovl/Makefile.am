ACLOCAL_AMFLAGS = -I m4

SUBDIRS = include display ovl display-shared demos doc m4

ggiconfdatadir = $(sysconfdir)/$(ggi_subdir)
ggiconfdata_DATA = libggiovl.conf

DISTCLEANFILES = libggiovl.conf config.lt

MAINTAINERCLEANFILES = configure aclocal.m4 \
	Makefile.in config.h.in

EXTRA_DIST = autogen.sh checkversion.sh
