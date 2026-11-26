#include <stdio.h>
#include <stddef.h>
#include <windows.h>

#define SIZE 7

int is_palindrome(const int *start_ptr, size_t len);

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    int arr1[SIZE] = {10, 25, 30, 99, 30, 25, 10};
    int arr2[SIZE] = {10, 25, 30, 99, 44, 25, 10};

    printf("Масив 1: ");
    const int *p = arr1;
    const int *end1 = arr1 + SIZE;
    while (p < end1) {
        printf("%d ", *p);
        p++;
    }
    printf("\nРезультат: %s\n\n", is_palindrome(arr1, SIZE) ? "Симетричний (паліндром)" : "Не симетричний");

    printf("Масив 2: ");
    p = arr2;
    const int *end2 = arr2 + SIZE;
    while (p < end2) {
        printf("%d ", *p);
        p++;
    }
    printf("\nРезультат: %s\n", is_palindrome(arr2, SIZE) ? "Симетричний (паліндром)" : "Не симетричний");

    return 0;
}

int is_palindrome(const int *start_ptr, size_t len) {
    if (start_ptr == NULL || len == 0) {
        return 0;
    }

    const int *left_ptr = start_ptr;
    const int *right_ptr = start_ptr + (len - 1);

    while (left_ptr < right_ptr) {
        ptrdiff_t dist = right_ptr - left_ptr;
        if (dist <= 0) {
            break;
        }
        if (*left_ptr != *right_ptr) {
            return 0;
        }
        left_ptr++;
        right_ptr--;
    }

    return 1;
}
