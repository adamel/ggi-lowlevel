AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libggiovl.display.X"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes) $(X_CFLAGS)
X_ovl_la_LIBADD = $(top_builddir)/ovl/libggiovl.la -lggigalloc -lgg \
	$(X_LIBS) -lX11 -lXext -lm $(X_EXTRA_LIBS)
X_ovl_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = X_ovl.la

X_ovl_la_SOURCES = init.c funcs.c sprite.c

sublibdir = $(libdir)/ggi/ovl/display

EXTRA_DIST = EXPSYMS xovl.h
