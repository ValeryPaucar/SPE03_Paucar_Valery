#include <stdio.h>

int main() {
    int n, q; // n = cantidad de procesos, q = quantum
    char nombre[10][10]; // guarda el nombre de cada proceso (ej. P1, P2)
    int llegada[10], rafaga[10], restante[10]; // tiempos de llegada, rafaga total y lo que falta

    // Pedimos al usuario cuantos procesos va a ingresar y el quantum
    printf("Cantidad de procesos (1-10): ");
    scanf("%d", &n);

    printf("Quantum: ");
    scanf("%d", &q);

    // Recorremos cada proceso para leer sus datos
    for (int i = 0; i < n; i++) {
        printf("Proceso %d (nombre llegada rafaga): ", i + 1);
        scanf("%s %d %d", nombre[i], &llegada[i], &rafaga[i]);
        restante[i] = rafaga[i]; // al inicio le falta ejecutar toda su rafaga
    }

    // Imprimimos los datos leidos para verificar que todo quedo bien
    printf("\nProcesos ingresados:\n");
    for (int i = 0; i < n; i++) {
        printf("%s -> llegada=%d, rafaga=%d, restante=%d\n",
               nombre[i], llegada[i], rafaga[i], restante[i]);
    }

    return 0;
}
