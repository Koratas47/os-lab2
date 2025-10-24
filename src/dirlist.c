#define _POSIX_C_SOURCE 200809L  // для getopt

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>   // getopt, optarg, optind
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <string.h>
#include <errno.h>

// Функція для виводу прав доступу до файлу
void print_permissions(mode_t mode) {
    printf( (S_ISDIR(mode)) ? "d" : "-");
    printf( (mode & S_IRUSR) ? "r" : "-");
    printf( (mode & S_IWUSR) ? "w" : "-");
    printf( (mode & S_IXUSR) ? "x" : "-");
    printf( (mode & S_IRGRP) ? "r" : "-");
    printf( (mode & S_IWGRP) ? "w" : "-");
    printf( (mode & S_IXGRP) ? "x" : "-");
    printf( (mode & S_IROTH) ? "r" : "-");
    printf( (mode & S_IWOTH) ? "w" : "-");
    printf( (mode & S_IXOTH) ? "x" : "-");
    printf("  ");
}

int main(int argc, char *argv[]) {
    int opt;
    int l_flag = 0; // прапорець для довгого списку

    // парсимо аргументи
    while ((opt = getopt(argc, argv, "lh")) != -1) {
        switch(opt) {
            case 'l':
                l_flag = 1;
                break;
            case 'h':
                printf("Використання: %s [-l] [каталог]\n", argv[0]);
                return 0;
            default:
                fprintf(stderr, "Невідомий параметр: -%c\n", optopt);
                return 1;
        }
    }

    char *dir_name;
    if (optind < argc) {
        dir_name = argv[optind];
    } else {
        dir_name = "."; // поточний каталог
    }

    DIR *dir = opendir(dir_name);
    if (!dir) {
        fprintf(stderr, "Не можу відкрити каталог '%s': %s\n", dir_name, strerror(errno));
        return 1;
    }

    struct dirent *entry;
    struct stat st;
    char path[512];

    while ((entry = readdir(dir)) != NULL) {
        snprintf(path, sizeof(path), "%s/%s", dir_name, entry->d_name);
        if (l_flag) {
            if (stat(path, &st) == 0) {
                print_permissions(st.st_mode);
            } else {
                printf("??????????  ");
            }
        }
        printf("%s\n", entry->d_name);
    }

    closedir(dir);
    return 0;
}
