#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <semaphore.h>
#include <pthread.h>
#include <unistd.h>

sem_t sem[3];

int min(int a, int b) {
	if(a < b) {
		return a;
	}
	return b;
}

int max(int a, int b) {
	if(a > b) {
		return a;
	}
	return b;
}

void* threadFunc(void* arg) {
	int work = 10;
	char* id = (char*)arg;

	while(work > 0) {
		long nsec;
		struct timespec req = {
			.tv_sec = 0,
			.tv_nsec = (long)rand() % 10000001L
		};
		int num_sems = (rand() % 3) + 1;
		switch(num_sems) {
			case 1: {
				int i = rand() % 3;
				while(sem_trywait(&sem[i]) != 0);
				printf("%c>%d 1\n", *id, i);
				
				printf("%c has %d left\n", *id, work);
				
				work--;
				
				printf("%c<%d 1\n", *id, i);
				sem_post(&sem[i]);
				//nsec = (long)rand() % 10000001L;
				//struct timespec req = {0, nsec};
				//nanosleep(&req, NULL);
				break;
			}
			case 2: {
				int i1 = rand() % 3;
				int i2 = rand() % 2;

				if(i2 >= i1) {
					i2++;
				}
				while(1) {
					while(sem_trywait(&sem[min(i1, i2)]) != 0);
					printf("%c>%d 2\n", *id, min(i1, i2));
					
					if(sem_trywait(&sem[max(i1, i2)]) == 0) {
						printf("%c>%d 2\n", *id, max(i1, i2));
						
						printf("%c has %d left\n", *id, work);
						
						work--;
						printf("%c<%d 2\n", *id, min(i1, i2));
						
						sem_post(&sem[min(i1, i2)]);
						printf("%c<%d 2\n", *id, max(i1, i2));
						
						sem_post(&sem[max(i1, i2)]);
						//nsec = (long)rand() % 10000001L;
						//struct timespec req = {0, nsec};
						//nanosleep(&req, NULL);
						break;
					}
					else {
						printf("%c<%d 2\n", *id, min(i1, i2));
						
						sem_post(&sem[min(i1, i2)]);
						//nsec = (long)rand() % 10000001L;
						//struct timespec req = {0, nsec};
						//nanosleep(&req, NULL);
					}
				}
				break;
			}
			case 3: {
				int isUsed[] = {0, 0, 0};
				while(isUsed[0] == 0 || isUsed[1] == 0 || isUsed[2] == 0) {
					for(int i = 0; i < 3; i++) {
						if(sem_trywait(&sem[i]) == 0) {
							printf("%c>%d 3\n", *id, i);
							
							isUsed[i] = 1;
						}
					}
					if(isUsed[0] == 1 && isUsed[1] == 1 && isUsed[2] == 1) {
						printf("%c has %d left\n", *id, work);
						work--;
						for(int i = 0; i < 3; i++) {
							printf("%c<%d 3\n", *id, i);
							
							sem_post(&sem[i]);
						}
						//nsec = (long)rand() % 10000001L;
						//struct timespec req = {0, nsec};
						//nanosleep(&req, NULL);
					}
					else {
						for(int i = 0; i < 3; i++) {
							if(isUsed[i] == 1) {
								printf("%c<%d 3\n", *id, i);
								
								sem_post(&sem[i]);
								isUsed[i] = 0;
							}
						}
						//nsec = (long)rand() % 10000001L;
						//struct timespec req = {0, nsec};
						//nanosleep(&req, NULL);
					}
				}
				break;
			}
		}
	}

	pthread_exit(NULL);

	return NULL;
}

int main() {
	// Set seed
	srand(time(NULL));

	// Initialize semaphores
	sem_init(&sem[0], 0, 1);
	sem_init(&sem[1], 0, 1);
	sem_init(&sem[2], 0, 1);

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
