#include "inverter.h"
#include <stdio.h>
#include <string.h>

static void print_table_border(void) {
    printf("+------+-------------------------+------------+---------+--------+\n");
}

void inverter_print_header(void) {
    print_table_border();
    printf("|  ID  | Модель панелі           | Ген. (кВт) | ККД (%%) | Захист |\n");
    print_table_border();
}

void inverter_print_row(const Inverter *inv) {
    if (inv == NULL) {
        return;
    }
    printf("| %4u | %-23s | %10.2f | %7.2f | %6u |\n",
           inv->inverter_id, inv->panel_model, inv->generation_kw,
           inv->efficiency, inv->protection_status);
}

int inverter_input(Inverter *inv) {
    if (inv == NULL) {
        return 0;
    }
    printf("Введіть ID інвертора: ");
    if (scanf("%u", &inv->inverter_id) != 1) return 0;

    printf("Введіть модель панелі (без пробілів): ");
    if (scanf("%23s", inv->panel_model) != 1) return 0;

    printf("Введіть генерацію (кВт): ");
    if (scanf("%f", &inv->generation_kw) != 1) return 0;

    printf("Введіть ККД (%%): ");
    if (scanf("%f", &inv->efficiency) != 1) return 0;

    printf("Введіть статус захисту (0 або 1): ");
    unsigned int status;
    if (scanf("%u", &status) != 1) return 0;
    inv->protection_status = (uint8_t)status;

    return 1;
}
