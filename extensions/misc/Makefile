# $Id: Makefile,v 1.4 1998/07/03 18:55:31 marcus Exp $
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
LIBGGIMISCCONF=libggimisc.conf
TARBALL=$(BINNAME)-bin.tar
BINPACKAGE=$(BINNAME).install
FINDDLLS=find $(BINNAME)/ -name \*.$(DLLEXT) -path \*dll/\*
BUILDINGDLL=YES

SUBDIRS=display

SOURCES=init.c stubs.c

include $(CONFLEVEL)/rules/defs

MFLAGS += GGILIBS=$(GGILIBS)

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

$(LIBGGIMISCCONF):: templates/$(LIBGGIMISCCONF).templ
	cat templates/$(LIBGGIMISCCONF).templ | sed -e "s|CONFDIR|$(CONFDIR)|g" -e "s|GGIDIR|$(PREFIX)/lib/ggi|g" -e "s|DLLEXT|$(DLLEXT)|g" > $(LIBGGIMISCCONF)

install:: libggimisc.conf
	$(MKDIRTREE) $(INST_CONFIG)
	$(MKDIRTREE) $(INST_LIB)
	$(MKDIRTREE) $(INST_INCLUDE)/ext
	$(INSTALL) libggimisc.conf $(INST_CONFIG)
	$(INSTALL) $(SHLIBGGI) $(INST_LIB)
	ln -sf $(SHLIBGGI)  $(INST_LIB)/$(SONAME)
	ln -sf $(SONAME) $(INST_LIB)/libggimisc.$(DLLEXT)
	$(INSTALL) -m 0644 misc.h $(INST_INCLUDE)/ext

clean::
	$(RM) libggimisc.conf