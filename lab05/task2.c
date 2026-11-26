#include <stdio.h>
#include <stdint.h>
#include <windows.h>

void configure_register(uint32_t *reg);
int check_status_flag(const uint32_t *reg, uint8_t bit_pos);
void print_binary(uint32_t reg);

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    uint32_t gpio_reg = 0x01008001;

    printf("Початковий стан регістра (0x%08X):\n", gpio_reg);
    print_binary(gpio_reg);

    configure_register(&gpio_reg);

    printf("\nСтан регістра після конфігурації (0x%08X):\n", gpio_reg);
    print_binary(gpio_reg);

    int flag_24 = check_status_flag(&gpio_reg, 24);
    printf("\nСтан статусного біта 24: %d\n", flag_24);

    return 0;
}

void configure_register(uint32_t *reg) {
    if (reg == NULL) {
        return;
    }
    *reg |= (1U << 6);
    *reg &= ~(1U << 0);
    *reg ^= (1U << 15);
}

int check_status_flag(const uint32_t *reg, uint8_t bit_pos) {
    if (reg == NULL || bit_pos >= 32) {
        return 0;
    }
    return (*reg >> bit_pos) & 1U;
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
