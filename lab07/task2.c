#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <windows.h>

typedef struct {
    uint32_t inverter_id;
    float generation_kw;
    float efficiency;
    char panel_model[24];
    uint8_t protection_status;
} SolarController;

int main(void) {
    SetConsoleOutputCP(CP_UTF8);

    FILE *file = fopen("database.bin", "rb");
    if (file == NULL) {
        printf("Помилка відкриття файлу database.bin для читання!\n");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    if (file_size <= 0 || file_size % sizeof(SolarController) != 0) {
        printf("Помилка: файл порожній або пошкоджений!\n");
        fclose(file);
        return 1;
    }

    size_t count = (size_t)file_size / sizeof(SolarController);
    SolarController *db = (SolarController *)malloc(count * sizeof(SolarController));
    if (db == NULL) {
        printf("Помилка виділення пам'яті в купі!\n");
        fclose(file);
        return 1;
    }

    size_t read_count = fread(db, sizeof(SolarController), count, file);
    if (read_count != count) {
        printf("Помилка читання записів!\n");
        free(db);
        db = NULL;
        fclose(file);
        return 1;
    }

    printf("=== Усі контролери сонячної електростанції ===\n");
    printf("|  ID  | Модель панелі           | Ген. (кВт) | ККД (%%) | Захист |\n");
    printf("+------+-------------------------+------------+---------+--------+\n");

    float total_gen = 0.0f;
    for (size_t i = 0; i < count; i++) {
        printf("| %4u | %-23s | %10.2f | %7.2f | %6u |\n",
               db[i].inverter_id, db[i].panel_model, db[i].generation_kw,
               db[i].efficiency, db[i].protection_status);
        total_gen += db[i].generation_kw;
    }

    printf("\n=== Інвертори з ККД < 85%% ===\n");
    int low_eff_found = 0;
    for (size_t i = 0; i < count; i++) {
        if (db[i].efficiency < 85.0f) {
            printf("ID: %u | Модель: %s | ККД: %.2f%% | Генерація: %.2f кВт\n",
                   db[i].inverter_id, db[i].panel_model, db[i].efficiency, db[i].generation_kw);
            low_eff_found = 1;
        }
    }
    if (!low_eff_found) {
        printf("Інверторів із низьким ККД не знайдено.\n");
    }

    printf("\nСередня генерація всього сонячного поля: %.2f кВт\n", total_gen / (float)count);

    free(db);
    db = NULL;
    fclose(file);
    return 0;
}
