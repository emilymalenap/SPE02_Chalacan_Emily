/*
 * SJF (Shortest Job First, no apropiativo)
 * Etapa 1: lectura y validacion de datos.
 */
#include <stdio.h>

#define MAX 10

int main(void) {
    char nombre[MAX][20];
    int llegada[MAX], rafaga[MAX];
    int n, i;

    printf("Numero de procesos (1 a %d): ", MAX);
    while (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Valor invalido. Ingrese un numero entre 1 y %d: ", MAX);
        while (getchar() != '\n') { }
    }

    printf("Ingrese los procesos ordenados por tiempo de llegada.\n");
    for (i = 0; i < n; i++) {
        printf("Proceso %d - nombre llegada rafaga: ", i + 1);
        if (scanf("%19s %d %d", nombre[i], &llegada[i], &rafaga[i]) != 3
            || llegada[i] < 0 || rafaga[i] < 1
            || (i > 0 && llegada[i] < llegada[i - 1])) {
            printf("Dato invalido (llegada >= 0, rafaga >= 1 y orden por llegada).\n");
            while (getchar() != '\n') { }
            i--;
        }
    }

    printf("\nProceso  Llegada  Rafaga\n");
    for (i = 0; i < n; i++)
        printf("%-8s %-8d %-6d\n", nombre[i], llegada[i], rafaga[i]);
    return 0;
}
