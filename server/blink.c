/* blink.c -- accessory routine for the focus server.
 * 
 * Tom Trebisky  12-31-2026
 *
 * This is entirely superfluous, but was used to first test
 * gui to server interaction.
 * It expects an LED to be wired up to P9_12
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// #include <sys/socket.h>

#include <pthread.h>

#include "protos.h"

static pthread_t b_thread;
static int blink_run;

static void *
blink_thread ( void *gp )
{
    int state;
    int i;

    state = 0;
	blink_run = 0;

	for ( ;; ) {
		delay_ms ( 500 );
		if ( ! blink_run ) {
            gpio_pin_inactive ( gp );
			continue;
		}

        if ( state ) {
            state = 0;
            gpio_pin_active ( gp );
        } else {
            state = 1;
            gpio_pin_inactive ( gp );
        }
    }
}

void
blink_stop ( void )
{
		blink_run = 0;
		pthread_join ( b_thread, NULL );
}

void
blink_start ( void )
{
		blink_run = 1;
}

void
blink_init ( void )
{
		void *gp;

		gp = gpio_setup ( "P9_12" );
		pthread_create ( &b_thread, NULL, blink_thread, gp );
}

/* THE END */
