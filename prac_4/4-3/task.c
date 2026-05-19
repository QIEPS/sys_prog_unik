#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <time.h>
#include <sys/stat.h>
#include <limits.h>

static volatile sig_atomic_t running = 1;

void handle_signal(int signalNumber)
{
  (void)signalNumber;
  running = 0;
}

int write_log(const char *logPath, const char *message)
{
  int fd;

  fd = open(logPath, O_WRONLY | O_CREAT | O_APPEND, 0644);
  if (fd == -1)
  {
    return -1;
  }

  if (write(fd, message, strlen(message)) == -1)
  {
    close(fd);
    return -1;
  }

  if (close(fd) == -1)
  {
    return -1;
  }

  return 0;
}

int main(void)
{
  pid_t pid;
  char currentDir[PATH_MAX];
  char logPath[PATH_MAX];
  struct sigaction sa;

  if (getcwd(currentDir, sizeof(currentDir)) == NULL)
  {
    perror("getcwd");
    return EXIT_FAILURE;
  }

  snprintf(logPath, sizeof(logPath), "%s/daemon.log", currentDir);

  pid = fork();

  if (pid == -1)
  {
    perror("fork");
    return EXIT_FAILURE;
  }

  if (pid > 0)
  {
    printf("Daemon started. PID: %d\n", pid);
    printf("Log file: %s\n", logPath);
    return EXIT_SUCCESS;
  }

  if (setsid() == -1)
  {
    perror("setsid");
    return EXIT_FAILURE;
  }

  if (chdir("/") == -1)
  {
    perror("chdir");
    return EXIT_FAILURE;
  }

  umask(0);

  memset(&sa, 0, sizeof(sa));
  sa.sa_handler = handle_signal;

  if (sigaction(SIGTERM, &sa, NULL) == -1)
  {
    perror("sigaction");
    return EXIT_FAILURE;
  }

  if (sigaction(SIGINT, &sa, NULL) == -1)
  {
    perror("sigaction");
    return EXIT_FAILURE;
  }

  close(STDIN_FILENO);
  close(STDOUT_FILENO);
  close(STDERR_FILENO);

  write_log(logPath, "Daemon started\n");

  while (running)
  {
    time_t now;
    struct tm *timeInfo;
    char buffer[100];

    now = time(NULL);
    timeInfo = localtime(&now);

    if (timeInfo != NULL)
    {
      strftime(buffer, sizeof(buffer), "Current time: %Y-%m-%d %H:%M:%S\n", timeInfo);
      write_log(logPath, buffer);
    }

    sleep(5);
  }

  write_log(logPath, "Daemon stopped\n");

  return EXIT_SUCCESS;
}