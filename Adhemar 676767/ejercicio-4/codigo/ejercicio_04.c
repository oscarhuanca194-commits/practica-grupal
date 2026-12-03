/*
Ejercicio 4

Simular un estacionamiento con tres plazas disponibles y ocho autos (hilos) intentando
entrar al mismo tiempo. Utiliza un semáforo para controlar el acceso, cuando un hilo logra
entrar, se debe imprimir un mensaje “Auto X estacionado” donde X es un identificador para
cada auto, espera dos segundos y libera la plaza, imprimiendo “Auto X saliendo”.
*/

#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t plazas;

void *estacionar(void *dato) {
    int numero = *(int *)dato;
    printf("Auto %d esperando plaza\n", numero);
    sem_wait(&plazas);
    printf("Auto %d estacionado\n", numero);
    sleep(2);
    printf("Auto %d saliendo\n", numero);
    sem_post(&plazas);
    return NULL;
}

int main(void) {
    pthread_t autos[8];
    int numeros[8];
    sem_init(&plazas, 0, 3);
    for (int i = 0; i < 8; i++) {
        numeros[i] = i + 1;
        pthread_create(&autos[i], NULL, estacionar, &numeros[i]);
    }
    for (int i = 0; i < 8; i++) pthread_join(autos[i], NULL);
    sem_destroy(&plazas);
    return 0;
}
