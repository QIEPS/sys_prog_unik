#include <stdio.h>
#include <stdlib.h>

int main(void)
{
  int *numbers;
  int *sum;
  int i;

  numbers = malloc(50 * sizeof(int));
  if (numbers == NULL)
  {
    perror("malloc");
    return EXIT_FAILURE;
  }

  for (i = 0; i < 50; i++)
  {
    numbers[i] = i + 1;
  }

  numbers = realloc(numbers, 100 * sizeof(int));
  if (numbers == NULL)
  {
    perror("realloc");
    return EXIT_FAILURE;
  }

  for (i = 50; i < 100; i++)
  {
    numbers[i] = i + 1;
  }

  sum = calloc(1, sizeof(int));
  if (sum == NULL)
  {
    perror("calloc");
    free(numbers);
    return EXIT_FAILURE;
  }

  for (i = 0; i < 100; i++)
  {
    *sum += numbers[i];
  }

  printf("Sum: %d\n", *sum);

  free(numbers);
  free(sum);

  return EXIT_SUCCESS;
}