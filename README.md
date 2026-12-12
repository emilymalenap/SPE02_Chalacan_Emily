# SJF (Shortest Job First, no apropiativo) en C

- **Asignatura:** ITID452 Sistemas Operativos
- **Actividad:** SPE02 Taller de algoritmos de planificación (modalidad B)
- **Nombre:** Emily Chalacán
- **Fecha:** Diciembre de 2026

## Descripción del algoritmo

SJF es un algoritmo de planificación de CPU. Cada vez que el procesador queda libre, el sistema mira cuáles procesos ya llegaron y le da la CPU al que tiene la ráfaga más corta. Es no apropiativo: una vez que un proceso empieza, usa la CPU hasta terminar su ráfaga, aunque llegue otro más corto mientras tanto.

Si dos procesos empatan en ráfaga, se elige el que llegó primero y, si también empatan en llegada, el que aparece antes en la tabla de datos. El cambio de contexto no consume tiempo, y si no hay ningún proceso listo la CPU queda ociosa hasta la siguiente llegada.

Con SJF baja el tiempo de espera promedio, pero los procesos largos pueden quedarse esperando mucho si siguen llegando procesos cortos (inanición). Además necesita conocer la ráfaga de antemano.

## Cómo compilar y ejecutar

```bash
gcc -Wall -Wextra -o sjf sjf.c
./sjf
```

El programa pide el número de procesos (máximo 10) y, para cada uno, nombre, llegada y ráfaga separados por espacios. Los procesos se ingresan ordenados por tiempo de llegada. Al final muestra el diagrama de Gantt con la notación `P1[0-6]`, una tabla con Fin, Espera, Retorno y Respuesta, y los tres promedios con dos decimales.

También se puede probar sin escribir los datos a mano:

```bash
printf "4\nP1 0 7\nP2 2 4\nP3 4 1\nP4 5 4\n" | ./sjf
```

## Salida del ejemplo modelo

Datos: P1 (0, 7), P2 (2, 4), P3 (4, 1), P4 (5, 4). Coincide con la resolución de la guía del taller.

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

## Salida de mi ejemplo propio

Datos: P1 (0, 6), P2 (2, 8), P3 (3, 4), P4 (4, 4), P5 (6, 2), P6 (26, 3). Coincide con el desarrollo hecho a mano en el informe. P3 y P4 empatan en ráfaga y gana P3 por haber llegado primero; entre 24 y 26 no hay procesos listos, por eso aparece la CPU ociosa.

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

## Conclusiones

- El programa reproduce los resultados del ejemplo modelo y de mi ejemplo resuelto a mano, así que la lógica de selección y el cálculo de métricas están bien.
- Lo más delicado fue el desempate: usar una comparación estricta (`<`) al buscar la menor ráfaga hace que, en un empate, se conserve el proceso que va primero en la tabla, que es el que llegó antes.
- El caso de la CPU ociosa hay que tratarlo aparte, porque si no hay procesos listos el tiempo debe saltar a la siguiente llegada y no quedarse en un ciclo.
- En SJF la espera y la respuesta coinciden en cada proceso, porque al ser no apropiativo nunca vuelve a la cola después de empezar.
- P2 del ejemplo propio muestra el riesgo de inanición: por tener la ráfaga más larga, esperó 14 unidades mientras pasaban procesos más cortos.
