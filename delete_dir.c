/*
 * Лабораторная работа 1 (средний уровень).
 * Рекурсивное удаление каталога.
 *
 * Используются только вызовы из раздела 1.2:
 * readlink, unlink, rmdir, scandir.
 *
 * Как отличить тип элемента без stat():
 *   1) readlink() успешен  -> это символьная ссылка, удаляем unlink()
 *      (саму ссылку, а не то, на что она указывает);
 *   2) unlink() успешен    -> это обычный файл (жёсткая ссылка);
 *   3) unlink() вернул EISDIR (Linux) / EPERM (POSIX) -> это каталог:
 *      обходим его через scandir(), затем rmdir().
 */
#define _DEFAULT_SOURCE
#include <dirent.h>
#include <unistd.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int remove_tree(const char *path)
{
    char tmp[1];
    if (readlink(path, tmp, sizeof tmp) >= 0) {        /* символьная ссылка */
        if (unlink(path) < 0) { perror(path); return -1; }
        return 0;
    }

    if (unlink(path) == 0)                              /* обычный файл */
        return 0;
    if (errno != EISDIR && errno != EPERM) {
        perror(path);
        return -1;
    }

    struct dirent **list;                               /* каталог */
    int n = scandir(path, &list, NULL, alphasort);
    if (n < 0) { perror(path); return -1; }

    int rc = 0;
    for (int i = 0; i < n; ++i) {
        const char *name = list[i]->d_name;
        if (strcmp(name, ".") != 0 && strcmp(name, "..") != 0) {
            char child[PATH_MAX];
            if (snprintf(child, sizeof child, "%s/%s", path, name)
                    >= (int)sizeof child) {
                fprintf(stderr, "Слишком длинный путь: %s/%s\n", path, name);
                rc = -1;
            } else if (remove_tree(child) < 0) {
                rc = -1;
            }
        }
        free(list[i]);
    }
    free(list);

    if (rc == 0 && rmdir(path) < 0) { perror(path); rc = -1; }
    return rc;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Использование: %s <каталог>\n", argv[0]);
        return 1;
    }
    const char *p = argv[1];
    if (strcmp(p, "/") == 0 || strcmp(p, ".") == 0 || strcmp(p, "..") == 0) {
        fprintf(stderr, "Отказ: удалять '%s' нельзя\n", p);
        return 1;
    }
    if (remove_tree(p) < 0) return 1;
    printf("Каталог %s удалён.\n", p);
    return 0;
}
