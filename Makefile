CC = gcc
STD = -std=c17
FLGS = -O3 -flto
LIBS = -I./include
SRC = main.c src/*.c

a.elf: main.c
	$(CC) $(STD) $(FLGS) $(SRC) -o ./a.out $(LIBS)

.PHONY: test leak_test

leak_test: main.c
	$(CC) $(STD) -fsanitize=address -g $(SRC) -o ./a.out $(LIBS)
	./a.out
	rm ./a.out

test: main.c
	$(CC) $(STD) $(FLGS) $(SRC) -o ./a.out $(LIBS)
	./a.out
	rm ./a.out
