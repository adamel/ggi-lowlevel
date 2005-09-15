displaydir=$(top_builddir)/display
displaylibdir=${libdir}/${ggi_subdir}/ovl/display

EXTRA_LTLIBRARIES = X_ovl.la

displaylib_LTLIBRARIES = @DISPLAYMODULES@


libggiovl = ${top_builddir}/ovl/libggiovl.la


X_ovl_la_LIBADD = ${displaydir}/X/libX_ovl.la ${libggiovl}
X_ovl_la_SOURCES =
X_ovl_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/X/EXPSYMS

