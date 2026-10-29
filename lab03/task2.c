#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#define N 5

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    int matrix[N][N];
    srand((unsigned int)time(NULL));

    printf("Вихідна матриця %dx%d:\n", N, N);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            matrix[i][j] = rand() % 100;
            printf("%4d", matrix[i][j]);
        }
        printf("\n");
    }

    int max_diag = matrix[0][0];

    for (int i = 0; i < N; i++) {
        if (matrix[i][i] > max_diag) {
            max_diag = matrix[i][i];
        }
        if (matrix[i][N - 1 - i] > max_diag) {
            max_diag = matrix[i][N - 1 - i];
        }
    }

    printf("\nМаксимальний елемент на головній та побічній діагоналях: %d\n", max_diag);
    return 0;
}
