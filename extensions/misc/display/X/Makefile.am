INCLUDES = -I${top_srcdir}/extensions/misc/ggimisc \
	-I${top_srcdir}/include ${extra_includes} ${X_CFLAGS}
X_misc_la_LIBADD = ${top_builddir}/ggi/libggi.la \
	../../ggimisc/libggimisc.la ${X_LIBS} -lX11 -lXext ${X_EXTRA_LIBS}
LDFLAGS = ${extra_libraries} -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = X-misc.la

X_misc_la_SOURCES = init.c crt.c

sublibdir = ${libdir}/ggi/display
