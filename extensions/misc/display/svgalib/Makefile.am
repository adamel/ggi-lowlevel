INCLUDES = -I${top_srcdir}/extensions/misc/ggimisc \
	-I${top_srcdir}/include ${extra_includes}
svgalib_misc_la_LIBADD = ${top_builddir}/ggi/libggi.la \
	../../ggimisc/libggimisc.la -lvga
LDFLAGS = ${extra_libraries} -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = svgalib-misc.la

svgalib_misc_la_SOURCES = mode.c visual.c

sublibdir = ${libdir}/ggi/display
