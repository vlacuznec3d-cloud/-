#include <stdio.h>
#include <math.h>
#include <windows.h>

double calc_poly(double a, double b, double c, double x, int *zero_count);

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    double a, b, c, x;
    int zeros = 0;

    printf("Введіть коефіцієнти A, B, C через пробіл: ");
    if (scanf("%lf %lf %lf", &a, &b, &c) != 3) {
        return 1;
    }

    for (int i = 0; i < 4; i++) {
        printf("Введіть значення X [%d/4]: ", i + 1);
        if (scanf("%lf", &x) != 1) {
            return 1;
        }
        double y = calc_poly(a, b, c, x, &zeros);
        printf("Y(%.2lf) = %.4lf | Проходів через нуль: %d\n", x, y, zeros);
    }

    return 0;
}

double calc_poly(double a, double b, double c, double x, int *zero_count) {
    static int zero_crossings = 0;
    double y = a * x * x + b * x + c;

    if (fabs(y) < 1e-9) {
        zero_crossings++;
    }

    *zero_count = zero_crossings;
    return y;
}
