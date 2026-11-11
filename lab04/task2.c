#include <stdio.h>
#include <stdint.h>
#include <windows.h>

uint32_t set_bit(uint32_t reg, uint8_t bit);
uint32_t clear_bit(uint32_t reg, uint8_t bit);
uint32_t toggle_bit(uint32_t reg, uint8_t bit);
int check_bit(uint32_t reg, uint8_t bit);
void print_binary(uint32_t reg);

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    uint32_t gpio_reg = 0x00400021;

    printf("Початковий стан регістра (0x%08X):\n", gpio_reg);
    print_binary(gpio_reg);

    gpio_reg = set_bit(gpio_reg, 12);
    printf("\nПісля встановлення біта 12 (set_bit):\n");
    print_binary(gpio_reg);

    gpio_reg = clear_bit(gpio_reg, 0);
    printf("\nПісля скидання біта 0 (clear_bit):\n");
    print_binary(gpio_reg);

    gpio_reg = toggle_bit(gpio_reg, 5);
    printf("\nПісля інвертування біта 5 (toggle_bit):\n");
    print_binary(gpio_reg);

    int state = check_bit(gpio_reg, 22);
    printf("\nСтан біта 22 (check_bit): %d\n", state);

    return 0;
}

uint32_t set_bit(uint32_t reg, uint8_t bit) {
    return reg | (1U << bit);
}

uint32_t clear_bit(uint32_t reg, uint8_t bit) {
    return reg & ~(1U << bit);
}

uint32_t toggle_bit(uint32_t reg, uint8_t bit) {
    return reg ^ (1U << bit);
}

int check_bit(uint32_t reg, uint8_t bit) {
    return (reg >> bit) & 1U;
}

void print_binary(uint32_t reg) {
    for (int i = 31; i >= 0; i--) {
        printf("%u", (reg >> i) & 1U);
        if (i % 4 == 0 && i != 0) {
            printf(" ");
        }
    }
    printf("\n");
}
