INCLUDES = -DBUILDING_LIBGGIMISC -I${top_srcdir}/include ${extra_includes}
libggimisc_la_LIBADD = ${top_builddir}/ggi/libggi.la -lgg

lib_LTLIBRARIES = libggimisc.la

libggimisc_la_SOURCES = init.c stubs.c
libggimisc_la_LDFLAGS = ${extra_libraries} -version-info 2:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

ggiincludedir = ${includedir}/ggi
ggiinclude_HEADERS = misc.h
internincludedir = ${includedir}/ggi/internal
interninclude_HEADERS = misc_int.h

EXTRA_DIST = EXPSYMS
