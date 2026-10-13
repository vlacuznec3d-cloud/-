#include <stdio.h>
#include <math.h>
#include <windows.h>

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    double x, eps;
    
    printf("Введіть аргумент X (-1 < X < 1): ");
    if (scanf("%lf", &x) != 1) {
        printf("Помилка: Некоректне значення X!\n");
        return 1;
    }
    
    printf("Введіть точність eps (наприклад, 1e-5): ");
    if (scanf("%lf", &eps) != 1) {
        printf("Помилка: Некоректне значення точності!\n");
        return 1;
    }

    if (fabs(x) >= 1.0) {
        printf("Помилка: Значення X виходить за межі області збіжності рядку (|X| < 1)!\n");
        return 1;
    }
    if (eps <= 0) {
        printf("Помилка: Точність eps має бути строго більшою за 0!\n");
        return 1;
    }

    double sum = 1.0;
    double a_n = 1.0;
    int n = 2;
    int iterations = 0;
    const int MAX_ITERATIONS = 100000;

    while (1) {
        a_n = a_n * x * ((double)n / (n - 1));
        if (fabs(a_n) < eps) {
            break;
        }
        sum += a_n;
        iterations++;
        n++;

        if (iterations >= MAX_ITERATIONS) {
            printf("\n[Попередження]: Перевищено ліміт ітерацій! Цикл примусово перервано.\n");
            break;
        }
    }

    double exact_value = 1.0 / ((1.0 - x) * (1.0 - x));
    double abs_error = fabs(sum - exact_value);

    printf("\nРезультати обчислень:\n");
    printf("Обчислена сума ряду: %.7lf\n", sum);
    printf("Еталонне значення:   %.7lf\n", exact_value);
    printf("Абсолютна похибка:   %.7e\n", abs_error);
    printf("Кількість ітерацій:  %d\n", iterations);

    return 0;
}
