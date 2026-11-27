/*
Task 1 questions and answers:
1. What is the address of the server it is trying to connect to (IP address and port number)?
   Answer: 127.0.0.1 (ADDR), port 8000 (PORT).
2. Is it UDP or TCP? How do you know?
   Answer: TCP. socket() uses SOCK_STREAM, and the client calls connect().
3. The client is going to send some data to the server. Where does it get this data from? How can you tell in the code?
   Answer: From standard input (the terminal). read(STDIN_FILENO, buf, BUF_SIZE)
   reads it into buf, then write(sfd, buf, num_read) sends it to the server.
4. How does the client program end? How can you tell that in the code?
   Answer: The loop ends when read() returns 0 at end-of-file (Ctrl-D in a terminal)
   or returns 1 byte, because the loop condition requires more than 1. The client
   then closes sfd and exits successfully. If read() fails, it exits with an error.
*/

#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8000
#define BUF_SIZE 64
#define ADDR "127.0.0.1"

#define handle_error(msg)   \
    do {                    \
        perror(msg);        \
        exit(EXIT_FAILURE); \
    } while (0)

int main() {
    struct sockaddr_in addr;
    int sfd;
    ssize_t num_read;
    char buf[BUF_SIZE];

    sfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sfd == -1) {
        handle_error("socket");
    }

    memset(&addr, 0, sizeof(struct sockaddr_in));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, ADDR, &addr.sin_addr) <= 0) {
        handle_error("inet_pton");
    }

    int res = connect(sfd, (struct sockaddr *)&addr, sizeof(struct sockaddr_in));
    if (res == -1) {
        handle_error("connect");
    }

    while ((num_read = read(STDIN_FILENO, buf, BUF_SIZE)) > 1) {
        if (write(sfd, buf, num_read) != num_read) {
            handle_error("write");
        }
        printf("Just sent %zd bytes.\n", num_read);
    }

    if (num_read == -1) {
        handle_error("read");
    }

    close(sfd);
    exit(EXIT_SUCCESS);
}
