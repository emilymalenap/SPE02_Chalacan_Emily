/*
 * SJF (Shortest Job First, no apropiativo)
 * Asignatura: ITID452 Sistemas Operativos - SPE02 (modalidad B)
 * Autora: Emily Chalacan
 *
 * Criterio: cuando la CPU queda libre, entre los procesos que ya llegaron
 * se elige el de menor rafaga. Empate: el que llego primero; si tambien
 * empatan en llegada, el que aparece primero en la tabla de datos.
 * El cambio de contexto no consume tiempo y, si no hay procesos listos,
 * la CPU queda ociosa hasta la siguiente llegada.
 */
#include <stdio.h>

#define MAX 10

/* Descarta lo que queda en la linea tras una lectura fallida. */
static void limpiar_linea(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

int main(void) {
    char nombre[MAX][20];
    int llegada[MAX], rafaga[MAX];
    int terminado[MAX] = {0};
    int inicio[MAX], fin[MAX], retorno[MAX], espera[MAX], respuesta[MAX];

    /* Segmentos del diagrama de Gantt (a lo sumo un proceso y una pausa por proceso) */
    char seg_nombre[2 * MAX][20];
    int seg_ini[2 * MAX], seg_fin[2 * MAX];
    int nseg = 0;

    int n, i, r;
    int tiempo = 0, completados = 0;

    /* ---------- 1. Lectura de datos ---------- */
    printf("Numero de procesos (1 a %d): ", MAX);
    while (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        if (feof(stdin)) return 1;
        printf("Valor invalido. Ingrese un numero entre 1 y %d: ", MAX);
        limpiar_linea();
    }

    printf("Ingrese los procesos ordenados por tiempo de llegada.\n");
    for (i = 0; i < n; i++) {
        printf("Proceso %d - nombre llegada rafaga: ", i + 1);
        r = scanf("%19s %d %d", nombre[i], &llegada[i], &rafaga[i]);
        if (r == EOF) return 1;
        if (r != 3 || llegada[i] < 0 || rafaga[i] < 1
            || (i > 0 && llegada[i] < llegada[i - 1])) {
            printf("Dato invalido (llegada >= 0, rafaga >= 1 y orden por llegada).\n");
            limpiar_linea();
            i--;
        }
    }

    /* ---------- 2. Algoritmo SJF no apropiativo ---------- */
    while (completados < n) {
        int elegido = -1;

        /* Entre los procesos no terminados que ya llegaron, el de menor rafaga.
         * Se usa '<' estricto: en un empate se conserva el de indice menor,
         * que es el que llego primero o aparece antes en la tabla. */
        for (i = 0; i < n; i++) {
            if (!terminado[i] && llegada[i] <= tiempo) {
                if (elegido == -1 || rafaga[i] < rafaga[elegido])
                    elegido = i;
            }
        }

        if (elegido == -1) {
            /* CPU ociosa: se salta a la llegada del proximo proceso. */
            int proxima = -1;
            for (i = 0; i < n; i++)
                if (!terminado[i] && (proxima == -1 || llegada[i] < proxima))
                    proxima = llegada[i];
            snprintf(seg_nombre[nseg], sizeof seg_nombre[nseg], "ociosa");
            seg_ini[nseg] = tiempo;
            seg_fin[nseg] = proxima;
            nseg++;
            tiempo = proxima;
            continue;
        }

        /* El proceso elegido se ejecuta completo (no apropiativo). */
        inicio[elegido] = tiempo;
        fin[elegido] = tiempo + rafaga[elegido];
        snprintf(seg_nombre[nseg], sizeof seg_nombre[nseg], "%s", nombre[elegido]);
        seg_ini[nseg] = inicio[elegido];
        seg_fin[nseg] = fin[elegido];
        nseg++;

        tiempo = fin[elegido];
        retorno[elegido] = fin[elegido] - llegada[elegido];
        espera[elegido] = retorno[elegido] - rafaga[elegido];
        respuesta[elegido] = inicio[elegido] - llegada[elegido];
        terminado[elegido] = 1;
        completados++;
    }

    /* ---------- 3. Resultados ---------- */
    int suma_e = 0, suma_r = 0, suma_resp = 0;

    printf("\nDiagrama de Gantt:\n");
    for (i = 0; i < nseg; i++)
        printf("%s[%d-%d]%s", seg_nombre[i], seg_ini[i], seg_fin[i], i < nseg - 1 ? " " : "\n");

    printf("\n%-10s %-8s %-8s %-8s %-10s\n", "Proceso", "Fin", "Espera", "Retorno", "Respuesta");
    for (i = 0; i < n; i++) {
        printf("%-10s %-8d %-8d %-8d %-10d\n", nombre[i], fin[i], espera[i], retorno[i], respuesta[i]);
        suma_e += espera[i];
        suma_r += retorno[i];
        suma_resp += respuesta[i];
    }

    printf("\nEspera promedio:    %.2f\n", (double)suma_e / n);
    printf("Retorno promedio:   %.2f\n", (double)suma_r / n);
    printf("Respuesta promedio: %.2f\n", (double)suma_resp / n);
    return 0;
}
