#ifndef LAB08_STORAGE_H
#define LAB08_STORAGE_H

#include <stddef.h>
#include "inverter.h"

extern unsigned g_io_ops;

int storage_save_all(const char *filename, const Inverter *arr, size_t count);

/* УВАГА: Відповідальність за звільнення пам'яті (free) несе модуль, що викликав цю функцію! */
Inverter *storage_load(const char *filename, size_t *out_count);

int storage_update_record(const char *filename, size_t index, const Inverter *updated);

#endif /* LAB08_STORAGE_H */
