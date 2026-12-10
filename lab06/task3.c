#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    size_t samples = 5;

    float *left_channel = (float *)malloc(samples * sizeof(float));
    float *right_channel = (float *)malloc(samples * sizeof(float));

    if (left_channel == NULL || right_channel == NULL) {
        printf("Помилка виділення пам'яті під аудіобуфер!\n");
        free(left_channel);
        free(right_channel);
        return 1;
    }

    for (size_t i = 0; i < samples; i++) {
        left_channel[i] = -0.5f + (float)i * 0.2f;
        right_channel[i] = 0.5f - (float)i * 0.15f;
    }

    printf("Семпл | Лівий канал | Правий канал\n");
    for (size_t i = 0; i < samples; i++) {
        printf("  %zu   |    %6.2f   |    %6.2f\n", i, left_channel[i], right_channel[i]);
    }

    free(left_channel);
    left_channel = NULL;

    free(right_channel);
    right_channel = NULL;

    return 0;
}
