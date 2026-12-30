# Makefile for the focus server
#
# Tom Trebisky  12-29-2026

all: focus_server gpiodemo

OBJS = main.o focus.o pru.o

focus_server: $(OBJS)
	cc -o focus_server $(OBJS)

main.o: main.c

gpiodemo: gpiodemo.c
	cc -o gpiodemo gpiodemo.c -lgpiod

info:
	gpioinfo

# =====================================

start:
	./focus_server

# THE END
