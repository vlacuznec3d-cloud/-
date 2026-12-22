#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "config.h"
#include "inverter.h"
#include "storage.h"
#include "analysis.h"

static void print_menu(void) {
    printf("\n--- МЕНЮ БАЗИ ДАНИХ СОНЯЧНИХ ІНВЕРТОРІВ (Поріг ККД: %.1f%%) ---\n", MIN_EFFICIENCY);
    printf("1. Створити початкову базу (6 записів)\n");
    printf("2. Переглянути всі записи\n");
    printf("3. Фільтрація (ККД < %.1f%%) та середня генерація\n", MIN_EFFICIENCY);
    printf("4. Сумарна генерація та частка (%%) кожного інвертора\n");
    printf("5. Модифікувати запис за індексом\n");
    printf("0. Вихід\n");
    printf("Ваш вибір: ");
}

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    int choice;

    while (1) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            break;
        }
        if (choice == 0) {
            break;
        }

        switch (choice) {
            case 1: {
                Inverter init_data[6] = {
                    {101, 45.2f, 96.5f, "Longi_HiMO5", 1},
                    {102, 31.8f, 82.0f, "Jinko_TigerPro", 0},
                    {103, 50.0f, 97.1f, "Trina_VertexS", 1},
                    {104, 28.4f, 79.5f, "JASolar_DeepBlue", 0},
                    {105, 48.6f, 88.5f, "Canadian_BiHiKu", 1},
                    {106, 39.0f, 84.2f, "Risen_TitanS", 1}
                };
                if (storage_save_all(DB_FILENAME, init_data, 6)) {
                    printf("Базу успішно створено (%s).\n", DB_FILENAME);
                } else {
                    printf("Помилка створення бази!\n");
                }
                break;
            }
            case 2: {
                size_t count = 0;
                Inverter *db = storage_load(DB_FILENAME, &count);
                if (db == NULL) {
                    printf("База порожня або не знайдена. Спочатку оберіть пункт 1.\n");
                    break;
                }
                inverter_print_header();
                for (size_t i = 0; i < count; i++) {
                    inverter_print_row(&db[i]);
                }
                free(db);
                db = NULL;
                break;
            }
            case 3: {
                size_t count = 0;
                Inverter *db = storage_load(DB_FILENAME, &count);
                if (db != NULL) {
                    analysis_filter_low_efficiency(db, count);
                    free(db);
                    db = NULL;
                } else {
                    printf("Не вдалося завантажити базу.\n");
                }
                break;
            }
            case 4: {
                size_t count = 0;
                Inverter *db = storage_load(DB_FILENAME, &count);
                if (db != NULL) {
                    analysis_generation_shares(db, count);
                    free(db);
                    db = NULL;
                } else {
                    printf("Не вдалося завантажити базу.\n");
                }
                break;
            }
            case 5: {
                size_t count = 0;
                Inverter *db = storage_load(DB_FILENAME, &count);
                if (db == NULL) {
                    printf("База не знайдена.\n");
                    break;
                }
                size_t idx;
                printf("Введіть індекс запису для оновлення (0..%zu): ", count - 1);
                if (scanf("%zu", &idx) == 1 && idx < count) {
                    Inverter updated;
                    if (inverter_input(&updated) && storage_update_record(DB_FILENAME, idx, &updated)) {
                        printf("Запис [%zu] успішно оновлено!\n", idx);
                    } else {
                        printf("Помилка оновлення запису.\n");
                    }
                } else {
                    printf("Некоректний індекс.\n");
                }
                free(db);
                db = NULL;
                break;
            }
            default:
                printf("Невідомий пункт меню.\n");
        }
    }

    printf("\nЗавершення роботи. Виконано дискових операцій I/O: %u\n", g_io_ops);
    return 0;
}
