#include <arpa/inet.h>
#include <netinet/in.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER 256

int main(int argc, char *argv[]) {
  int sockfd;
  struct sockaddr_in servaddr;
  char recvlines[BUFFER];
  size_t recvbytes;

  if (argc != 2) {
    fprintf(stderr, "Usage: %s <IPAddress>\n", argv[0]);
    return EXIT_FAILURE;
  }

  /* Create socket */
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }

  printf("[info] Client socket created successfully.\n");

  /* Configure server addr */
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  printf("[info] Server family configured.\n");

  if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) != 1) {
    fprintf(stderr, "Invalid IP addr\n");
    close(sockfd);
    return EXIT_FAILURE;
  }
  printf("[info] Server addr is valid ip\n");

  /* Connect to server */

  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    close(sockfd);
    return EXIT_FAILURE;
  }
  printf("[info] Connection established successfully\n");
  /* Recv server response until connection closes */
  while ((recvbytes = recv(sockfd, recvlines, sizeof(recvlines) - 1, 0)) > 0) {
    recvlines[recvbytes] = '\0';
    printf("Received from server: %s\n", recvlines);
  }
  if (recvbytes < 0) {
    perror("recv");
    close(sockfd);
    return EXIT_FAILURE;
  }

  close(sockfd);
  return EXIT_SUCCESS;
}
