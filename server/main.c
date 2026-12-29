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

#define PORT 1776

static void run_client ( int );

int
main ( void )
{
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // 1. Create a TCP socket (AF_INET = IPv4, SOCK_STREAM = TCP)
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // 2. Allow immediate reuse of the port after server restarts
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // 3. Configure the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all network interfaces (0.0.0.0)
    server_addr.sin_port = htons(PORT);       // Convert port to network byte order

    // 4. Bind the socket to the IP and port
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // 5. Mark the socket as passive to listen for incoming connections
    if (listen(server_fd, SOMAXCONN) < 0) {
        perror("listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("TCP server listening on port %d...\n", PORT);

    // 6. Accept and handle clients sequentially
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

    close(server_fd);
    return 0;
}

#define BUFFER_SIZE 1024

void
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

/* THE END */
