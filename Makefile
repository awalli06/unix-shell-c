CC ?= cc
CFLAGS ?= -Wall -Wextra
.PHONY: all clean
all: mini-shell
mini-shell: shell.c
	$(CC) $(CFLAGS) $< -o $@
clean:
	rm -f mini-shell
