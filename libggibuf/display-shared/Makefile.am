displaydir=$(top_builddir)/display
displaylibdir=${libdir}/${ggi_subdir}/buf/display

EXTRA_LTLIBRARIES = stubs_buf.la

displaylib_LTLIBRARIES = @DISPLAYMODULES@


libggibuf = ${top_builddir}/buf/libggibuf.la

stubs_buf_la_LIBADD = ${displaydir}/stubs/libstubs_buf.la ${libggibuf}
stubs_buf_la_SOURCES =
stubs_buf_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/stubs/EXPSYMS

