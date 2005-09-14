storagedir=$(top_builddir)/storage
storagelibdir=${libdir}/${ggi_subdir}/buf/storage

EXTRA_LTLIBRARIES = storage_stubs.la

storagelib_LTLIBRARIES = @STORAGEMODULES@


libggibuf = ${top_builddir}/buf/libggibuf.la


storage_stubs_la_LIBADD = ${storagedir}/stubs/libstorage_stubs.la ${libggibuf}
storage_stubs_la_SOURCES =
storage_stubs_la_LDFLAGS = -rpath ${storagelibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/storage/stubs/EXPSYMS


