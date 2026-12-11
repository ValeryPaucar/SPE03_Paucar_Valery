# SPE03_Paucar_Valery - Algoritmo Round Robin
## Compilación y ejecución
### 1. Ejemplo modelo (q = 3)

Entrada:
- n = 4, q = 3
- P1: llegada = 0, rafaga = 7
- P2: llegada = 2, rafaga = 4
- P3: llegada = 4, rafaga = 1
- P4: llegada = 5, rafaga = 4

Salida obtenida:
P1[0-3] P2[3-6] P1[6-9] P3[9-10] P4[10-13] P2[13-14] P1[14-15] P4[15-16]
Fin: P1=15, P2=14, P3=10, P4=16
Retorno: P1=15, P2=12, P3=6, P4=11
Espera: P1=8, P2=8, P3=5, P4=7
Respuesta: P1=0, P2=1, P3=5, P4=5
Promedio Retorno: 11.00
Promedio Espera: 7.00
Promedio Respuesta: 2.75
