/* Tom Trebisky  12-20-2026
 * This is for gpiod v2
 *
 * This is the first of 4 (maybe more) "demos" as I sort
 * out the crazy gpiod interface and API.
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <gpiod.h>

/* On my BeagleBone Black with Debian 13, P9_12 maps to gpiochip1, line offset 28.
 * It later reverted back to the expected gpiochip0, line offset 28
 * This is a surprise and not what I expected.
 *
 * Apparently this is how it is -- like it or not.
 * It is certainly a case of monumental stupidity and incompetence.
 *
 * Run `gpioinfo` in your terminal to verify your exact chip and line.
 * This will get you running -- once.
 * A scheme to search through whatever setup the latest boot has
 *  handed you will be required.  Almost unbelievable.
 */

// char *path = "/dev/gpiochip2";
// char *path = "/dev/gpiochip1";
char *path = "/dev/gpiochip0";

// int lnum = 2;	// does not work
// int lnum = 3;	nope
int lnum = 28;

void
error ( char *msg )
{
	fprintf ( stderr, "%s\n", msg );
	fprintf ( stderr, "Exit due to error\n" );
	exit ( 1 );
}

struct gpio_pin {
	int line;
	struct gpiod_chip		    *chip;
	struct gpiod_line_settings  *set;
	struct gpiod_line_config    *lcfg;
	struct gpiod_request_config *rcfg;
	struct gpiod_line_request   *req;
};


struct gpio_pin * gpio_setup ( char *, int );
void gpio_cleanup ( struct gpio_pin * );
void gpio_pin_active ( struct gpio_pin * );
void gpio_pin_inactive ( struct gpio_pin * );

void blink ( struct gpio_pin * );

#ifdef GPIOV1
/* This is apparently the scheme under gpiod v1.x
 * but they did away with gpiod_line_find in v2.y
 * in yet another act of foolish stupidity.
 */
int
find_pin ( char *pin_name )
{
	struct gpiod_line *line;
    struct gpiod_chip *chip;

    // 1. Find the GPIO line across all gpiochips by its name
    line = gpiod_line_find(pin_name);
    if (!line) {
        perror("Failed to find GPIO line by name");
        return 1;
    }

    // Retrieve the parent chip handle so it can be closed later
    chip = gpiod_line_get_chip(line);

	 // 2. Request the line as an output (initial value = 0)
    if (gpiod_line_request_output(line, "bbb-pin-lookup", 0) < 0) {
        perror("Failed to request line as output");
        gpiod_chip_close(chip);
        return 1;
    }
	return 0;
}
#endif

int
main ( int argc, char **argv )
{
		struct gpio_pin *gp;

		// (void) find_pin ( "P8_12" );

		gp = gpio_setup ( "/dev/gpiochip0", 28 );
		// printf("Blinking LED on %s line %u. Press Ctrl+C to stop.\n", path, lnum);

		blink ( gp );

        /* Turn LED off cleanly before exiting */
		gpio_pin_inactive ( gp );
		gpio_cleanup ( gp );
}

/* drives line high (LED goes on) */
void
gpio_pin_active ( struct gpio_pin *gp )
{
		int st;

		st = gpiod_line_request_set_value ( gp->req, lnum, GPIOD_LINE_VALUE_ACTIVE);
		if ( st < 0 )
			error("Failed to set line value");
}

/* drives line low (LED goes off) */
void
gpio_pin_inactive ( struct gpio_pin *gp )
{
		int st;

		st = gpiod_line_request_set_value ( gp->req, lnum, GPIOD_LINE_VALUE_INACTIVE);
		if ( st < 0 )
			error("Failed to set line value");
}

void
blink ( struct gpio_pin *gp )
{
	int state;
	int i;

	state = 0;

	for ( ;; ) {
	// for ( i=0; i<10; i++ ) {
		if ( state ) {
			// printf ( "A\n" );
		    state = 0;
			gpio_pin_active ( gp );
		} else {
			// printf ( "B\n" );
		    state = 1;
			gpio_pin_inactive ( gp );
		}
	    usleep(500000); /* 500 ms */
	}
}

// static struct gpio_pin my_gpio_pin;

struct gpio_pin *
gpio_setup ( char *path, int lnum )
{
	// XXX use malloc ()
	// struct gpio_pin *gp = &my_gpio_pin;
	struct gpio_pin *gp;

	gp = (struct gpio_pin *) malloc ( sizeof(struct gpio_pin) );
	if ( gp == NULL )
		error ( "malloc fails for gpio pin" );

	gp->line = lnum;

	gp->chip = gpiod_chip_open ( path );
	// printf ( "path: %08x\n", gp->chip );

	gp->set = gpiod_line_settings_new();
	// printf ( "sett: %08x\n", gp->set );
	gpiod_line_settings_set_direction ( gp->set, GPIOD_LINE_DIRECTION_OUTPUT );
	gpiod_line_settings_set_output_value ( gp->set, GPIOD_LINE_VALUE_INACTIVE );

	gp->lcfg = gpiod_line_config_new();
	if ( gpiod_line_config_add_line_settings ( gp->lcfg, &lnum, 1, gp->set ) < 0)
		error ( "Failed to add line settings" );

	gp->rcfg = gpiod_request_config_new();
	if ( !gp->rcfg )
	    error ( "Failed to allocate request config");
	gpiod_request_config_set_consumer(gp->rcfg, "bbb-led-blink");

	gp->req = gpiod_chip_request_lines ( gp->chip, gp->rcfg, gp->lcfg);
	if (!gp->req)
	    error("Failed to request GPIO line");

	return gp;
}

void
gpio_cleanup ( struct gpio_pin *gp )
{
    if (gp->req)
        gpiod_line_request_release(gp->req);
    if (gp->rcfg)
        gpiod_request_config_free(gp->rcfg);
    if (gp->lcfg)
        gpiod_line_config_free(gp->lcfg);
    if (gp->set)
        gpiod_line_settings_free(gp->set);
    if (gp->chip)
        gpiod_chip_close(gp->chip);
	free ( gp );
}

// THE END
