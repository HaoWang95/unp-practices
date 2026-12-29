#include <arpa/inet.h>
#include <asm-generic/socket.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER 256
int main(int argc, char **argv) {
  int sockfd;
  char sendline[BUFFER];
  struct sockaddr_in servaddr;

  if (argc != 2) {
    // use perror instead
    fprintf(stderr, "Usage: server.out <IPaddress>\n");
  }

  /* Create the TCP socket */
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    // use perror instead
    fprintf(stderr, "Error when creating socket\n");
  }

  /* Allow port reuse */
  int opt = 1;
  setsockopt(sockfd, SOL_SOCKET, SO_REUSEPORT, &opt, sizeof(opt));

  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);

  /* binb */
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("bind");
    close(sockfd);
    return EXIT_FAILURE;
  }

  /* Listen */
  if (listen(sockfd, 20) < 0) {
    perror("listen");
    close(sockfd);
    return EXIT_FAILURE;
  }

  printf("[info] Daytime server is listening on port %d\n", PORT);
  int client_fd;

  while (1) {
    /* Configure client conn info */
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);

    char client_ip[INET_ADDRSTRLEN];
    char client_hostname[NI_MAXHOST];

    client_fd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd < 0) {
      perror("accept");
      continue;
    }

    /* Get client ip addr */
    inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));

    /* Resolve client hostname */
    int result = getnameinfo((struct sockaddr *)&client_addr, client_len,
                             client_hostname, sizeof(client_hostname), NULL, 0,
                             NI_NAMEREQD);
    if (result != 0) {
      snprintf(client_hostname, sizeof(client_hostname), "unknown");
    }

    printf("[info] Client connected: %s (%s:%u), fd=%d\n", client_hostname,
           client_ip, ntohs(client_addr.sin_port), client_fd);
    time_t now = time(NULL);
    snprintf(sendline, sizeof(sendline), "%s", ctime(&now));

    if (send(client_fd, sendline, strlen(sendline), MSG_NOSIGNAL) < 0) {
      perror("send");
    }
    /* close the client connection */
    close(client_fd);
  }
  close(sockfd);
  return EXIT_SUCCESS;
}
