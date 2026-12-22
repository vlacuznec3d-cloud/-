#include "storage.h"
#include <stdio.h>
#include <stdlib.h>

unsigned g_io_ops = 0;
static unsigned s_error_count = 0;

static FILE *open_file_safe(const char *filename, const char *mode) {
    FILE *f = fopen(filename, mode);
    if (f == NULL) {
        s_error_count++;
        LOG_DEBUG("Помилка відкриття %s (режим %s). Всього помилок: %u", filename, mode, s_error_count);
    }
    return f;
}

int storage_save_all(const char *filename, const Inverter *arr, size_t count) {
    FILE *file = open_file_safe(filename, "wb");
    if (file == NULL) {
        return 0;
    }
    size_t written = fwrite(arr, sizeof(Inverter), count, file);
    g_io_ops++;
    LOG_DEBUG("Записано %zu із %zu структур у %s", written, count, filename);
    fclose(file);
    return (written == count);
}

Inverter *storage_load(const char *filename, size_t *out_count) {
    if (out_count == NULL) {
        return NULL;
    }
    *out_count = 0;

    FILE *file = open_file_safe(filename, "rb");
    if (file == NULL) {
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    if (file_size <= 0 || file_size % (long)sizeof(Inverter) != 0) {
        fclose(file);
        return NULL;
    }

    size_t count = (size_t)file_size / sizeof(Inverter);
    Inverter *db = (Inverter *)malloc(count * sizeof(Inverter));
    if (db == NULL) {
        fclose(file);
        return NULL;
    }

    size_t read_items = fread(db, sizeof(Inverter), count, file);
    g_io_ops++;
    LOG_DEBUG("Вичитано %zu структур (розмір файлу %ld байт)", read_items, file_size);
    fclose(file);

    if (read_items != count) {
        free(db);
        return NULL;
    }

    *out_count = count;
    return db;
}

int storage_update_record(const char *filename, size_t index, const Inverter *updated) {
    if (updated == NULL) {
        return 0;
    }
    FILE *file = open_file_safe(filename, "rb+");
    if (file == NULL) {
        return 0;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    size_t total = (size_t)file_size / sizeof(Inverter);

    if (index >= total) {
        fclose(file);
        return 0;
    }

    long offset = (long)index * (long)sizeof(Inverter);
    LOG_DEBUG("Оновлення запису [%zu] за байтовим зміщенням %ld", index, offset);

    fseek(file, offset, SEEK_SET);
    size_t written = fwrite(updated, sizeof(Inverter), 1, file);
    g_io_ops++;
    fclose(file);

    return (written == 1);
}
