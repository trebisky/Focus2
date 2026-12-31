/* 12-30-2026
 * Tom Trebisky
 *
 * Code provided by Google AI when I asked for C code
 * list pin names for gpio devices
 * Clearly this duplicates the gpioinfo command,
 * but I wanted the code itself.
 *
 * This is number 2 of 4 "gpio demos" as I sort out
 *  how to use the gpiod interface.
 * This for gpiod v2
 *
 * Here we learn how to scan through the information on what pins
 *  are where on the 4 gpio devices we get for the BBB.
 * It is crazy that we have to do this, but the driver does a
 *  random shuffle of which gpio is 0,1,2,3 on every reboot!
 * Somebody should be punished for such stupidity,
 *   but meanwhile, we just have to learn to work with it.
 *
 * Demo 3 and 4 promise a yet better way.
 */

#include <dirent.h>
#include <gpiod.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int
is_gpiochip (const struct dirent *entry)
{
    return strncmp(entry->d_name, "gpiochip", 8) == 0;
}

int findit ( char * );

int
main(void) {
	findit ( "P8_11" );
}

int starts_with (const char *str, const char *prefix)
{
    return strncmp(str, prefix, strlen(prefix));
}

int
findit ( char *mypin )
{
    struct dirent **namelist;
    int n;

	// n = scandir("/dev", &namelist, is_gpiochip, versionsort);
	n = scandir("/dev", &namelist, is_gpiochip, alphasort);
    if (n < 0) {
        perror("scandir");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        char path[64];

        snprintf(path, sizeof(path), "/dev/%s", namelist[i]->d_name);
        free(namelist[i]);

        struct gpiod_chip *chip = gpiod_chip_open(path);
        if (!chip) {
            perror(path);
            continue;
        }

        struct gpiod_chip_info *cinfo = gpiod_chip_get_info(chip);
        size_t num_lines = gpiod_chip_info_get_num_lines(cinfo);

        printf("%s [%s] (%zu lines):\n",
               gpiod_chip_info_get_name(cinfo),
               gpiod_chip_info_get_label(cinfo),
               num_lines);

        for (size_t offset = 0; offset < num_lines; offset++) {
            struct gpiod_line_info *linfo = gpiod_chip_get_line_info(chip, offset);
            if (!linfo) continue;

            const char *name = gpiod_line_info_get_name(linfo);
            const char *consumer = gpiod_line_info_get_consumer(linfo);

			if ( starts_with ( name, mypin ) == 0 ) {
				printf ( "-- AHA -- %s %s\n", mypin, name );
			}

            printf("  line %2zu: %-15s consumer=%s\n",
                   offset,
                   name ? name : "unnamed",
                   consumer ? consumer : "unused");

            gpiod_line_info_free(linfo);
        }
        printf("\n");

        gpiod_chip_info_free(cinfo);
        gpiod_chip_close(chip);
    }
    free(namelist);
    return 0;
}

/* THE END */
