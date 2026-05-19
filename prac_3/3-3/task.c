#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 100

void run_server(void)
{
  int serverSocket;
  int clientSocket;
  struct sockaddr_in serverAddress;
  struct sockaddr_in clientAddress;
  socklen_t clientAddressSize;
  const char message[] = "Hello from server";

  serverSocket = socket(AF_INET, SOCK_STREAM, 0);
  if (serverSocket == -1)
  {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  memset(&serverAddress, 0, sizeof(serverAddress));

  serverAddress.sin_family = AF_INET;
  serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");
  serverAddress.sin_port = htons(PORT);

  if (bind(serverSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress)) == -1)
  {
    perror("bind");
    close(serverSocket);
    exit(EXIT_FAILURE);
  }

  if (listen(serverSocket, 1) == -1)
  {
    perror("listen");
    close(serverSocket);
    exit(EXIT_FAILURE);
  }

  clientAddressSize = sizeof(clientAddress);

  clientSocket = accept(serverSocket, (struct sockaddr *)&clientAddress, &clientAddressSize);
  if (clientSocket == -1)
  {
    perror("accept");
    close(serverSocket);
    exit(EXIT_FAILURE);
  }

  if (send(clientSocket, message, strlen(message), 0) == -1)
  {
    perror("send");
    close(clientSocket);
    close(serverSocket);
    exit(EXIT_FAILURE);
  }

  close(clientSocket);
  close(serverSocket);
}

void run_client(void)
{
  int clientSocket;
  struct sockaddr_in serverAddress;
  char buffer[BUFFER_SIZE];
  ssize_t bytesReceived;

  clientSocket = socket(AF_INET, SOCK_STREAM, 0);
  if (clientSocket == -1)
  {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  memset(&serverAddress, 0, sizeof(serverAddress));

  serverAddress.sin_family = AF_INET;
  serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");
  serverAddress.sin_port = htons(PORT);

  if (connect(clientSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress)) == -1)
  {
    perror("connect");
    close(clientSocket);
    exit(EXIT_FAILURE);
  }

  bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
  if (bytesReceived == -1)
  {
    perror("recv");
    close(clientSocket);
    exit(EXIT_FAILURE);
  }

  buffer[bytesReceived] = '\0';

  if (write(STDOUT_FILENO, buffer, strlen(buffer)) == -1)
  {
    perror("write");
    close(clientSocket);
    exit(EXIT_FAILURE);
  }

  if (write(STDOUT_FILENO, "\n", 1) == -1)
  {
    perror("write");
    close(clientSocket);
    exit(EXIT_FAILURE);
  }

  close(clientSocket);
}

int main(int argc, char *argv[])
{
  if (argc != 2)
  {
    write(STDOUT_FILENO, "Usage: ./task server|client\n", 28);
    return EXIT_FAILURE;
  }

  if (strcmp(argv[1], "server") == 0)
  {
    run_server();
  }
  else if (strcmp(argv[1], "client") == 0)
  {
    run_client();
  }
  else
  {
    write(STDOUT_FILENO, "Usage: ./task server|client\n", 28);
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}