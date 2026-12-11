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

### 2. Ejemplo propio (q = 2)

Entrada:
- n = 5, q = 2
- P1: llegada = 0, rafaga = 5
- P2: llegada = 1, rafaga = 3
- P3: llegada = 3, rafaga = 6
- P4: llegada = 4, rafaga = 2
- P5: llegada = 6, rafaga = 4

Salida obtenida:
Gantt:
P1[0-2] P2[2-4] P1[4-6] P3[6-8] P4[8-10] P2[10-11] P5[11-13] P1[13-14] P3[14-16] P5[16-18] P3[18-20]

Proc	TL	R	Fin	Ret	Esp	Resp
P1	0	5	14	14	9	0
P2	1	3	11	10	7	1
P3	3	6	20	17	11	3
P4	4	2	10	6	4	4
P5	6	4	18	12	8	5

Promedio Retorno: 13.00
Promedio Espera: 7.80
Promedio Respuesta: 2.60

### 3. Ejemplo comparativo comun (q = 3)

Entrada:
- n = 5, q = 3
- P1: llegada = 0, rafaga = 6
- P2: llegada = 2, rafaga = 2
- P3: llegada = 3, rafaga = 8
- P4: llegada = 5, rafaga = 3
- P5: llegada = 7, rafaga = 4

Salida obtenida:
Gantt:
P1[0-3] P2[3-5] P3[5-8] P1[8-11] P4[11-14] P5[14-17] P3[17-20] P5[20-21] P3[21-23]

Proc  TL  R  Fin  Ret  Esp  Resp
P1    0   6  11   11   5    0
P2    2   2  5    3    1    1
P3    3   8  23   20   12   2
P4    5   3  14   9    6    6
P5    7   4  21   14   10   7

Promedio Retorno: 11.40
Promedio Espera: 6.80
Promedio Respuesta: 3.20
