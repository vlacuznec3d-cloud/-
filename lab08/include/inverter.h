#ifndef LAB08_INVERTER_H
#define LAB08_INVERTER_H

#include <stdint.h>
#include "config.h"

typedef struct {
    uint32_t inverter_id;
    float generation_kw;
    float efficiency;
    char panel_model[MODEL_LEN];
    uint8_t protection_status;
} Inverter;

#define PERCENT(part, total) (((total) > 0.0f) ? (((part) / (total)) * 100.0f) : 0.0f)

static inline float percent_i(float part, float total) {
    return (total > 0.0f) ? ((part / total) * 100.0f) : 0.0f;
}

void inverter_print_header(void);
void inverter_print_row(const Inverter *inv);
int inverter_input(Inverter *inv);

#endif /* LAB08_INVERTER_H */
