#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>

int main(void)
{
  const char fifoName[] = "myfifo";
  const char message[] = "Hello from FIFO";
  char buffer[100];

  pid_t pid;

  if (mkfifo(fifoName, 0666) == -1)
  {
    perror("mkfifo");
    exit(EXIT_FAILURE);
  }

  pid = fork();

  if (pid == -1)
  {
    perror("fork");
    unlink(fifoName);
    exit(EXIT_FAILURE);
  }

  if (pid == 0)
  {
    int readFd;
    ssize_t bytesRead;

    readFd = open(fifoName, O_RDONLY);
    if (readFd == -1)
    {
      perror("open for read");
      exit(EXIT_FAILURE);
    }

    bytesRead = read(readFd, buffer, sizeof(buffer) - 1);
    if (bytesRead == -1)
    {
      perror("read");
      close(readFd);
      exit(EXIT_FAILURE);
    }

    buffer[bytesRead] = '\0';

    if (write(STDOUT_FILENO, buffer, strlen(buffer)) == -1)
    {
      perror("write to stdout");
      close(readFd);
      exit(EXIT_FAILURE);
    }

    if (write(STDOUT_FILENO, "\n", 1) == -1)
    {
      perror("write newline");
      close(readFd);
      exit(EXIT_FAILURE);
    }

    if (close(readFd) == -1)
    {
      perror("close readFd");
      exit(EXIT_FAILURE);
    }

    exit(EXIT_SUCCESS);
  }
  else
  {
    int writeFd;

    writeFd = open(fifoName, O_WRONLY);
    if (writeFd == -1)
    {
      perror("open for write");
      unlink(fifoName);
      exit(EXIT_FAILURE);
    }

    if (write(writeFd, message, strlen(message)) == -1)
    {
      perror("write to fifo");
      close(writeFd);
      unlink(fifoName);
      exit(EXIT_FAILURE);
    }

    if (close(writeFd) == -1)
    {
      perror("close writeFd");
      unlink(fifoName);
      exit(EXIT_FAILURE);
    }

    if (wait(NULL) == -1)
    {
      perror("wait");
      unlink(fifoName);
      exit(EXIT_FAILURE);
    }

    if (unlink(fifoName) == -1)
    {
      perror("unlink");
      exit(EXIT_FAILURE);
    }
  }

  return 0;
}