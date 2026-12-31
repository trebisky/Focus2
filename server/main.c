/* Main routine for the focus server.
 * 
 * Tom Trebisky  12-29-2026
 *
 * This routine is by and large the standard boilerplate
 *  needed to start any TCP server on a linux system.
 * Some support routine (split) are also added.
 *
 * The code was suggested by Google AI and works fine.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <arpa/inet.h>
#include <sys/socket.h>

#include "protos.h"

/* Notes on bits --
 *
 *  P8_11 is motor pulse (handled by PRU)
 *	P8_8 is the direction bit
 *  P8_15 is camera focus
 *  P8_16 is camera shutter
 */

#define PORT 1776

static void run_client ( int );
static int net_server_init ( void );
static void net_server_run ( int );

void
error ( char *msg )
{
    fprintf ( stderr, "%s\n", msg );
	perror ( msg );
    exit ( 1 );
}

int
main ( int argc, char **argv )
{
		int server_fd;

		pru_setup ();
		focus_init ();

		server_fd = net_server_init ();
		net_server_run ( server_fd );
}

int
net_server_init ( void )
{
    struct sockaddr_in server_addr;
    int server_fd;

    // 1. Create a TCP socket (AF_INET = IPv4, SOCK_STREAM = TCP)
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        error("socket failed");

    // 2. Allow immediate reuse of the port after server restarts
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        close(server_fd);
        error("setsockopt failed");
    }

    // 3. Configure the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all network interfaces (0.0.0.0)
    server_addr.sin_port = htons(PORT);       // Convert port to network byte order

    // 4. Bind the socket to the IP and port
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        close(server_fd);
        error("bind failed");
    }

    // 5. Mark the socket as passive to listen for incoming connections
    if (listen(server_fd, SOMAXCONN) < 0) {
        close(server_fd);
        error("listen failed");
    }

    printf("TCP server listening on port %d...\n", PORT);

	return server_fd;
}

static void
net_server_run ( int server_fd )
{
	int client_fd;
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);

	for ( ;; ) {
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept failed");
            continue;
        }

        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));
        printf("Client connected: %s:%d\n", client_ip, ntohs(client_addr.sin_port));

        // Read data from client and echo it back until client disconnects
		run_client ( client_fd );

        printf("Client disconnected.\n");
        close(client_fd);
    }
}

#define BUFFER_SIZE 1024

static void
run_client ( int fd )
{
		char buffer[BUFFER_SIZE];
        ssize_t nn;

        while ( (nn = recv( fd, buffer, sizeof(buffer) - 1, 0)) > 0) {
            buffer[nn] = '\0';
            // printf("Received (%d): %s", nn, buffer);
			focus_cmd ( fd, buffer, nn );
        }
}

/* split a string in place.
 * tosses nulls into string, trashing it.
 */
int
split ( char *buf, char **bufp, int max )
{
    int i;
    char *p;

    p = buf;
    for ( i=0; i<max; ) {
    while ( *p && (*p == ' ' || *p == '\t') )
        p++;
    if ( ! *p )
        break;
    bufp[i++] = p;
    while ( *p && *p != ' ' && *p != '\t' )
        p++;
    if ( ! *p )
        break;
    *p++ = '\0';
    }

    return i;
}

void
delay_ms ( int ms )
{
        usleep ( ms * 1000 );
}

/* THE END */
