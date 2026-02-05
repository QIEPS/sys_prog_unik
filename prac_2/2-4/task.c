#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

int main(void)
{
  int fd = open("nonexistent.txt", O_RDONLY);
  if (fd < 0)
  {
    perror("open");
    return 1;
  }

  close(fd);
  return 0;
}
