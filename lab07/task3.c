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

    FILE *file = fopen("database.bin", "rb+");
    if (file == NULL) {
        printf("Помилка відкриття файлу database.bin у режимі rb+!\n");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    size_t total_records = (size_t)file_size / sizeof(SolarController);

    int index;
    printf("Введіть індекс запису для редагування (від 0 до %zu): ", total_records - 1);
    if (scanf("%d", &index) != 1 || index < 0 || (size_t)index >= total_records) {
        printf("Помилка: індекс виходить за межі файлу!\n");
        fclose(file);
        return 1;
    }

    long offset = (long)index * (long)sizeof(SolarController);
    fseek(file, offset, SEEK_SET);

    SolarController target;
    if (fread(&target, sizeof(SolarController), 1, file) != 1) {
        printf("Помилка читання цільового запису!\n");
        fclose(file);
        return 1;
    }

    printf("\nПоточні дані запису [%d]: ID=%u, Модель=%s, Ген.=%.2f кВт, ККД=%.2f%%, Захист=%u\n",
           index, target.inverter_id, target.panel_model, target.generation_kw,
           target.efficiency, target.protection_status);

    printf("Введіть нову генерацію (кВт): ");
    if (scanf("%f", &target.generation_kw) != 1) { fclose(file); return 1; }

    printf("Введіть новий коефіцієнт ККД (%%): ");
    if (scanf("%f", &target.efficiency) != 1) { fclose(file); return 1; }

    printf("Введіть новий статус захисту (0 або 1): ");
    unsigned int temp_status;
    if (scanf("%u", &temp_status) != 1) { fclose(file); return 1; }
    target.protection_status = (uint8_t)temp_status;

    fseek(file, offset, SEEK_SET);
    if (fwrite(&target, sizeof(SolarController), 1, file) != 1) {
        printf("Помилка перезапису запису на диск!\n");
        fclose(file);
        return 1;
    }

    printf("Запис [%d] успішно оновлено безпосередньо на диску!\n", index);
    fclose(file);
    return 0;
}
