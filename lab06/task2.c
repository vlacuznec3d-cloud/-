#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    size_t capacity = 3;
    size_t count = 0;

    double *buffer = (double *)malloc(capacity * sizeof(double));
    if (buffer == NULL) {
        printf("Помилка виділення початкової пам'яті!\n");
        return 1;
    }

    printf("Вводьте числа double (для зупинки введіть число < 0.001):\n");
    while (1) {
        double val;
        if (scanf("%lf", &val) != 1) {
            break;
        }
        if (val < 0.001) {
            break;
        }

        if (count == capacity) {
            size_t new_capacity = capacity * 2;
            double *temp = (double *)realloc(buffer, new_capacity * sizeof(double));
            if (temp == NULL) {
                printf("Помилка розширення пам'яті! Збережено попередні %zu елементів.\n", count);
                free(buffer);
                buffer = NULL;
                return 1;
            }
            buffer = temp;
            capacity = new_capacity;
            printf("[Інфо]: Буфер розширено до %zu елементів.\n", capacity);
        }

        buffer[count++] = val;
    }

    printf("\nНакопичено елементів (%zu шт.):\n", count);
    for (size_t i = 0; i < count; i++) {
        printf("%.4lf ", buffer[i]);
    }
    printf("\n");

    free(buffer);
    buffer = NULL;

    return 0;
}
