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
blink_halt ( void )
{
		blink_run = 0;
		pthread_join ( b_thread, NULL );
}

void
focus_init ( void )
{
		void *gp;

		gp = gpio_setup ( "P9_12" );
		pthread_create ( &b_thread, NULL, blink_thread, gp );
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
			pru_post ( 2, 0 );
		} else if ( strcmp ( wp[0], "rundown" ) == 0 ) {
			pru_post ( 2, 0 );
		} else if ( strcmp ( wp[0], "up" ) == 0 ) {
			if ( nw != 2 ) {
				send ( fd, err, strlen(err), 0 );
				return;
			}
			// count = 1000;
			count = atoi(wp[1]);
			printf ( "Count: %d\n", count );
			pru_post ( 1, count );

		} else if ( strcmp ( wp[0], "down" ) == 0 ) {
			if ( nw != 2 ) {
				send ( fd, err, strlen(err), 0 );
				return;
			}
			count = atoi(wp[1]);
			printf ( "Count: %d\n", count );
			pru_post ( 1, count );
		} else if ( strcmp ( wp[0], "blink_stop" ) == 0 ) {
			blink_run = 0;
		} else if ( strcmp ( wp[0], "blink_halt" ) == 0 ) {
			blink_run = 0;
		} else if ( strcmp ( wp[0], "blink_start" ) == 0 ) {
			blink_run = 1;
		} else {
			printf ( "Bad command: %s\n", wp[0] );
			send ( fd, err, strlen(err), 0 );
			return;
		}

		/* Use strlen, not sizeof -- sizeof includes the zero byte */
		send ( fd, ok, strlen(ok), 0 );
}

/* THE END */
