CC=gcc
CFLAGS=-Wall -Wextra -Werror -std=c17 -O2
OBJS=spell.o dict.o walker.o scan.o util.o

all: spell

spell: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

spell.o: spell.c dict.h walker.h scan.h util.h
dict.o: dict.c dict.h util.h
walker.o: walker.c walker.h scan.h util.h dict.h
scan.o: scan.c scan.h util.h dict.h
util.o: util.c util.h

clean:
	rm -f $(OBJS) spell
