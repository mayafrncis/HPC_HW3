#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define N 5

pthread_barrier_t barrier1, barrier2, barrier3;

void* worker(void* arg) {
	int id = *(int *) arg;
	printf("Thread %d is in stage 1\n", id);
	sleep(5); //simulating some work

	pthread_barrier_wait(&barrier1);

	printf("Thread %d is in stage 2\n", id);
	sleep(5);

	pthread_barrier_wait(&barrier2);

	printf("Thread %d is in stage 3\n", id);
        sleep(5);
	pthread_barrier_wait(&barrier3);

	return NULL;
}


int main() {
	pthread_t threads[N];
	pthread_barrier_init(&barrier1, NULL, N);
	pthread_barrier_init(&barrier2, NULL, N);
	pthread_barrier_init(&barrier3, NULL, N);

	int ids[N];

	for (int i = 0; i < N; i++) {
		ids[i] = i + 1;
		if (pthread_create(&threads[i], NULL, worker, &ids[i]) != 0) {
			perror("Thread creation");
			return 1;
		}
	}

	for (int i = 0; i < N; i++) {
		if (pthread_join(threads[i], NULL) != 0) {
			perror("Thread join");
			return 1;
		}
	}
	pthread_barrier_destroy(&barrier1);
	pthread_barrier_destroy(&barrier2);
	pthread_barrier_destroy(&barrier3);
}
