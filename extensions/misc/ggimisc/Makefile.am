INCLUDES = -I${top_srcdir}/include ${extra_includes}

lib_LTLIBRARIES = libggimisc.la

libggimisc_la_SOURCES = init.c stubs.c
libggimisc_la_LDFLAGS = ${extra_libraries} -version-info 1:0
libggimisc_la_ = ${top_builddir}/ggi/libggi.la

ggiincludedir = ${includedir}/ggi
ggiinclude_HEADERS = misc.h
internincludedir = ${includedir}/ggi/internal
interninclude_HEADERS = misc_int.h
