#ifndef LAB08_CONFIG_H
#define LAB08_CONFIG_H

#define DB_FILENAME "database.bin"
#define MAX_RECORDS 100
#define MODEL_LEN 24

#ifndef MIN_EFFICIENCY
#define MIN_EFFICIENCY 85.0f
#endif

#ifdef DEBUG
#include <stdio.h>
#define LOG_DEBUG(...) \
    do { \
        fprintf(stderr, "[DEBUG %s:%d] ", __FILE__, __LINE__); \
        fprintf(stderr, __VA_ARGS__); \
        fputc('\n', stderr); \
    } while (0)
#else
#define LOG_DEBUG(...) ((void)0)
#endif

#endif /* LAB08_CONFIG_H */
