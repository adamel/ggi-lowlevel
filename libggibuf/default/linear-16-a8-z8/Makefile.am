AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggibuf.default.linear-16-a8-z8"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

liblinear_16_a8_z8_la_LIBADD =

noinst_LTLIBRARIES = liblinear_16_a8_z8.la

liblinear_16_a8_z8_la_SOURCES = pixel.c pixela.c visual.c box.c copybox.c \
				vline.c hline.c

EXTRA_DIST = EXPSYMS linear-16-a8-z8-lib.h
