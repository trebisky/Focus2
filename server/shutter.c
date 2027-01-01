/* shutter.c -- handle independent requests for
 *    shutter and focus
 *
 * Tom Trebisky  12-31-2026
 *
 * Most often the shutter is tripped during a stacking sequence.
 * This handles single events from a GUI button push.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <pthread.h>
#include <semaphore.h>

#include "protos.h"

static pthread_t s_thread;
static sem_t shutter_sem;

static void *shutter_thread ( void * );

void *focus_bit;
void *shutter_bit;

void
shutter_init ( void )
{
		// Initialize unnamed semaphore:
		// 2nd arg = 0 (shared between threads of the same process)
		// 3rd arg = 0 (initial value 0 so waiter blocks until signaled)
		if ( sem_init ( &shutter_sem, 0, 0) != 0 )
			error("sem_init failed");

		pthread_create ( &s_thread, NULL, shutter_thread, NULL );
}

static enum shutter_task { IDLE, SHUTTER, FOCUS } task;

// For the shutter, experiment shows:
// 100 ms duration works less than half the time.
// 250 ms duration works almost all the time.
// so we use a 500 ms pulse

static void *
shutter_thread ( void *bogus )
{
        focus_bit = gpio_setup ( "P8_15" );
        shutter_bit = gpio_setup ( "P8_16" );
		gpio_pin_inactive ( focus_bit );
		gpio_pin_inactive ( shutter_bit );

		for ( ;; ) {
			printf ( "Shutter wait\n" );
			sem_wait ( &shutter_sem );
			printf ( "Shutter go\n" );
			if ( task == SHUTTER ) {
				gpio_pin_active ( shutter_bit );
				delay_ms ( 500 );
				gpio_pin_inactive ( shutter_bit );
				task = IDLE;
				printf ( "Shutter done\n" );
			}
			if ( task == FOCUS ) {
				gpio_pin_active ( focus_bit );
				delay_ms ( 500 );
				gpio_pin_inactive ( focus_bit );
				task = IDLE;
				printf ( "Focus done\n" );
			}
		}
}

/* The pthread semaphore works great.
 * We initialize it with a value of 0
 * "wait" waits for it to become non-zero
 * "post" increments it to become 1
 * "wait" then decrements it to 0 again (and goes)
 */

void
trip_shutter ( void )
{
		task = SHUTTER;
		sem_post ( &shutter_sem );
}

/* The lenses I use don't do autofocus, but we have this here
 * in case we someday use an autofocus macro lens.
 */
void
trip_focus ( void )
{
		task = FOCUS;
		sem_post ( &shutter_sem );
}

/* THE END */
