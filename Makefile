CC = gcc
CFLAGS = -Wall -Werror -g -fsanitize=address,undefined

DAYS = $(patsubst %.c,%,$(wildcard day*/day*.c))

all: $(DAYS)

$(DAYS): %: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(DAYS)

.PHONY: all clean
