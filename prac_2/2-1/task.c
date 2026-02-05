#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define THREAD_COUNT 4

void *thread_func(void *arg)
{
  int id = *(int *)arg;

  for (int i = 1; i <= 5; i++)
  {
    printf("Поток %d: %d\n", id, i);
    sleep(1);
  }

  pthread_exit(NULL);
}

int main(void)
{
  pthread_t threads[THREAD_COUNT];
  int thread_ids[THREAD_COUNT];

  for (int i = 0; i < THREAD_COUNT; i++)
  {
    thread_ids[i] = i + 1;

    if (pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]) != 0)
    {
      perror("pthread_create");
      return 1;
    }
  }

  for (int i = 0; i < THREAD_COUNT; i++)
  {
    if (pthread_join(threads[i], NULL) != 0)
    {
      perror("pthread_join");
      return 1;
    }
  }

  printf("Все потоки завершены\n");

  return 0;
}
