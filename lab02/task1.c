#include <stdio.h>
#include <windows.h>

int main(void) {
    // Налаштування української мови в консолі Windows
    SetConsoleOutputCP(CP_UTF8);

    double x_start, x_end, dx;

    // 1. Запит меж відрізка та кроку табулювання
    printf("Введіть Xstart (початок відрізка): ");
    if (scanf("%lf", &x_start) != 1) {
        printf("Помилка: Некоректне значення Xstart!\n");
        return 1;
    }

    printf("Введіть Xend (кінець відрізка): ");
    if (scanf("%lf", &x_end) != 1) {
        printf("Помилка: Некоректне значення Xend!\n");
        return 1;
    }

    printf("Введіть dX (крок табулювання): ");
    if (scanf("%lf", &dx) != 1) {
        printf("Помилка: Некоректне значення dX!\n");
        return 1;
    }

    // 2. Валідація вхідних параметрів
    if (x_start >= x_end) {
        printf("Помилка валідації: Xstart має бути строго менше за Xend!\n");
        return 1;
    }
    if (dx <= 0) {
        printf("Помилка валідації: Крок dX має бути строго більшим за 0!\n");
        return 1;
    }

    // 3. Виведення шапки таблиці
    printf("\n+------------+--------------+\n");
    printf("|     X      |      Y(X)    |\n");
    printf("+------------+--------------+\n");

    // 4. Цикл табулювання функції (Варіант 11)
    double x = x_start;
    while (x <= x_end + (dx * 0.0001)) { // невеликий захист від похибки double
        double y;
        
        if (x <= -1.0) {
            y = x + 1.0;
        } else if (x > -1.0 && x < 1.0) {
            y = 1.0 - (x * x);
        } else { // x >= 1.0
            y = x - 1.0;
        }

        // Виведення рядка таблиці з фіксованою шириною
        printf("| %10.4lf | %12.4lf |\n", x, y);
        
        x += dx;
    }
    printf("+------------+--------------+\n");

    return 0;
}
