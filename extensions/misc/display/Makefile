# $Id: Makefile,v 1.2 1998/06/12 19:15:42 becka Exp $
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

include $(CONFLEVEL)/rules/defs

DLLDIR = $(shell pwd)/dll
MFLAGS=DLLDIR=$(shell pwd)/dll

ifeq (.config,$(wildcard .config))
include $(LIBGGI_TOPLEVEL)/.config
endif

SUBDIRS= 
SUBDIRS+=$(filter kgi,$(DISPLAY_TARGETS))
SUBDIRS+=$(filter suidkgi,$(DISPLAY_TARGETS))
SUBDIRS+=$(filter svgalib,$(DISPLAY_TARGETS))
SUBDIRS+=$(filter X,$(DISPLAY_TARGETS))

include $(LIBGGI_TOPLEVEL)/Makerules

install::
ifeq ($(OS),IRIX)
	mkdir -p $(INST_DLL)/display
	cp -f $(DLLDIR)/*.so $(INST_DLL)/display
else
ifeq ($(OS),AIX)
	mkdir -p $(INST_DLL)/display
	cp -f $(DLLDIR)/*.so $(INST_DLL)/display
else
	install -d $(INST_DLL)/display
	install dll/*.so $(INST_DLL)/display
endif
endif
