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

int client_main() {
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

/* Server implementation (originally server.c). */
#undef handle_error
#include <arpa/inet.h>
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define BUF_SIZE 64
#define PORT 8000
#define LISTEN_BACKLOG 32

#define handle_error(msg)                                                      \
  do {                                                                         \
    perror(msg);                                                               \
    exit(EXIT_FAILURE);                                                        \
  } while (0)

// Shared counters for: total # messages, and counter of clients (used for
// assigning client IDs)
int total_message_count = 0;
int client_id_counter = 1;

// Mutexs to protect above global state.
pthread_mutex_t count_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t client_id_mutex = PTHREAD_MUTEX_INITIALIZER;

struct client_info {
  int cfd;
  int client_id;
};

void *handle_client(void *arg) {
  struct client_info *client = (struct client_info *)arg;
  int cfd = client->cfd;
  int client_id = client->client_id;
  char buf[BUF_SIZE + 1];
  ssize_t num_read;

  free(client);

  // TODO: print the message received from client
  // TODO: increase total_message_count per message
  while ((num_read = read(cfd, buf, BUF_SIZE)) > 0) {
    buf[num_read] = '\0';

    pthread_mutex_lock(&count_mutex);
    total_message_count++;
    printf("Msg #%4d; Client ID %d: %s", total_message_count, client_id, buf);
    if (buf[num_read - 1] != '\n') {
      printf("\n");
    }
    fflush(stdout);
    pthread_mutex_unlock(&count_mutex);
  }

  if (num_read == -1) {
    perror("read");
  }

  if (close(cfd) == -1) {
    perror("close client socket");
  }
  printf("Ending thread for client %d\n", client_id);

  return NULL;
}

int main() {
  struct sockaddr_in addr;
  int sfd;

  sfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sfd == -1) {
    handle_error("socket");
  }

  memset(&addr, 0, sizeof(struct sockaddr_in));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(PORT);
  addr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(sfd, (struct sockaddr *)&addr, sizeof(struct sockaddr_in)) == -1) {
    handle_error("bind");
  }

  if (listen(sfd, LISTEN_BACKLOG) == -1) {
    handle_error("listen");
  }

  for (;;) {
    // TODO: create a new thread when a new connection is encountered
    // TODO: call handle_client() when launching a new thread, and provide
    // client_info
    int cfd = accept(sfd, NULL, NULL);
    if (cfd == -1) {
      if (errno == EINTR) {
        continue;
      }
      handle_error("accept");
    }

    struct client_info *client = malloc(sizeof(struct client_info));
    if (client == NULL) {
      close(cfd);
      handle_error("malloc");
    }
    client->cfd = cfd;

    pthread_mutex_lock(&client_id_mutex);
    client->client_id = client_id_counter++;
    pthread_mutex_unlock(&client_id_mutex);

    printf("New client created! ID %d on socket FD %d\n", client->client_id,
           cfd);
    fflush(stdout);

    pthread_t thread;
    int err = pthread_create(&thread, NULL, handle_client, client);
    if (err != 0) {
      fprintf(stderr, "pthread_create: %s\n", strerror(err));
      close(cfd);
      free(client);
      continue;
    }

    err = pthread_detach(thread);
    if (err != 0) {
      fprintf(stderr, "pthread_detach: %s\n", strerror(err));
    }
  }

  if (close(sfd) == -1) {
    handle_error("close");
  }

  return 0;
}
