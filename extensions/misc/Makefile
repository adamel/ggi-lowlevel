# $Id: Makefile,v 1.2 1998/06/23 18:40:41 marcus Exp $
# -----------------------------------------------------------------------------
#
#	Copyright (C) 1997 by The GGI Project
#
# -----------------------------------------------------------------------------
#
#	This program is free software; you can redistribute it and/or modify
#	it under the terms of the GNU Library General Public License as 
#	published by the Free Software Foundation; either version 2, or 
#	(at your option) any later version.
#
#	You should have received a copy of the GNU Library General Public 
#	License	along with this program; see the file COPYING.LGPL .  
#	If not, write to the Free Software Foundation, 675 Mass Ave, 
#	Cambridge, MA 02139, USA.
#
# ----------------------------------------------------------------------------

VERSION=$(shell cat $(LIBGGI_TOPLEVEL)/.version)
SOMAJOR=$(shell cat $(LIBGGI_TOPLEVEL)/.version | cut -d. -f1)
SOMINOR=$(shell cat $(LIBGGI_TOPLEVEL)/.version | cut -d. -f2-)
SHLIBGGI=libggimisc.$(DLLEXT).$(SOMAJOR).$(SOMINOR)
SONAME=libggimisc.$(DLLEXT).$(SOMAJOR)
LIBGGI=libggimisc.$(DLLEXT)
BINNAME=libggimisc-$(SOMAJOR).$(SOMINOR)
TARBALL=$(BINNAME)-bin.tar
BINPACKAGE=$(BINNAME).install
FINDDLLS=find $(BINNAME)/ -name \*.$(DLLEXT) -path \*dll/\*
BUILDINGDLL=YES

SUBDIRS=display

SOURCES=init.c stubs.c

include $(CONFLEVEL)/rules/defs

MFLAGS += GGILIBS=$(GGILIBS)

# make config the default target if no configuration file exists

ifeq ($(LIBGGI_TOPLEVEL)/.config,$(wildcard $(LIBGGI_TOPLEVEL)/.config))
include $(LIBGGI_TOPLEVEL)/.config
else
default-target: config
endif

include $(LIBGGI_TOPLEVEL)/Makerules

ifeq ($(OS),OSF1)
define _SHLIBLDFLAGS
$(_SHLIBLDLIBS) $(SHLIBLDFLAGS) $($(OS)SHLIBLDFLAGS:-Wl,-hidden= )
endef
endif

$(SHLIBGGI):: $(SHLIBOBJECTS)
ifndef HOST_LIBGGI_RULE
	$(SHLIBLINKER) $(_SHLIBLDFLAGS) -o $@ $(SHLIBOBJECTS)
	rm -f $(SONAME) libggimisc.$(DLLEXT)
	ln -s $@ $(SONAME)
	ln -s $@ libggimisc.$(DLLEXT)
else
	$(HOST_LIBGGI_RULE)
endif

libggimisc.conf:: templates/libggimisc.conf.templ
	cat templates/libggi.conf.templ | sed -e "s|CONFDIR|$(CONFDIR)|g" -e "s|GGIDIR|$(PREFIX)/lib/ggi|g" -e "s|DLLEXT|$(DLLEXT)|g" > libggimisc.conf             

install:: libggimisc.conf
	$(MKDIR) $(INST_CONFIG)
	$(MKDIR) $(INST_LIB)
	$(MKDIR) $(INST_INCLUDE)
	$(MKDIR) $(INST_INCLUDE)/ext
ifeq ($(OS),IRIX)
	install -F $(INST_LIB) $(SHLIBGGI)
	ln -sf $(SHLIBGGI)  $(INST_LIB)/$(SONAME)
	ln -sf $(SONAME) $(INST_LIB)/libggimisc.$(DLLEXT)
	cp -f misc.h $(INST_INCLUDE)/ext
	chmod 644 $(INST_INCLUDE)/ext/misc.h
	ln -sf $(INST_LIB)/ggi /usr/lib$(_IRIX_ARCH)/ggi
	ln -sf $(INST_LIB)/libggimisc.$(DLLEXT) /usr/lib$(_IRIX_ARCH)/libggimisc.$(DLLEXT)
	ln -sf $(INST_LIB)/libggimisc.$(DLLEXT).$(SOMAJOR) /usr/lib$(_IRIX_ARCH)/libggimisc.$(DLLEXT).$(SOMAJOR)
	ln -sf $(INST_LIB)/libggimisc.$(DLLEXT).$(SOMAJOR).$(SOMINOR) /usr/lib$(_IRIX_ARCH)/libggimisc.$(DLLEXT).$(SOMAJOR).$(SOMINOR)
else
	install libggimisc.conf $(INST_CONFIG)
	install $(SHLIBGGI) $(INST_LIB)
	ln -sf $(SHLIBGGI)  $(INST_LIB)/$(SONAME)
	ln -sf $(SONAME) $(INST_LIB)/libggimisc.$(DLLEXT)
	install -m 0644 misc.h $(INST_INCLUDE)/ext/
endif

