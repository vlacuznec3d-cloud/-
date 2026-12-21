#include <stdio.h>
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
    printf("Фізичний розмір структури SolarController: %zu байт\n", sizeof(SolarController));

    SolarController records[6] = {
        {101, 45.2f, 96.5f, "Longi Hi-MO 5", 1},
        {102, 31.8f, 82.0f, "Jinko Tiger Pro", 0},
        {103, 50.0f, 97.1f, "Trina Vertex S", 1},
        {104, 28.4f, 79.5f, "JA Solar DeepBlue", 0},
        {105, 48.6f, 95.8f, "Canadian Solar BiHiKu", 1},
        {106, 39.0f, 84.2f, "Risen Titan S", 1}
    };

    size_t count = sizeof(records) / sizeof(records[0]);

    FILE *file = fopen("database.bin", "wb");
    if (file == NULL) {
        printf("Помилка відкриття файлу database.bin для запису!\n");
        return 1;
    }

    size_t written = fwrite(records, sizeof(SolarController), count, file);
    if (written != count) {
        printf("Помилка запису даних! Записано %zu з %zu.\n", written, count);
        fclose(file);
        return 1;
    }

    printf("Успішно збережено %zu записів у database.bin.\n", written);
    fclose(file);
    return 0;
}
