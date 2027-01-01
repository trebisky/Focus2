/* Prototypes */

// typedef unsigned int u32;

void error ( char * );
void focus_cmd ( int, char *, int );
int split ( char *, char **, int );

void focus_init ( void );
void delay_ms ( int );

void shutter_init ( void );
void trip_shutter ( void );
void trip_focus ( void );

void blink_init ( void );
void blink_start ( void );
void blink_stop ( void );

void pru_setup ( void );
void pru_cleanup ( void );
void pru_post ( int, int );

struct gpio_pin *gpio_setup ( char * );
void gpio_pin_active ( struct gpio_pin *gp );
void gpio_pin_inactive ( struct gpio_pin *gp );

/* THE END */

