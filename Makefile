FLAGS = -Wall -Wextra -Werror -O3 -std=gnu99
.PHONY: all clean
all: gap_test bspace_test
gap_test: gap_test.c
	gcc $(FLAGS) gap_test.c -lm -o gap_test
bspace_test: bspace_test.c
	gcc $(FLAGS) bspace_test.c -lm -o bspace_test
clean:
	rm gap_test
	rm bspace_test
