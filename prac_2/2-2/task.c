#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define THREAD_COUNT 5
#define INCREMENTS 1000

// Глобальная переменная
int counter = 0;

// Mutex
pthread_mutex_t counter_mutex;

// Потоковая функция (с использованием мьютекса)
void *thread_func_mutex(void *arg)
{
  for (int i = 0; i < INCREMENTS; i++)
  {
    pthread_mutex_lock(&counter_mutex);
    counter++;
    pthread_mutex_unlock(&counter_mutex);
  }
  pthread_exit(NULL);
}

// Потоковая функция (без мьютекса)
void *thread_func_nomutex(void *arg)
{
  for (int i = 0; i < INCREMENTS; i++)
  {
    counter++; // race condition возможен
  }
  pthread_exit(NULL);
}

int main(void)
{
  pthread_t threads[THREAD_COUNT];
  int i;

  printf("=== Режим без мьютекса ===\n");
  counter = 0;

  // Создание потоков без мьютекса
  for (i = 0; i < THREAD_COUNT; i++)
  {
    if (pthread_create(&threads[i], NULL, thread_func_nomutex, NULL) != 0)
    {
      perror("pthread_create");
      return 1;
    }
  }

  for (i = 0; i < THREAD_COUNT; i++)
  {
    pthread_join(threads[i], NULL);
  }

  printf("Результат без мьютекса: counter = %d (ожидается < %d из-за race condition)\n",
         counter, THREAD_COUNT * INCREMENTS);

  printf("\n=== Режим с мьютексом ===\n");
  counter = 0;
  pthread_mutex_init(&counter_mutex, NULL);

  // Создание потоков с мьютексом
  for (i = 0; i < THREAD_COUNT; i++)
  {
    if (pthread_create(&threads[i], NULL, thread_func_mutex, NULL) != 0)
    {
      perror("pthread_create");
      return 1;
    }
  }

  for (i = 0; i < THREAD_COUNT; i++)
  {
    pthread_join(threads[i], NULL);
  }

  printf("Результат с мьютексом: counter = %d (ожидается %d)\n",
         counter, THREAD_COUNT * INCREMENTS);

  pthread_mutex_destroy(&counter_mutex);

  return 0;
}
