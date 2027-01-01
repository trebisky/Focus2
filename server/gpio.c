/* Tom Trebisky  12-31-2026
 * This is for gpiod v2
 *
 * That packages up the horrific mess that is currently
 *  used to handle GPIO bits.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dirent.h>
#include <string.h>

#include <gpiod.h>

#include "protos.h"

/* On my BeagleBone Black with Debian 13, P9_12 mapped
 *      at first to gpiochip1, line offset 28.
 * Later it changed back to the expected gpiochip0, line offset 28
 *
 * Apparently some incompetent jackass set up some scheme where
 *  the four gpio devices randomly get different names
 *  on each reboot.
 *
 * This is a surprise and not what I expected.
 * Apparently this is how it is -- like it or not.
 * It is certainly a case of monumental stupidity and incompetence.
 *
 * You can Run `gpioinfo` at the command line to inspect the
 *  current setup -- valid for the current boot.
 * Almost unbelievable.
 *
 * This code let's you work from names like "P9_12" using
 *  the following API:
 *
 * struct gpio_pin * gpio_setup ( char * );
 * void gpio_cleanup ( struct gpio_pin * );
 * void gpio_pin_active ( struct gpio_pin * );
 * void gpio_pin_inactive ( struct gpio_pin * );
 */

#define MAXPATH	80
#define MAXNAME	20

struct gpio_pin {
	char name[MAXNAME];
	char path[MAXPATH];
	int line;
	struct gpiod_chip		    *chip;
	struct gpiod_line_settings  *set;
	struct gpiod_line_config    *lcfg;
	struct gpiod_request_config *rcfg;
	struct gpiod_line_request   *req;
};

struct gpio_pin * gpio_setup ( char * );
void gpio_cleanup ( struct gpio_pin * );
void gpio_pin_active ( struct gpio_pin * );
void gpio_pin_inactive ( struct gpio_pin * );

static void gpio_find_name ( struct gpio_pin * );

/* drives line high (LED goes on) */
void
gpio_pin_active ( struct gpio_pin *gp )
{
		int st;

		st = gpiod_line_request_set_value ( gp->req, gp->line, GPIOD_LINE_VALUE_ACTIVE);
		if ( st < 0 )
			error("Failed to set line value");
}

/* drives line low (LED goes off) */
void
gpio_pin_inactive ( struct gpio_pin *gp )
{
		int st;

		st = gpiod_line_request_set_value ( gp->req, gp->line, GPIOD_LINE_VALUE_INACTIVE);
		if ( st < 0 )
			error("Failed to set line value");
}

// static struct gpio_pin my_gpio_pin;

struct gpio_pin *
gpio_setup ( char *name )
{
	// XXX use malloc ()
	// struct gpio_pin *gp = &my_gpio_pin;
	struct gpio_pin *gp;

	gp = (struct gpio_pin *) malloc ( sizeof(struct gpio_pin) );
	if ( gp == NULL )
		error ( "malloc fails for gpio pin" );

	strncpy ( gp->name, name, MAXNAME - 1 );

	gpio_find_name ( gp );

	gp->chip = gpiod_chip_open ( gp->path );
	// printf ( "path: %08x\n", gp->chip );

	gp->set = gpiod_line_settings_new();
	// printf ( "sett: %08x\n", gp->set );
	gpiod_line_settings_set_direction ( gp->set, GPIOD_LINE_DIRECTION_OUTPUT );
	gpiod_line_settings_set_output_value ( gp->set, GPIOD_LINE_VALUE_INACTIVE );

	gp->lcfg = gpiod_line_config_new();
	if ( gpiod_line_config_add_line_settings ( gp->lcfg, &gp->line, 1, gp->set ) < 0)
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

/* In my code this almost certainly never gets called.
 */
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

/* =================================================================================== */
/* Code to find by name */

static int
is_gpiochip ( const struct dirent *entry )
{
    return strncmp(entry->d_name, "gpiochip", 8) == 0;
}

void
// find_pin_by_name ( const char *target_name, char *chip_path_out, size_t path_len, unsigned int *offset_out )
//
gpio_find_name ( struct gpio_pin *gp )
{
    struct dirent **namelist;
    int i, n, found;
	char path[MAXPATH];
	struct gpiod_chip *chip;
	int offset;

    // n = scandir("/dev", &namelist, is_gpiochip, versionsort);
	n = scandir("/dev", &namelist, is_gpiochip, alphasort);
    if (n < 0)
        error ( "scandir fails in GPIO lookup" );

    found = 0;

	/* Loop through the 4 chips */
    for ( i = 0; i < n; i++ ) {
        if ( !found ) {
            snprintf ( path, MAXPATH, "/dev/%s", namelist[i]->d_name);

            chip = gpiod_chip_open(path);
            if (chip) {
                offset = gpiod_chip_get_line_offset_from_name(chip, gp->name);
                if (offset >= 0) {
					/* Found it!  */
                    snprintf ( gp->path, MAXPATH, "%s", path);
					gp->line = offset;
                    found = 1;
                }
                gpiod_chip_close(chip);
            }
        }
        free(namelist[i]);
    }
    free(namelist);

	if ( ! found ) {
		fprintf ( stderr, "GPIO signal: %s\n", gp->name );
		error ( "Cannot find GPIO" );
	}
}

#ifdef notdef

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

int
main ( int argc, char **argv )
{
		struct gpio_pin *gp;

		gp = gpio_setup ( "P9_12" );
		// gp = gpio_setup ( "/dev/gpiochip0", 28 );

		printf ( "Blinking LED on %s -- %s line %d. Press Ctrl+C to stop.\n", gp->name, gp->path, gp->line );

		blink ( gp );

        /* Turn LED off cleanly before exiting */
		gpio_pin_inactive ( gp );
		gpio_cleanup ( gp );
}
#endif

// THE END
