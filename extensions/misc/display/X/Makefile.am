INCLUDES = -I$(top_srcdir)/extensions/misc/ggimisc \
	-I$(top_srcdir)/include $(extra_includes) $(X_CFLAGS)
X_misc_la_LIBADD = $(top_builddir)/ggi/libggi.la \
	$(top_builddir)/extensions/misc/ggimisc/libggimisc.la \
	$(X_LIBS) -lX11 -lXext $(X_EXTRA_LIBS)

X_misc_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = X-misc.la

X_misc_la_SOURCES = init.c crt.c

sublibdir = $(libdir)/ggi/display

EXTRA_DIST = EXPSYMS
