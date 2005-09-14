defaultdir=$(top_builddir)/default
defaultlibdir=${libdir}/${ggi_subdir}/buf/default

EXTRA_LTLIBRARIES = linear_16_a8_z8.la linear_16_z8.la \
		stubs_a8.la stubs_a8_z8.la stubs_z8.la

defaultlib_LTLIBRARIES = @DEFAULTMODULES@


libggibuf = ${top_builddir}/buf/libggibuf.la


linear_16_a8_z8_la_LIBADD = ${defaultdir}/linear-16-a8-z8/liblinear_16_a8_z8.la ${libggibuf}
linear_16_a8_z8_la_SOURCES =
linear_16_a8_z8_la_LDFLAGS = -rpath ${defaultlibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/default/linear-16-a8-z8/EXPSYMS

linear_16_z8_la_LIBADD = ${defaultdir}/linear-16-z8/liblinear_16_z8.la ${libggibuf}
linear_16_z8_la_SOURCES =
linear_16_z8_la_LDFLAGS = -rpath ${defaultlibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/default/linear-16-z8/EXPSYMS

stubs_a8_la_LIBADD = ${defaultdir}/stubs-a8/libstubs_a8.la ${libggibuf}
stubs_a8_la_SOURCES =
stubs_a8_la_LDFLAGS = -rpath ${defaultlibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/default/stubs-a8/EXPSYMS

stubs_a8_z8_la_LIBADD = ${defaultdir}/stubs-a8-z8/libstubs_a8_z8.la ${libggibuf}
stubs_a8_z8_la_SOURCES =
stubs_a8_z8_la_LDFLAGS = -rpath ${defaultlibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/default/stubs-a8-z8/EXPSYMS

stubs_z8_la_LIBADD = ${defaultdir}/stubs-z8/libstubs_z8.la ${libggibuf}
stubs_z8_la_SOURCES =
stubs_z8_la_LDFLAGS = -rpath ${defaultlibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/default/stubs-z8/EXPSYMS

