# Shortest Job First (no apropiativo) en C

- **Asignatura:** Sistemas Operativos
- **Actividad:** SPE02 Taller de algoritmos de planificación de CPU
- **Estudiante:** Emily Chalacán

## ¿Cómo funciona SJF?
Cuando la CPU queda libre, se escoge el proceso que ya llegó y tiene la ráfaga más corta. Una vez que empieza, termina su ráfaga sin que nadie lo interrumpa.

Reglas que sigue el programa:
- Si dos procesos tienen la misma ráfaga, va primero el que llegó antes.
- El cambio de contexto no gasta tiempo.
- Si no hay procesos listos, la CPU espera hasta que llegue el siguiente.

## Compilación y ejecución

El programa solicita el número de procesos (1 a 10) y, para cada proceso, el nombre, el instante de llegada y la ráfaga, separados por espacios. Los procesos deben ingresarse ordenados por tiempo de llegada. Al finalizar imprime el diagrama de Gantt con la notación `P1[0-6]`, la tabla con Fin, Espera, Retorno y Respuesta, y los tres promedios con dos decimales.

```
gcc -Wall -Wextra -o sjf sjf.c
./sjf
```
## Resultados

### 1. Ejemplo modelo

Datos: P1 (0, 7), P2 (2, 4), P3 (4, 1), P4 (5, 4). 
El resultado coincide con la resolución SJF de la guía del taller.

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

Datos: P1 (0, 6), P2 (2, 8), P3 (3, 4), P4 (4, 4), P5 (6, 2), P6 (26, 3). 
El resultado coincide con la resolución manual de la ficha técnica. P3 y P4 empatan en ráfaga y se elige P3 por haber llegado primero; entre los instantes 24 y 26 no hay procesos listos, por lo que la CPU permanece ociosa.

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

Datos: P1 (0, 6), P2 (2, 2), P3 (3, 8), P4 (5, 3), P5 (7, 4). 
El resultado coincide con la resolución manual de la ficha técnica.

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

- Los resultados del programa coinciden con los tres ejemplos resueltos a mano.
- Lo más delicado fue el empate y el caso de la CPU ociosa..
- El caso de la CPU ociosa requiere un tratamiento separado: cuando no hay procesos listos, el tiempo avanza directamente hasta la siguiente llegada.
- En SJF la espera y la respuesta salen iguales, porque un proceso no vuelve a la cola cuando ya empezó.
- P3 del ejemplo común espera 12 unidades por tener la ráfaga más larga. Así se ve cómo SJF puede dejar esperando a los procesos largos.
