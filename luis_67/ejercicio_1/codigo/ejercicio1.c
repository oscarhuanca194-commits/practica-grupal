/*
 * 1.- Escribir un programa donde un proceso padre cree tres procesos hijos.
 * Cada proceso hijo debe imprimir su propio PID y el PID de su padre, dormir
 * un tiempo aleatorio entre 1 y 3 segundos, y terminar devolviendo un código
 * de salida distinto. El padre debe espera a que todos terminen, imprimir el
 * orden en que finalizaron los procesos y su código.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

int main(void) {
    int codigos_salida[3] = {11, 22, 33};

    for (int i = 0; i < 3; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("Error en fork");
            return 1;
        }

        if (pid == 0) {
            srand((unsigned int)(time(NULL) ^ (getpid() * 1009 + i)));
            int dormido = (rand() % 3) + 1;

            printf("[Hijo #%d] PID propio: %d | PID padre: %d | Durmiendo %d s | Saldrá con código %d\n",
                   i + 1, getpid(), getppid(), dormido, codigos_salida[i]);
            fflush(stdout);

            sleep((unsigned int)dormido);
            _exit(codigos_salida[i]);
        }
    }

    printf("\n[Padre %d] Esperando a que terminen los 3 hijos...\n", getpid());
    fflush(stdout);

    int orden = 1;
    for (int i = 0; i < 3; i++) {
        int status;
        pid_t terminado = wait(&status);

        if (terminado > 0) {
            if (WIFEXITED(status)) {
                int codigo = WEXITSTATUS(status);
                printf("[Orden #%d] Finalizó proceso PID %d con código de salida: %d\n",
                       orden++, terminado, codigo);
            } else {
                printf("[Orden #%d] Proceso PID %d terminó de forma anormal\n",
                       orden++, terminado);
            }
            fflush(stdout);
        }
    }

    return 0;
}
