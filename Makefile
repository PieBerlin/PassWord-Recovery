flags=-O3 -std=c2x -Wall
ldflags=-lcrypt -lneedle
all: clean pw
pw: pw.o
	cc ${flags} $^ -o $@ ${ldflags}
pw.o: pw.c
	cc  ${flags} -c $^ 
clean:
	rm -f *.o pw