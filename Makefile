CC=clang
CFLAGS=-Wall -Wextra -std=c99 -pedantic

ifeq ($(DEBUG),1)
    CFLAGS += -g -O0 -DDEBUG
endif

run: clear main
	./main

validate: clear main validate

debug: clear main
	gdb -tui ./main

main: main.c
	$(CC) $(CFLAGS) -o main main.c

validate:
	valgrind --leak-check=full --show-leak-kinds=all -s ./main

clear:
	rm -f main
