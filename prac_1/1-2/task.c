#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
  /* ---------- Режим дочернего процесса ---------- */
  if (argc == 2)
  {
    int num = atoi(argv[1]);

    printf(
        "Дочерний процесс #%d: PID=%d, PPID=%d\n",
        num,
        getpid(),
        getppid());

    return 0;
  }

  /* ---------- Родительский процесс ---------- */
  pid_t pid;
  int status;

  for (int i = 1; i <= 3; i++)
  {
    pid = fork();

    if (pid < 0)
    {
      perror("fork");
      return 1;
    }

    if (pid == 0)
    {
      char num_str[2];
      num_str[0] = '0' + i;
      num_str[1] = '\0';

      execl("./task", "task", num_str, NULL);

      /* exec возвращается только при ошибке */
      perror("execl");
      exit(1);
    }
  }

  /* ---------- Ожидание всех дочерних процессов ---------- */
  for (int i = 0; i < 3; i++)
  {
    if (wait(&status) < 0)
    {
      perror("wait");
      return 1;
    }
  }

  printf("Все дочерние процессы завершены\n");

  return 0;
}
