/*
8.- Implementar un buffer circular de tamaño cinco, crear dos hilos productores que generen números aleatorios y los inserten en el buffer, y dos hilos consumidores que extraigan datos del buffer y los impriman. Utilizar dos semáforos, uno iniciado en cinco y el otro iniciado en cero para controlar el flujo, más un mutex para proteger la lectura y escritura del buffer.
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define TAM_BUFFER 5
#define ITERACIONES 6

int buffer[TAM_BUFFER];
int in = 0, out = 0;
sem_t vacios, llenos;
pthread_mutex_t mutex;

void* productor(void* arg) {
    int id = *(int*)arg;
    for (int i = 0; i < ITERACIONES; i++) {
        int item = rand() % 100 + 1;
        sem_wait(&vacios);
        pthread_mutex_lock(&mutex);
        buffer[in] = item;
        printf("[Productor %d] Inserto: %d en posicion %d\n", id, item, in);
        in = (in + 1) % TAM_BUFFER;
        pthread_mutex_unlock(&mutex);
        sem_post(&llenos);
        usleep((rand() % 300 + 100) * 1000);
    }
    return NULL;
}

void* consumidor(void* arg) {
    int id = *(int*)arg;
    for (int i = 0; i < ITERACIONES; i++) {
        sem_wait(&llenos);
        pthread_mutex_lock(&mutex);
        int item = buffer[out];
        printf("\t[Consumidor %d] Extrajo: %d de posicion %d\n", id, item, out);
        out = (out + 1) % TAM_BUFFER;
        pthread_mutex_unlock(&mutex);
        sem_post(&vacios);
        usleep((rand() % 400 + 150) * 1000);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t prod[2], cons[2];
    int ids[2] = {1, 2};
    sem_init(&vacios, 0, TAM_BUFFER);
    sem_init(&llenos, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < 2; i++) {
        pthread_create(&prod[i], NULL, productor, &ids[i]);
        pthread_create(&cons[i], NULL, consumidor, &ids[i]);
    }
    for (int i = 0; i < 2; i++) {
        pthread_join(prod[i], NULL);
        pthread_join(cons[i], NULL);
    }
    sem_destroy(&vacios);
    sem_destroy(&llenos);
    pthread_mutex_destroy(&mutex);
    return 0;
}
