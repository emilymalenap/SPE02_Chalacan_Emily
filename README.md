# SJF (Shortest Job First, no apropiativo) en C

- **Asignatura:** ITID452 Sistemas Operativos
- **Actividad:** SPE02 Taller de algoritmos de planificación de CPU (Etapa 1, trabajo individual)
- **Algoritmo asignado:** SJF (no apropiativo)
- **Estudiante:** Emily Chalacán
- **Docente:** José Naranjo
- **Fecha:** Diciembre de 2026

## Descripción del algoritmo

SJF es un algoritmo de planificación de CPU. Cada vez que el procesador queda libre, se examinan los procesos que ya llegaron a la cola de listos y se asigna la CPU al que tiene la menor ráfaga. Es no apropiativo: una vez que un proceso obtiene la CPU, la conserva hasta terminar su ráfaga, aunque llegue otro más corto durante su ejecución.

Se aplican las convenciones obligatorias del taller (sección 4.2):

1. Desempate: si dos procesos tienen la misma ráfaga, se elige el que llegó primero; si persiste el empate, el que aparece primero en la tabla de entrada.
2. El cambio de contexto no consume tiempo.
3. Si no hay procesos listos, la CPU permanece ociosa hasta la llegada del siguiente proceso.
4. Las ráfagas se conocen de antemano y todos los tiempos son enteros no negativos.

SJF reduce el tiempo de espera promedio respecto de FCFS, pero puede provocar inanición de los procesos largos y requiere conocer o estimar la ráfaga antes de la ejecución.

## Compilación y ejecución

```bash
gcc -Wall -Wextra -o sjf sjf.c
./sjf
```

El programa solicita el número de procesos (1 a 10) y, para cada proceso, el nombre, el instante de llegada y la ráfaga, separados por espacios. Los procesos deben ingresarse ordenados por tiempo de llegada. Al finalizar imprime el diagrama de Gantt con la notación `P1[0-6]`, la tabla con Fin, Espera, Retorno y Respuesta, y los tres promedios con dos decimales.

La carpeta `pruebas/` contiene los tres conjuntos de datos validados, de modo que no es necesario digitarlos:

```bash
./sjf < pruebas/modelo.txt
./sjf < pruebas/propio.txt
./sjf < pruebas/comun.txt
```

## Validación con los tres conjuntos

### 1. Ejemplo modelo

Datos: P1 (0, 7), P2 (2, 4), P3 (4, 1), P4 (5, 4). El resultado coincide con la resolución SJF de la guía del taller.

```
Diagrama de Gantt:
P1[0-7] P3[7-8] P2[8-12] P4[12-16]

Proceso    Fin      Espera   Retorno  Respuesta 
P1         7        0        7        0         
P2         12       6        10       6         
P3         8        3        4        3         
P4         16       7        11       7         

Espera promedio:    4.00
Retorno promedio:   8.00
Respuesta promedio: 4.00
```

### 2. Ejemplo propio

Datos: P1 (0, 6), P2 (2, 8), P3 (3, 4), P4 (4, 4), P5 (6, 2), P6 (26, 3). El resultado coincide con la resolución manual de la ficha técnica. P3 y P4 empatan en ráfaga y se elige P3 por haber llegado primero; entre los instantes 24 y 26 no hay procesos listos, por lo que la CPU permanece ociosa.

```
Diagrama de Gantt:
P1[0-6] P5[6-8] P3[8-12] P4[12-16] P2[16-24] ociosa[24-26] P6[26-29]

Proceso    Fin      Espera   Retorno  Respuesta 
P1         6        0        6        0         
P2         24       14       22       14        
P3         12       5        9        5         
P4         16       8        12       8         
P5         8        0        2        0         
P6         29       0        3        0         

Espera promedio:    4.50
Retorno promedio:   9.00
Respuesta promedio: 4.50
```

### 3. Ejemplo comparativo común

Datos: P1 (0, 6), P2 (2, 2), P3 (3, 8), P4 (5, 3), P5 (7, 4). El resultado coincide con la resolución manual de la ficha técnica.

```
Diagrama de Gantt:
P1[0-6] P2[6-8] P4[8-11] P5[11-15] P3[15-23]

Proceso    Fin      Espera   Retorno  Respuesta 
P1         6        0        6        0         
P2         8        4        6        4         
P3         23       12       20       12        
P4         11       3        6        3         
P5         15       4        8        4         

Espera promedio:    4.60
Retorno promedio:   9.20
Respuesta promedio: 4.60
```

## Conclusiones

- El programa reproduce los resultados del ejemplo modelo, del ejemplo propio y del ejemplo comparativo común, lo que valida la lógica de selección y el cálculo de las métricas.
- El desempate se resuelve con una comparación estricta (`<`) al buscar la menor ráfaga, de modo que, ante un empate, se conserva el proceso que aparece primero en la tabla, es decir, el que llegó antes.
- El caso de la CPU ociosa requiere un tratamiento separado: cuando no hay procesos listos, el tiempo avanza directamente hasta la siguiente llegada.
- En SJF no apropiativo la espera y la respuesta coinciden en cada proceso, porque un proceso que obtiene la CPU no vuelve a la cola de listos.
- En el ejemplo común, P3 (ráfaga 8) es el proceso más perjudicado, con 12 unidades de espera, lo que ilustra el riesgo de inanición de los procesos largos.
