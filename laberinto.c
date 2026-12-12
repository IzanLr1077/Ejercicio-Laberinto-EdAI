#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 15

// 4 movimientos adyacentes: Abajo, Derecha, Izquierda, Arriba
const int dx[4] = { 1,  0,  0, -1};
const int dy[4] = { 0,  1, -1,  0};

void mostrarLaberinto(int n, char lab[MAX][MAX]) {
    int i, j;
    printf("   ");
    for (j = 0; j < n; j++) {
        printf("%d ", j % 10); // Índices de columna para guiar al usuario
    }
    printf("\n");

    for (i = 0; i < n; i++) {
        printf("%2d ", i);
        for (j = 0; j < n; j++) {
            printf("%c ", lab[i][j]);
        }
        printf("\n");
    }
}

void generarAleatorio(int n, char lab[MAX][MAX]) {
    int i, j;
    srand((unsigned int)time(NULL));
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            // Aproximadamente un 70% de pasos libres y un 30% de muros
            lab[i][j] = (rand() % 10 < 7) ? ' ' : '#';
        }
    }
}

void laberinto(int x, int y, int colSalida, int *exito, int n, char lab[MAX][MAX]) {
    int k = 0;
    int nx, ny;
    *exito = 0; // falso

    do {
        nx = x + dx[k];
        ny = y + dy[k];
        k++;

        // Comprobar límites y que la casilla sea un paso libre (' ')
        if (nx >= 0 && nx < n && ny >= 0 && ny < n && lab[nx][ny] == ' ') {
            lab[nx][ny] = '*';                  // Marcamos la casilla como parte de la ruta

            if (nx == n - 1 && ny == colSalida) {
                *exito = 1;                     // Hemos llegado a la salida
            } else {
                laberinto(nx, ny, colSalida, exito, n, lab);
                if (!(*exito)) {
                    lab[nx][ny] = ' ';          // Vuelta atrás: desmarcamos callejón sin salida
                }
            }
        }
    } while (!(*exito) && k < 4);
}

int main(void) {
    int n = 6;
    int opcion, colEntrada, colSalida, exito;
    char lab[MAX][MAX] = {
        {'#', ' ', '#', '#', '#', '#'}, // Fila 0: entrada libre en col 1
        {'#', ' ', ' ', ' ', '#', '#'},
        {'#', ' ', '#', ' ', '#', '#'}, // (2, 1) es un callejón sin salida
        {'#', '#', '#', ' ', ' ', '#'},
        {'#', ' ', ' ', ' ', '#', '#'},
        {'#', '#', '#', ' ', '#', '#'}  // Fila 5 (n-1): salida libre en col 3
    };

    printf("1. Usar laberinto prefijado (6x6)\n");
    printf("2. Generar laberinto aleatorio (6x6)\n");
    printf("Elige una opcion: ");
    scanf("%d", &opcion);

    if (opcion == 2) {
        generarAleatorio(n, lab);
    }

    printf("\nLaberinto inicial:\n");
    mostrarLaberinto(n, lab);

    printf("\nIntroduce la columna de entrada (fila 0, de 0 a %d): ", n - 1);
    scanf("%d", &colEntrada);
    printf("Introduce la columna de salida (fila %d, de 0 a %d): ", n - 1, n - 1);
    scanf("%d", &colSalida);

    // Validación básica de coordenadas y muros en entrada/salida
    if (colEntrada < 0 || colEntrada >= n || colSalida < 0 || colSalida >= n ||
        lab[0][colEntrada] == '#' || lab[n - 1][colSalida] == '#') {
        printf("\nCoordenadas no validas o bloqueadas por un muro ('#').\n");
        return 1;
    }

    lab[0][colEntrada] = '*'; // Marcamos la casilla de entrada

    if (n == 1 && colEntrada == colSalida) {
        exito = 1;
    } else {
        laberinto(0, colEntrada, colSalida, &exito, n, lab);
    }

    if (exito) {
        printf("\nRuta encontrada (marcada con '*'):\n");
        mostrarLaberinto(n, lab);
    } else {
        printf("\nNo existe ninguna ruta entre (0, %d) y (%d, %d).\n",
               colEntrada, n - 1, colSalida);
    }

    return 0;
}