/*
 * 5.- Escribir un programa en C que cree 4 procesos utilizando fork(), donde el
 * primer proceso imprima el mensaje: "proceso 1", y los otros procesos llamen
 * a las funciones execlp o execvp para ejecutar los comandos: ls -l, touch
 * texto.txt, cat del archivo *.c donde está el programa.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t p1 = fork();
    if (p1 < 0) {
        perror("Error en fork 1");
        return 1;
    }
    if (p1 == 0) {
        printf("proceso 1\n");
        fflush(stdout);
        _exit(0);
    }
    waitpid(p1, NULL, 0);

    pid_t p2 = fork();
    if (p2 < 0) {
        perror("Error en fork 2");
        return 1;
    }
    if (p2 == 0) {
        execlp("ls", "ls", "-l", (char *)NULL);
        perror("Error en execlp ls -l");
        _exit(1);
    }
    waitpid(p2, NULL, 0);

    pid_t p3 = fork();
    if (p3 < 0) {
        perror("Error en fork 3");
        return 1;
    }
    if (p3 == 0) {
        execlp("touch", "touch", "texto.txt", (char *)NULL);
        perror("Error en execlp touch texto.txt");
        _exit(1);
    }
    waitpid(p3, NULL, 0);

    pid_t p4 = fork();
    if (p4 < 0) {
        perror("Error en fork 4");
        return 1;
    }
    if (p4 == 0) {
        char *args[] = {"sh", "-c", "cat *.c", (char *)NULL};
        execvp("sh", args);
        perror("Error en execvp cat *.c");
        _exit(1);
    }
    waitpid(p4, NULL, 0);

    return 0;
}
