/*
Ejercicio 7

Escribir un programa que cree dos procesos hijos, el primer proceso debe crear dos hilos,
un hilo para mostrar la fecha por consola cada 2 segundos, el otro hilo para escribir la fecha en
un archivo .txt cada 3 segundos, el segundo proceso debe crear dos hilos, los dos hilos deben
buscar un número x (introducido por teclado) en un array de 10 millones de números enteros
aleatorios, la ejecución del programa debe durar más 20 segundos.
*/

#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <sys/wait.h>

#define TOTAL 10000000
#define DURACION 21
int *numeros;
int buscado;

typedef struct { int inicio; int fin; long encontrados; } Parte;

void fecha_actual(char *texto, int tam) {
    time_t ahora = time(NULL);
    struct tm fecha;
    localtime_r(&ahora, &fecha);
    strftime(texto, tam, "%d/%m/%Y %H:%M:%S", &fecha);
}

void *mostrar_fecha(void *dato) {
    (void)dato;
    char fecha[40];
    for (int segundos = 0; segundos <= DURACION; segundos += 2) {
        fecha_actual(fecha, sizeof(fecha));
        printf("[Consola] %s\n", fecha);
        sleep(2);
    }
    return NULL;
}

void *guardar_fecha(void *dato) {
    (void)dato;
    char fecha[40];
    FILE *archivo = fopen("fechas.txt", "w");
    if (archivo == NULL) { perror("fechas.txt"); return NULL; }
    for (int segundos = 0; segundos <= DURACION; segundos += 3) {
        fecha_actual(fecha, sizeof(fecha));
        fprintf(archivo, "%s\n", fecha);
        fflush(archivo);
        sleep(3);
    }
    fclose(archivo);
    return NULL;
}

void *buscar(void *dato) {
    Parte *parte = (Parte *)dato;
    parte->encontrados = 0;
    for (int i = parte->inicio; i < parte->fin; i++)
        if (numeros[i] == buscado) parte->encontrados++;
    return NULL;
}

int main(void) {
    setbuf(stdout, NULL);
    printf("Ingrese el numero a buscar (0 a 999): ");
    if (scanf("%d", &buscado) != 1 || buscado < 0 || buscado > 999) {
        fprintf(stderr, "Ingrese un numero entero entre 0 y 999.\n");
        return 1;
    }
    pid_t hijo1 = fork();
    if (hijo1 < 0) { perror("fork"); return 1; }
    if (hijo1 == 0) {
        pthread_t consola, archivo;
        pthread_create(&consola, NULL, mostrar_fecha, NULL);
        pthread_create(&archivo, NULL, guardar_fecha, NULL);
        pthread_join(consola, NULL);
        pthread_join(archivo, NULL);
        return 0;
    }
    pid_t hijo2 = fork();
    if (hijo2 < 0) { perror("fork"); waitpid(hijo1, NULL, 0); return 1; }
    if (hijo2 == 0) {
        numeros = malloc((size_t)TOTAL * sizeof(int));
        if (numeros == NULL) { perror("malloc"); return 1; }
        srand((unsigned)time(NULL));
        for (int i = 0; i < TOTAL; i++) numeros[i] = rand() % 1000;
        Parte partes[2] = {{0, TOTAL / 2, 0}, {TOTAL / 2, TOTAL, 0}};
        pthread_t hilos[2];
        for (int i = 0; i < 2; i++) pthread_create(&hilos[i], NULL, buscar, &partes[i]);
        for (int i = 0; i < 2; i++) pthread_join(hilos[i], NULL);
        printf("[Busqueda] Numero %d encontrado %ld veces (hilo 1: %ld, hilo 2: %ld).\n", buscado, partes[0].encontrados + partes[1].encontrados, partes[0].encontrados, partes[1].encontrados);
        free(numeros);
        return 0;
    }
    int estado1, estado2;
    waitpid(hijo1, &estado1, 0);
    waitpid(hijo2, &estado2, 0);
    if (!WIFEXITED(estado1) || WEXITSTATUS(estado1) != 0 || !WIFEXITED(estado2) || WEXITSTATUS(estado2) != 0) {
        fprintf(stderr, "Uno de los procesos termino con error.\n");
        return 1;
    }
    printf("Los dos procesos hijos terminaron. Consulte fechas.txt.\n");
    return 0;
}
