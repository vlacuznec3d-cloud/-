#include <stdio.h>
#include <windows.h>

#define BUF_SIZE 256

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    char str[BUF_SIZE];

    printf("Введіть рядок для аналізу: ");
    if (fgets(str, sizeof(str), stdin) == NULL) {
        return 1;
    }

    int found = 0;
    int i = 0;

    while (str[i] != '\0') {
        if (str[i] != '\n' && str[i] != '\r') {
            if (str[i + 1] != '\0' && str[i] == str[i + 1]) {
                if (str[i + 2] != '\0' && str[i] == str[i + 2]) {
                    found = 1;
                    printf("Знайдено повторення! Символ '%c' повторюється 3 або більше разів поспіль.\n", str[i]);
                    break;
                }
            }
        }
        i++;
    }

    if (!found) {
        printf("У введеному рядку немає символів, які повторюються 3 або більше разів поспіль.\n");
    }

    return 0;
}
