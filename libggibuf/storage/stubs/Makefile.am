INCLUDES = -I$(top_srcdir)/include $(extra_includes)
storage_stubs_la_LIBADD = -lggi -lgg
storage_stubs_la_LDFLAGS = $(extra_libraries) -module -no-undefined \
		-avoid-version -export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = storage_stubs.la

storage_stubs_la_SOURCES = funcs.c init.c

sublibdir = $(libdir)/ggi/storage/default

EXTRA_DIST = EXPSYMS storage-stubs-lib.h
