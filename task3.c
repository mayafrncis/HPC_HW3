#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define S 5

pthread_barrier_t barrier;
float temps[S];

void* sensor(void* args) {
	int id = *(int *) args;
	temps[id-1] = (float)(rand() % 400) / 10.0;
	printf("Sensor %d: %.1f\n", id, temps[id-1]);

	pthread_barrier_wait(&barrier);

	if (id == 1) {
		float sum = 0;
		for (int i = 0; i < S; i++) {
			sum += temps[i];
		}
		printf("Average temperature: %.1f\n", sum / (float) S);
	}

	return NULL;
}

int main() {
	pthread_t threads[S];
	pthread_barrier_init(&barrier, NULL, S);
	int ids[S];

	for (int i = 0; i < S; i++) {
		ids[i] = i + 1;
		if (pthread_create(&threads[i], NULL, sensor, &ids[i]) != 0) {
			perror("Thread creation");
			return 1;
		}
	}

	for (int i = 0; i < S; i++) {
		if (pthread_join(threads[i], NULL) != 0) {
			perror(Thread join");
			return 1;
		}
	}

	pthread_barrier_destroy(&barrier);

	return 0;
}
