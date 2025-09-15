# Ejercicios propuestos en c++:
Queremos resultados y análisis de la ejecución para los siguientes problemas:

1. Implementar y comparar los 2-bucles anidados FOR presentados en el siguiente pseudocodigo.
    ´´´
    double A[MAX][MAX], x[MAX], y[MAX];
    /* Initialize A and x, assign y = 0 */
    /* First pair of loops */ 
    for (i=0; i < MAX; i++)
        for (j=0; j < MAX; j++)
            y[i]A[i][j]*x[j];
    /* Assign y = 0 */
    /* Second pair of loops */ 
    for (j=0; j< MAX; j++)
        for (i=0; i < MAX; i++)
            y[i]+A[i][j]*x[j];
    ´´´
2. Implementar en C/C++ la multiplicación de matrices clásica, la versión de tres bucles anidados y evaluar su desempeño considerando diferentes tamaños de matriz.
3. Implementar la versión por bloques (investigar en internet), seis bucles anidados, evaluar su desempeño y compararlo con la multiplicación de matrices clásica.
4. Ejecutar ambos algoritmos paso a paso, y analizar el movimiento de datos entre la memoria principal y la memoria cache. Hacer una evaluación de acuerdo a la complejidad algorítmica.
5. Ejecutar ambos algoritmos utilizando las herramientas valgrind y kcachegrind para obtener una evaluación mas precisa de su desempeño en términos de .