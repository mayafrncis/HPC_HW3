#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define N 5
pthread_barrier_t barrier;

void* player(void* args) {
	int id = *(int *) args;
	printf("Player %d is getting ready\n", id);
	sleep(15);

	pthread_barrier_wait(&barrier);

	printf("Game started!\n");

	return NULL;
}


int main() {
	int id[N];
	pthread_t threads[N];

	pthread_barrier_init(&barrier, NULL, N);

	for (int i = 0; i < N; i++) {
		id[i]= i + 1;
		if (pthread_create(&threads[i], NULL, player, &id[i]) != 0) {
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

	pthread_barrier_destroy(&barrier);
	return 0;
}
