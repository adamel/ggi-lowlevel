INCLUDES = -I$(top_srcdir)/include $(extra_includes)
stubs_a8_la_LIBADD = $(top_builddir)/buf/libggibuf.la -lggi -lgg
stubs_a8_la_LDFLAGS = $(extra_libraries) -module -no-undefined \
		-avoid-version -export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = stubs_a8.la

stubs_a8_la_SOURCES = pixel.c pixela.c copybox.c crossblit.c visual.c

sublibdir = $(libdir)/$(ggi_subdir)/default

EXTRA_DIST = EXPSYMS stubs-a8-lib.h
