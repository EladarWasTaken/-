CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -g
ASFLAGS = -g

maxmod: main.o max_mod32.o
	$(CC) $(LDFLAGS) $^ -o $@

main.o: main.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

max_mod32.o: max_mod32.s
	$(CC) $(ASFLAGS) -c $< -o $@
