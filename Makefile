CC = $(CROSS_COMPILE)gcc
CFLAGS = -Wall -static

all: dto

dto: dto.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f dto
