displaydir=$(top_builddir)/display
displaylibdir=${libdir}/${ggi_subdir}/ggimisc/display

EXTRA_LTLIBRARIES = directx_ggimisc.la fbdev_ggimisc.la \
		svgalib_ggimisc.la pseudo_stubs_ggimisc.la \
		x_ggimisc.la

displaylib_LTLIBRARIES = @DISPLAYMODULES@


libggimisc = ${top_builddir}/ggimisc/libggimisc.la


directx_ggimisc_la_LIBADD = ${displaydir}/directx/libdirectx_ggimisc.la ${libggimisc}
directx_ggimisc_la_SOURCES =
directx_ggimisc_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/directx/EXPSYMS

fbdev_ggimisc_la_LIBADD = ${displaydir}/fbdev/libfbdev_ggimisc.la ${libggimisc}
fbdev_ggimisc_la_SOURCES =
fbdev_ggimisc_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/fbdev/EXPSYMS

pseudo_stubs_ggimisc_la_LIBADD = ${displaydir}/pseudo_stubs/libpseudo_stubs_ggimisc.la ${libggimisc}
pseudo_stubs_ggimisc_la_SOURCES =
pseudo_stubs_ggimisc_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/pseudo_stubs/EXPSYMS

svgalib_ggimisc_la_LIBADD = ${displaydir}/svgalib/libsvgalib_ggimisc.la ${libggimisc}
svgalib_ggimisc_la_SOURCES =
svgalib_ggimisc_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/svgalib/EXPSYMS

x_ggimisc_la_LIBADD = ${displaydir}/X/libx_ggimisc.la ${libggimisc}
x_ggimisc_la_SOURCES =
x_ggimisc_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/X/EXPSYMS

MAINTAINERCLEANFILES = Makefile.in
