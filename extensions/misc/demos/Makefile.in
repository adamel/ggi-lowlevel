CFLAGS=-O2 -Wall -I../../../include -I../../../../../include -L../../..

misctest: misctest.o 
	$(CC) $(CFLAGS) $^ -lggimisc -lggi -o $@

clean:
	rm -f *.o misctest

install:

