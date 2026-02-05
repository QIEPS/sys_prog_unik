#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <stdio.h> // только для perror
#include <errno.h>

#define BUF_SIZE 256

int main(void)
{
  int fd;
  char buf[BUF_SIZE];
  ssize_t bytes;

  /* ---------- 1. Создание numbers.txt ---------- */
  fd = open("numbers.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);
  if (fd < 0)
  {
    perror("open numbers.txt");
    return 1;
  }

  for (int i = 1; i <= 100; i++)
  {
    int len = 0;
    int n = i;
    char tmp[16];

    /* перевод числа в строку */
    do
    {
      tmp[len++] = '0' + (n % 10);
      n /= 10;
    } while (n > 0);

    /* реверс */
    for (int j = 0; j < len / 2; j++)
    {
      char c = tmp[j];
      tmp[j] = tmp[len - j - 1];
      tmp[len - j - 1] = c;
    }

    tmp[len++] = '\n';

    if (write(fd, tmp, len) != len)
    {
      perror("write numbers.txt");
      close(fd);
      return 1;
    }
  }

  close(fd);

  /* ---------- 2. Чтение и подсчёт суммы ---------- */
  fd = open("numbers.txt", O_RDONLY);
  if (fd < 0)
  {
    perror("open numbers.txt for read");
    return 1;
  }

  int sum = 0;
  int current = 0;

  while ((bytes = read(fd, buf, BUF_SIZE)) > 0)
  {
    for (ssize_t i = 0; i < bytes; i++)
    {
      if (buf[i] >= '0' && buf[i] <= '9')
      {
        current = current * 10 + (buf[i] - '0');
      }
      else if (buf[i] == '\n')
      {
        sum += current;
        current = 0;
      }
    }
  }

  if (bytes < 0)
  {
    perror("read numbers.txt");
    close(fd);
    return 1;
  }

  close(fd);

  /* ---------- 3. Запись суммы в sum.txt ---------- */
  fd = open("sum.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);
  if (fd < 0)
  {
    perror("open sum.txt");
    return 1;
  }

  char sum_buf[32];
  int len = 0;
  int n = sum;

  do
  {
    sum_buf[len++] = '0' + (n % 10);
    n /= 10;
  } while (n > 0);

  for (int i = 0; i < len / 2; i++)
  {
    char c = sum_buf[i];
    sum_buf[i] = sum_buf[len - i - 1];
    sum_buf[len - i - 1] = c;
  }

  sum_buf[len++] = '\n';

  if (write(fd, sum_buf, len) != len)
  {
    perror("write sum.txt");
    close(fd);
    return 1;
  }

  close(fd);

  return 0;
}
