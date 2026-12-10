#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    int n;

    printf("Введіть кількість елементів масиву N: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Помилка: некоректний розмір масиву!\n");
        return 1;
    }

    float *arr = (float *)malloc(n * sizeof(float));
    if (arr == NULL) {
        printf("Критична помилка: дефіцит RAM!\n");
        return 1;
    }

    printf("Введіть %d дробових елементів:\n", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%f", &arr[i]) != 1) {
            free(arr);
            arr = NULL;
            return 1;
        }
    }

    float a, b;
    printf("Введіть межі діапазону A та B через пробіл: ");
    if (scanf("%f %f", &a, &b) != 2 || a > b) {
        printf("Помилка: некоректні межі діапазону!\n");
        free(arr);
        arr = NULL;
        return 1;
    }

    int count = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] >= a && arr[i] <= b) {
            count++;
        }
    }

    printf("Кількість елементів у діапазоні [%.2f; %.2f]: %d\n", a, b, count);

    free(arr);
    arr = NULL;

    return 0;
}
