CFLAGS = -std=c99 -Wall -Wextra -pedantic
LIBS =
all: main
main: main.o array.o
	clang -o  main array.o main.o
array.o: array.c array.h
	clang -c $(CFLAGS) array.c
main.o: main.c array.h
	clang -c $(CFLAGS) main.c
run_main:
	./main
clean:
	rm -f main main.o array.o
