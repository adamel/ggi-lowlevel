INCLUDES = -I${top_srcdir}/include \
	-I${top_srcdir}/extensions/misc/ggimisc ${X_CFLAGS}
X_misc_la_LIBADD = ${top_builddir}/ggi/libggi.la \
	../../ggimisc/libggimisc.la ${X_LIBS} -lX11 -lXext
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = X-misc.la

X_misc_la_SOURCES = init.c crt.c

sublibdir = ${libdir}/ggi/display
