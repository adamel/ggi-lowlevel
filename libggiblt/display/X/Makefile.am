AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libggiblt.display.X"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes) $(X_CFLAGS)
X_blt_la_LIBADD = $(top_builddir)/blt/libggiblt.la \
	$(X_LIBS) -lX11 -lXext $(X_EXTRA_LIBS)
X_blt_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = X_blt.la

X_blt_la_SOURCES = init.c funcs.c fastblit.c stretchblit.c ropblit.c

sublibdir = $(libdir)/ggi/blt/display

EXTRA_DIST = EXPSYMS xblt.h
