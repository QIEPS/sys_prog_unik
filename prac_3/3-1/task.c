#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

    int main(void)
{
  int pipefd[2];
  pid_t pid;
  const char message[] = "Hello from parent";
  char buffer[100];

  if (pipe(pipefd) == -1)
  {
    perror("pipe");
    exit(EXIT_FAILURE);
  }

  pid = fork();

  if (pid == -1)
  {
    perror("fork");
    exit(EXIT_FAILURE);
  }

  if (pid == 0)
  {
    ssize_t bytesRead;

    close(pipefd[1]);

    bytesRead = read(pipefd[0], buffer, sizeof(buffer) - 1);
    if (bytesRead == -1)
    {
      perror("read");
      close(pipefd[0]);
      exit(EXIT_FAILURE);
    }

    buffer[bytesRead] = '\0';

    if (write(STDOUT_FILENO, buffer, strlen(buffer)) == -1)
    {
      perror("write");
      close(pipefd[0]);
      exit(EXIT_FAILURE);
    }

    if (write(STDOUT_FILENO, "\n", 1) == -1)
    {
      perror("write");
      close(pipefd[0]);
      exit(EXIT_FAILURE);
    }

    close(pipefd[0]);
    exit(EXIT_SUCCESS);
  }
  else
  {
    close(pipefd[0]);

    if (write(pipefd[1], message, strlen(message)) == -1)
    {
      perror("write");
      close(pipefd[1]);
      exit(EXIT_FAILURE);
    }

    close(pipefd[1]);

    if (wait(NULL) == -1)
    {
      perror("wait");
      exit(EXIT_FAILURE);
    }
  }

  return 0;
}