#include <stdio.h>

int main(void) {
    // 1. Визначення розмірів типів у байтах
    printf("char: %zu bytes\n", sizeof(char));
    printf("short: %zu bytes\n", sizeof(short));
    printf("int: %zu bytes\n", sizeof(int));
    printf("long: %zu bytes\n", sizeof(long));
    printf("long long: %zu bytes\n", sizeof(long long));
    printf("float: %zu bytes\n", sizeof(float));
    printf("double: %zu bytes\n", sizeof(double));
    printf("void*: %zu bytes\n\n", sizeof(void*));

    // 2. Оголошення змінної та виведення її значень
    unsigned char byte_test = 255;
    printf("byte_test (dec): %u\n", byte_test);
    printf("byte_test (hex): 0x%02X\n\n", byte_test);

    // 3. Додавання одиниці та демонстрація переповнення (Integer Overflow)
    byte_test = byte_test + 1;
    printf("After +1 (dec): %u\n", byte_test);
    printf("After +1 (hex): 0x%02X\n", byte_test);

    return 0;
}
