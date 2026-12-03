/*
 * 2.- Escribir un programa que cree una tubería (pipe) sin nombre entre un
 * proceso padre y un proceso hijo. El proceso hijo debe generar 10 números
 * enteros (por ejemplo, del 1 al 10 o aleatorios) y enviarlos a través de la
 * tubería al proceso padre. El proceso padre debe leer los números desde la
 * tubería, calcular su promedio y mostrarlo en pantalla.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int fd[2];

    if (pipe(fd) == -1) {
        perror("Error al crear pipe");
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("Error al hacer fork");
        return 1;
    }

    if (pid == 0) {
        close(fd[0]);

        int numeros[10];
        printf("[Hijo PID %d] Generando y enviando 10 números:\n", getpid());
        for (int i = 0; i < 10; i++) {
            numeros[i] = (i + 1) * 2;
            printf("  %d", numeros[i]);
        }
        printf("\n");
        fflush(stdout);

        ssize_t escritos = write(fd[1], numeros, sizeof(numeros));
        if (escritos != (ssize_t)sizeof(numeros)) {
            perror("Error al escribir en pipe");
            close(fd[1]);
            _exit(1);
        }

        close(fd[1]);
        _exit(0);
    } else {
        close(fd[1]);

        int recibidos[10];
        ssize_t leidos = read(fd[0], recibidos, sizeof(recibidos));
        close(fd[0]);

        if (leidos != (ssize_t)sizeof(recibidos)) {
            perror("Error al leer de pipe");
            wait(NULL);
            return 1;
        }

        int suma = 0;
        for (int i = 0; i < 10; i++) {
            suma += recibidos[i];
        }

        double promedio = (double)suma / 10.0;
        printf("[Padre PID %d] Promedio de los 10 números: %.2f\n", getpid(), promedio);

        wait(NULL);
    }

    return 0;
}
