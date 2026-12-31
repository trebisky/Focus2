/* 12-30-2026
 *  Tom Trebisky
 *
 * This is number 3 of 4 "gpio demos" as I sort out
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
 * Demo 4 packages this method into a working blink demo
 */

// #define _GNU_SOURCE
#include <dirent.h>
#include <gpiod.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int
is_gpiochip ( const struct dirent *entry )
{
    return strncmp(entry->d_name, "gpiochip", 8) == 0;
}

int
find_pin_by_name ( const char *target_name, char *chip_path_out, size_t path_len, unsigned int *offset_out )
{
    struct dirent **namelist;
    // int n = scandir("/dev", &namelist, is_gpiochip, versionsort);
    int n = scandir("/dev", &namelist, is_gpiochip, alphasort);

    if (n < 0) {
        perror("scandir");
        return -1;
    }

    int found = 0;

    for (int i = 0; i < n; i++) {
        if (!found) {
            char path[64];
            snprintf(path, sizeof(path), "/dev/%s", namelist[i]->d_name);

            struct gpiod_chip *chip = gpiod_chip_open(path);
            if (chip) {
                int offset = gpiod_chip_get_line_offset_from_name(chip, target_name);
                if (offset >= 0) {
                    snprintf(chip_path_out, path_len, "%s", path);
                    *offset_out = (unsigned int)offset;
                    found = 1;
                }
                gpiod_chip_close(chip);
            }
        }
        free(namelist[i]);
    }
    free(namelist);

    return found ? 0 : -1;
}

int 
main ( int argc, char *argv[] )
{
    const char *pin_name = (argc > 1) ? argv[1] : "P9_12";
    char chip_path[64];
    unsigned int offset;

    if (find_pin_by_name(pin_name, chip_path, sizeof(chip_path), &offset) == 0) {
        printf("Found %s -> %s, line offset %u\n", pin_name, chip_path, offset);
    } else {
        fprintf(stderr, "Pin '%s' not found on any gpiochip\n", pin_name);
        return 1;
    }

    return 0;
}

/* THE END */
