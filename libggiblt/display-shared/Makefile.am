displaydir=$(top_builddir)/display
displaylibdir=${libdir}/${ggi_subdir}/blt/display

EXTRA_LTLIBRARIES = X_blt.la stubs_blt.la

displaylib_LTLIBRARIES = @DISPLAYMODULES@


libggiblt = ${top_builddir}/blt/libggiblt.la


stubs_blt_la_LIBADD = ${displaydir}/stubs/libstubs_blt.la ${libggiblt}
stubs_blt_la_SOURCES =
stubs_blt_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/stubs/EXPSYMS

X_blt_la_LIBADD = ${displaydir}/X/libX_blt.la ${libggiblt}
X_blt_la_SOURCES =
X_blt_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/X/EXPSYMS

