#include <stdio.h>
#include <windows.h>

#define SQUARE_BAD(x) x * x
#define SQUARE(x) ((x) * (x))

#define PERCENT(part, total) (((total) > 0.0f) ? (((part) / (total)) * 100.0f) : 0.0f)

static inline int square_i(int x) {
    return x * x;
}

static inline float percent_i(float part, float total) {
    return (total > 0.0f) ? ((part / total) * 100.0f) : 0.0f;
}

static int next_value(void) {
    static int counter = 0;
    return ++counter;
}

static float get_total_with_side_effect(void) {
    static int calls = 0;
    calls++;
    printf("[Побочный ефект get_total]: виклик №%d\n", calls);
    return 200.0f;
}

int main(void) {
    SetConsoleOutputCP(CP_UTF8);

    printf("1. Пастка пріоритету операцій:\n");
    printf("SQUARE_BAD(2 + 3) = %d (очікувалось 25, отримали 2 + 3*2 + 3 = 11)\n", SQUARE_BAD(2 + 3));
    printf("SQUARE(2 + 3)     = %d\n\n", SQUARE(2 + 3));

    printf("2. Пастка подвійного обчислення аргументів (стандартний приклад):\n");
    int res_macro = SQUARE(next_value());
    printf("SQUARE(next_value())   = %d (функція викликалась двічі!)\n", res_macro);
    int res_inline = square_i(next_value());
    printf("square_i(next_value()) = %d (функція викликалась один раз!)\n\n", res_inline);

    printf("3. Перевірка індивідуального макросу PERCENT(part, total) (Варіант 11):\n");
    float p1 = PERCENT(50.0f, get_total_with_side_effect());
    printf("Результат макросу PERCENT: %.2f%%\n\n", p1);

    float p2 = percent_i(50.0f, get_total_with_side_effect());
    printf("Результат static inline percent_i: %.2f%%\n", p2);

    return 0;
}
