/* Prototypes */

void error ( char * );
void focus_cmd ( int, char *, int );
int split ( char *, char **, int );

void focus_init ( void );
void delay_ms ( int );

// typedef unsigned int u32;

void pru_setup ( void );
void pru_cleanup ( void );
void pru_post ( int, int );

void *gpio_setup ( char * );
void gpio_pin_active ( void *gp );
void gpio_pin_inactive ( void *gp );

/* THE END */

