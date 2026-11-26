#include <stdio.h>
#include <math.h>
#include <windows.h>

int calc_triangle(const double *a, const double *b, double *hypotenuse, double *perimeter);

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    double cathetus_a, cathetus_b, hyp = 0.0, perim = 0.0;

    printf("Введіть довжину катета A: ");
    if (scanf("%lf", &cathetus_a) != 1) {
        return 1;
    }

    printf("Введіть довжину катета B: ");
    if (scanf("%lf", &cathetus_b) != 1) {
        return 1;
    }

    int status = calc_triangle(&cathetus_a, &cathetus_b, &hyp, &perim);
    if (status != 0) {
        printf("Помилка: некоректні значення катетів або NULL-покажчик!\n");
        return 1;
    }

    printf("Гіпотенуза C: %.4lf\n", hyp);
    printf("Периметр P:   %.4lf\n", perim);

    return 0;
}

int calc_triangle(const double *a, const double *b, double *hypotenuse, double *perimeter) {
    if (a == NULL || b == NULL || hypotenuse == NULL || perimeter == NULL) {
        return 1;
    }
    if (*a <= 0.0 || *b <= 0.0) {
        return 1;
    }

    *hypotenuse = sqrt((*a) * (*a) + (*b) * (*b));
    *perimeter = (*a) + (*b) + (*hypotenuse);

    return 0;
}
