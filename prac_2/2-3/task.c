#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

volatile sig_atomic_t stop = 0;

// Обработчик сигнала SIGINT
void handle_sigint(int signum)
{
  const char msg[] = "Caught SIGINT\n";
  write(STDOUT_FILENO, msg, sizeof(msg) - 1);
  stop = 1;
}

int main(void)
{
  // Настройка обработчика сигнала
  if (signal(SIGINT, handle_sigint) == SIG_ERR)
  {
    perror("signal");
    return 1;
  }

  while (!stop)
  {
    const char msg[] = "Working...\n";
    write(STDOUT_FILENO, msg, sizeof(msg) - 1);
    sleep(1);
  }

  return 0;
}
