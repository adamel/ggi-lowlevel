INCLUDES = -I$(top_srcdir)/include $(extra_includes)
linear_16_z8_la_LIBADD = $(top_builddir)/buf/libggibuf.la -lggi -lgg
linear_16_z8_la_LDFLAGS = $(extra_libraries) -module -no-undefined \
		-avoid-version -export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = linear_16_z8.la

linear_16_z8_la_SOURCES = pixel.c pixela.c visual.c

sublibdir = $(libdir)/$(ggi_subdir)/default

EXTRA_DIST = EXPSYMS lin16-z8-lib.h
