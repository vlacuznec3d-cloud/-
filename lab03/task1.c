#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#define SIZE 15

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    int arr[SIZE];
    srand((unsigned int)time(NULL));

    for (int i = 0; i < SIZE; i++) {
        arr[i] = (rand() % 101) - 50;
    }

    printf("Вихідний масив:\n");
    for (int i = 0; i < SIZE; i++) { 
        printf("%4d", arr[i]); 
    }
    printf("\n\n");

    for (int i = 0; i < SIZE / 2; i++) {
        int temp = arr[i];
        arr[i] = arr[SIZE - 1 - i];
        arr[SIZE - 1 - i] = temp;
    }

    printf("Перетворений масив (Реверс):\n");
    for (int i = 0; i < SIZE; i++) { 
        printf("%4d", arr[i]); 
    }
    printf("\n");
    return 0;
}
