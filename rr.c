#include <stdio.h>

int main() {
    int n, q; // n = cantidad de procesos, q = quantum
    char nombre[10][16]; // nombre de cada proceso
    int llegada[10], rafaga[10], restante[10]; // llegada, rafaga total y rafaga que falta
    int fin[10], retorno[10], espera[10], respuesta[10]; // metricas finales por proceso
    int empezo[10] = {0}; // 0 = aun no entra a CPU, 1 = ya entro al menos una vez
    int en_cola[10] = {0}; // 0 = aun no entra a la cola, 1 = ya entro

    // Arreglo simple que usamos como cola de listos
    int cola[1000];
    int frente = 0, fondo = 0;

    // Arreglos para guardar cada bloque del Gantt: P1[0-3]
    int gantt_p[1000], gantt_ini[1000], gantt_fin[1000];
    int total_gantt = 0;

    // Pedimos cantidad de procesos y quantum
    printf("Cantidad de procesos (1-10): ");
    scanf("%d", &n);

    printf("Quantum: ");
    scanf("%d", &q);

    // Leemos los datos de cada proceso (asumiendo entrada ordenada por llegada)
    for (int i = 0; i < n; i++) {
        printf("Proceso %d (nombre llegada rafaga): ", i + 1);
        scanf("%15s %d %d", nombre[i], &llegada[i], &rafaga[i]);
        restante[i] = rafaga[i]; // al inicio le falta toda su rafaga
    }

    int tiempo = 0;
    int terminados = 0;

    // Metemos a la cola los procesos que llegan desde el instante 0
    for (int i = 0; i < n; i++) {
        if (en_cola[i] == 0 && llegada[i] <= tiempo) {
            cola[fondo++] = i;
            en_cola[i] = 1;
        }
    }

    // Repetimos hasta que todos los procesos terminen
    while (terminados < n) {
        // Si la cola esta vacia, la CPU queda ociosa hasta que llegue el siguiente proceso
        if (frente == fondo) {
            int prox = -1;
            for (int i = 0; i < n; i++) {
                if (en_cola[i] == 0) {
                    if (prox == -1 || llegada[i] < prox) {
                        prox = llegada[i];
                    }
                }
            }
            if (prox != -1 && prox > tiempo) {
                tiempo = prox;
            }
            for (int i = 0; i < n; i++) {
                if (en_cola[i] == 0 && llegada[i] <= tiempo) {
                    cola[fondo++] = i;
                    en_cola[i] = 1;
                }
            }
            continue;
        }

        // Sacamos al primer proceso de la cola
        int p = cola[frente++];

        // Si es su primera vez en CPU, guardamos su tiempo de respuesta
        if (empezo[p] == 0) {
            respuesta[p] = tiempo - llegada[p];
            empezo[p] = 1;
        }

        // Ejecuta el quantum o lo que le quede si es menor
        int turno = (restante[p] < q) ? restante[p] : q;
        int inicio = tiempo;
        tiempo += turno;
        restante[p] -= turno;

        // Guardamos el tramo para imprimir el Gantt
        gantt_p[total_gantt] = p;
        gantt_ini[total_gantt] = inicio;
        gantt_fin[total_gantt] = tiempo;
        total_gantt++;

        // Primero metemos a la cola a los procesos nuevos que llegaron hasta 'tiempo'
        // (asi si llega uno justo cuando vence el quantum, entra antes)
        for (int i = 0; i < n; i++) {
            if (en_cola[i] == 0 && llegada[i] <= tiempo) {
                cola[fondo++] = i;
                en_cola[i] = 1;
            }
        }

        // Si aun le falta rafaga, vuelve al final de la cola; si no, ya termino
        if (restante[p] > 0) {
            cola[fondo++] = p;
        } else {
            fin[p] = tiempo;
            retorno[p] = fin[p] - llegada[p];
            espera[p] = retorno[p] - rafaga[p];
            terminados++;
        }
    }

    // Mostramos el diagrama de Gantt
    printf("\nGantt:\n");
    for (int i = 0; i < total_gantt; i++) {
        printf("%s[%d-%d]", nombre[gantt_p[i]], gantt_ini[i], gantt_fin[i]);
        if (i < total_gantt - 1) {
            printf(" ");
        }
    }
    printf("\n");

    // Mostramos la tabla de metricas y sumamos para los promedios
    printf("\nProc\tTL\tR\tFin\tRet\tEsp\tResp\n");
    double suma_ret = 0.0, suma_esp = 0.0, suma_resp = 0.0;

    for (int i = 0; i < n; i++) {
        printf("%s\t%d\t%d\t%d\t%d\t%d\t%d\n",
               nombre[i], llegada[i], rafaga[i], fin[i], retorno[i], espera[i], respuesta[i]);
        suma_ret += retorno[i];
        suma_esp += espera[i];
        suma_resp += respuesta[i];
    }

    printf("\nPromedio Retorno: %.2f\n", suma_ret / n);
    printf("Promedio Espera: %.2f\n", suma_esp / n);
    printf("Promedio Respuesta: %.2f\n", suma_resp / n);

    return 0;
}
