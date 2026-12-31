# Build the various demos I used to learn about
#  and test the gpiod access to GPIO pins.
#  What a mess!  But we know how to deal with it now.
#
# Makefile related to the focus server
#
# Tom Trebisky  12-29-2026

DEMOS = gpiodemo1 gpiodemo2 gpiodemo3 gpiodemo4

all: $(DEMOS)

info:
	gpioinfo

clean:
	rm -f *.o $(DEMOS)

# =====================================

gpiodemo1: gpiodemo1.c
	cc -o gpiodemo1 gpiodemo1.c -lgpiod

gpiodemo2: gpiodemo2.c
	cc -o gpiodemo2 gpiodemo2.c -lgpiod

gpiodemo3: gpiodemo3.c
	cc -o gpiodemo3 gpiodemo3.c -lgpiod

gpiodemo4: gpiodemo4.c
	cc -o gpiodemo4 gpiodemo4.c -lgpiod


# =====================================

# THE END
