#include "analysis.h"
#include <stdio.h>

static float calc_total_generation(const Inverter *db, size_t count) {
    float sum = 0.0f;
    for (size_t i = 0; i < count; i++) {
        sum += db[i].generation_kw;
    }
    return sum;
}

void analysis_filter_low_efficiency(const Inverter *db, size_t count) {
    if (db == NULL || count == 0) {
        return;
    }
    printf("\n=== Інвертори з ККД < %.1f%% ===\n", MIN_EFFICIENCY);
    int found = 0;
    for (size_t i = 0; i < count; i++) {
        if (db[i].efficiency < MIN_EFFICIENCY) {
            inverter_print_row(&db[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("Інверторів із ККД нижче порогу не знайдено.\n");
    }
    float total = calc_total_generation(db, count);
    printf("Середня генерація сонячного поля: %.2f кВт\n", total / (float)count);
}

void analysis_generation_shares(const Inverter *db, size_t count) {
    if (db == NULL || count == 0) {
        return;
    }
    float total = calc_total_generation(db, count);
    printf("\n=== Частка кожного інвертора в загальній генерації (%.2f кВт) ===\n", total);
    for (size_t i = 0; i < count; i++) {
        float share = percent_i(db[i].generation_kw, total);
        printf("ID: %4u (%-20s) -> %6.2f кВт (%.2f%%)\n",
               db[i].inverter_id, db[i].panel_model, db[i].generation_kw, share);
    }
}
