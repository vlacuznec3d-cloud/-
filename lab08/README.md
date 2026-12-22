# Лабораторна робота № 8: Багатофайлова база даних контролерів СЕС (`devicedb`)

**Варіант:** 11 (Контролери сонячної електростанції `Inverter`)

## Архітектура модулів
* `include/config.h` — макроконстанти, діагностика `LOG_DEBUG` та профіль `-DMIN_EFFICIENCY`.
* `include/inverter.h`, `src/inverter.c` — структура `Inverter`, макрос `PERCENT(part, total)`, `static inline percent_i()` та функції вводу/виводу.
* `include/storage.h`, `src/storage.c` — бінарне збереження (`fwrite`), завантаження в купу (`malloc` + `fread`), модифікація на місці (`fseek`), лічильники `g_io_ops` та `s_error_count`.
* `include/analysis.h`, `src/analysis.c` — фільтрація за ККД (`< MIN_EFFICIENCY`), середня генерація та розрахунок частки (%) кожного інвертора.
* `src/main.c` — консольне меню (`switch-case`) та координація викликів.
* `experiments/macro_pitfalls.c` — демонстрація пасток макросів та переваг `static inline`.

## Команди збірки
* `make` (або `mingw32-make`) — стандартна інкрементальна збірка.
* `make debug` — збірка з діагностичним виводом (`-DDEBUG -g -O0`).
* `make clean` — очищення проміжних файлів (`build/`, `devicedb.exe`).

## Підтримувані прапорці компілятора
* `-DMIN_EFFICIENCY=90` — перевизначає поріг фільтрації ККД (за замовчуванням `85.0%`).
* `-DDEBUG` — активує діагностичні повідомлення `LOG_DEBUG(...)` у `stderr`.
