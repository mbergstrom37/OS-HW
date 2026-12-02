#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <semaphore.h>
#include <pthread.h>

sem_t sem1;
sem_t sem2;
sem_t sem3;

void* threadFunc(void* arg) {
	int work = 10;
	char* id = (char*)arg;

	while(work > 0) {
		sem_wait(&sem1);
		work--;
		printf("id: %c, work: %d\n", *id, work);
		sem_post(&sem1);
	}

	pthread_exit(NULL);

	return NULL;
}

int main() {
	// Set seed
	srand(time(NULL));

	// Initialize semaphores
	sem_init(&sem1, 0, 1);
	sem_init(&sem2, 0, 1);
	sem_init(&sem3, 0, 1);

	// Declare threads
	pthread_t tid1, tid2, tid3, tid4, tid5;

	// make an array of ids
	char ids[] = {'A', 'B', 'C', 'D', 'E'};

	// Create threads
	pthread_create(&tid1, NULL, threadFunc, (void*)&ids[0]);
	pthread_create(&tid2, NULL, threadFunc, (void*)&ids[1]);
	pthread_create(&tid3, NULL, threadFunc, (void*)&ids[2]);
	pthread_create(&tid4, NULL, threadFunc, (void*)&ids[3]);
	pthread_create(&tid5, NULL, threadFunc, (void*)&ids[4]);

	// Wait for threads to finish
	pthread_join(tid1, NULL);
	pthread_join(tid2, NULL);
	pthread_join(tid3, NULL);
	pthread_join(tid4, NULL);
	pthread_join(tid5, NULL);

	return 0;
}
