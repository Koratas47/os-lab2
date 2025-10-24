#define _POSIX_C_SOURCE 200809L  // включає getopt і optarg

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>  // для getopt, optarg, optind
#include <string.h>
#include <errno.h>

// Програма читає файл і виводить його вміст
int main(int argc, char *argv[]) {
    int opt;
    char *filename = NULL;  // ім'я файлу
    FILE *file;

    // Парсинг аргументів
    while ((opt = getopt(argc, argv, "f:h")) != -1) {
        switch (opt) {
            case 'f':
                filename = optarg; // зберігаємо ім'я файлу
                break;
            case 'h':
                printf("Використання: %s -f <filename>\n", argv[0]);
                return 0;
            default:
                fprintf(stderr, "Невідомий параметр\n");
                return 1;
        }
    }

    if (!filename) {
        fprintf(stderr, "Помилка: не вказано файл\n");
        return 1;
    }

    // Відкриваємо файл для читання
    file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Не можу відкрити файл '%s': %s\n", filename, strerror(errno));
        return 1;
    }

    // Читаємо і виводимо построково
    char buffer[256];
    int line = 1;
    while (fgets(buffer, sizeof(buffer), file)) {
        printf("%4d | %s", line++, buffer);
    }

    fclose(file);
    return 0;
}
