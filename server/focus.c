/* focus.c -- application routine for the focus server.
 * 
 * Tom Trebisky  12-29-2026
 *
 * Here we have the specific code to handle requests
 *  to the focus server.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// #include <arpa/inet.h>
#include <sys/socket.h>

#include <pthread.h>

#include "protos.h"

// static char ok[] = "ok\r\n";
// This works nicely testing with telnet
static char ok[] = "ok\n";
static char err[] = "err\n";

#define MAX_WORDS   8

static void
line_cleanup ( char *line )
{
		char *p;

		for ( p=line; *p; p++ )
			if ( *p == '\r' || *p == '\n' )
				*p = '\0';
}

static void *pulse_bit;		/* Handled by PRU */
static void *dir_bit;

void
focus_init ( void )
{
		blink_init ();
		shutter_init ();

        // pulse_bit = gpio_setup ( "P8_11" );
        dir_bit = gpio_setup ( "P8_8" );

        // focus_bit = gpio_setup ( "P8_15" );
        // shutter_bit = gpio_setup ( "P8_16" );
}

void
focus_cmd ( int fd, char *line, int nn )
{
		char *wp[MAX_WORDS];
		int nw;
		int count;

		// Telnet sends us a string ending with \r\n
		// the ancient stupid 2-character line ending
		line_cleanup ( line );
		nw = split ( line, wp, MAX_WORDS );

		if ( nw < 1 ) {
			send ( fd, err, 4, 0 );
			return;
		}

		if ( strcmp ( wp[0], "halt" ) == 0 ) {
			printf ( "halt!\n" );
			pru_post ( 0, 0 );
		} else if ( strcmp ( wp[0], "runup" ) == 0 ) {
			/* + is up ?? */
			gpio_pin_active ( dir_bit );
			pru_post ( 2, 0 );
		} else if ( strcmp ( wp[0], "rundown" ) == 0 ) {
			gpio_pin_inactive ( dir_bit );
			pru_post ( 2, 0 );
		} else if ( strcmp ( wp[0], "up" ) == 0 ) {
			if ( nw != 2 ) {
				send ( fd, err, strlen(err), 0 );
				return;
			}
			// count = 1000;
			count = atoi(wp[1]);
			printf ( "Count: %d\n", count );
			/* + is up ?? */
			gpio_pin_active ( dir_bit );
			pru_post ( 1, count );

		} else if ( strcmp ( wp[0], "down" ) == 0 ) {
			if ( nw != 2 ) {
				send ( fd, err, strlen(err), 0 );
				return;
			}
			count = atoi(wp[1]);
			printf ( "Count: %d\n", count );
			gpio_pin_inactive ( dir_bit );
			pru_post ( 1, count );
		} else if ( strcmp ( wp[0], "shutter" ) == 0 ) {
			trip_shutter ();
		} else if ( strcmp ( wp[0], "focus" ) == 0 ) {
			trip_focus ();

		} else if ( strcmp ( wp[0], "blink_stop" ) == 0 ) {
			blink_stop ();
		} else if ( strcmp ( wp[0], "blink_halt" ) == 0 ) {
			blink_stop ();
		} else if ( strcmp ( wp[0], "blink_start" ) == 0 ) {
			blink_start ();
		} else {
			printf ( "Bad command: %s\n", wp[0] );
			send ( fd, err, strlen(err), 0 );
			return;
		}

		/* Use strlen, not sizeof -- sizeof includes the zero byte */
		send ( fd, ok, strlen(ok), 0 );
}

/* THE END */
