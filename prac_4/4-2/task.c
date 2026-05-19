#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/mman.h>

int main(void)
{
  const char fileName[] = "input.txt";

  int fd;
  struct stat fileStat;
  char *data;
  size_t fileSize;
  size_t i;
  int count = 0;

  fd = open(fileName, O_RDONLY);
  if (fd == -1)
  {
    perror("open");
    return EXIT_FAILURE;
  }

  if (fstat(fd, &fileStat) == -1)
  {
    perror("fstat");
    close(fd);
    return EXIT_FAILURE;
  }

  fileSize = (size_t)fileStat.st_size;

  if (fileSize == 0)
  {
    printf("Count of a and A: 0\n");
    close(fd);
    return EXIT_SUCCESS;
  }

  data = mmap(NULL, fileSize, PROT_READ, MAP_PRIVATE, fd, 0);
  if (data == MAP_FAILED)
  {
    perror("mmap");
    close(fd);
    return EXIT_FAILURE;
  }

  for (i = 0; i < fileSize; i++)
  {
    if (data[i] == 'a' || data[i] == 'A')
    {
      count++;
    }
  }

  printf("Count of a and A: %d\n", count);

  if (munmap(data, fileSize) == -1)
  {
    perror("munmap");
    close(fd);
    return EXIT_FAILURE;
  }

  if (close(fd) == -1)
  {
    perror("close");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}