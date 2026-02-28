#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define P 6
#define R 10

int rolls[P];
int wins[P] = {0};
pthread_barrier_t barrier;

void* player(void* arg) {
	int id = *(int *) arg;

	for(int i = 0; i < R; i++) {
		rolls[id - 1] = rand() % 6 + 1;

		printf("Player %d rolles a %d\n", id, rolls[id - 1]);

		pthread_barrier_wait(&barrier);

		if (id == 1) {
			int max = 0;
			int winner = 0;

			for (int j = 0; j < P; j++) {
				if (rolls[j] > max) {
					max = rolls[j];
					winner = j;
				}
			}
			wins[winner]++;
			printf("Player %d won round %d\n", winner + 1, i + 1);
			printf("\n");
		}

		pthread_barrier_wait(&barrier);
	}

	return NULL;
}


int main() {
	pthread_barrier_init(&barrier, NULL, P);
	pthread_t threads[P];
	int ids[P];
	for (int i = 0; i < P; i++) {
		ids[i] = i + 1;
		if (pthread_create(&threads[i], NULL, player, &ids[i]) != 0) {
			perror("Thread creation");
			return 1;
		}
	}

	for (int i = 0; i < P; i++) {
		if (pthread_join(threads[i], NULL) != 0) {
			perror("Thread join");
			return 1;
		}
	}

	pthread_barrier_destroy(&barrier);

	printf("Total wins for each player:\n");
	for (int i = 0; i < P; i++) {
		printf("Player %d: %d\n", i + 1, wins[i]);
	}

	return 0;
}
