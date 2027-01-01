# Makefile for the focus server
#
# Tom Trebisky  12-29-2026

all: focus_server

OBJS = main.o focus.o blink.o shutter.o pru.o gpio.o

focus_server: $(OBJS)
	cc -o focus_server $(OBJS) -lgpiod

main.o: main.c

clean:
	rm -f *.o focus_server

run:
	sudo ./focus_server

# THE END
