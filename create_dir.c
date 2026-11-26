/*
 * Лабораторная работа 1. Файлы и каталоги.
 * Программа создаёт заданный каталог со всем содержимым.
 *
 * Для работы с файлами используются ТОЛЬКО вызовы из раздела 1.2:
 * getcwd, open, close, read, write, ftruncate, link, symlink, mkdir.
 *
 * Сборка:  make   (или gcc -Wall -o create_dir create_dir.c)
 * Запуск:  ./create_dir
 */
#define _DEFAULT_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

/* Вывести причину ошибки и завершить программу. */
static void fail(const char *call, const char *path)
{
    fprintf(stderr, "Ошибка %s для \"%s\": %s\n", call, path, strerror(errno));
    exit(1);
}

/* write() может записать меньше, чем просили, поэтому пишем в цикле. */
static void write_full(int fd, const char *data, size_t len, const char *path)
{
    while (len > 0) {
        ssize_t done = write(fd, data, len);
        if (done < 0) {
            if (errno == EINTR)
                continue;
            fail("write", path);
        }
        data += done;
        len -= (size_t)done;
    }
}

/* Открыть новый файл на запись (старое содержимое стирается). */
static int open_new(const char *path)
{
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
    if (fd < 0)
        fail("open", path);
    return fd;
}

/* ---------- функции создания объектов ---------- */

static void new_dir(const char *path)
{
    if (mkdir(path, S_IRWXU) < 0)
        fail("mkdir", path);
    printf("[каталог]          %s\n", path);
}

static void new_empty_file(const char *path)
{
    close(open_new(path));
    printf("[пустой файл]      %s\n", path);
}

static void new_text_file(const char *path, const char *text)
{
    int fd = open_new(path);
    write_full(fd, text, strlen(text), path);
    close(fd);
    printf("[текст]            %s\n", path);
}

/* ftruncate увеличивает файл до size байт и дополняет его нулями. */
static void new_zero_file(const char *path, off_t size)
{
    int fd = open_new(path);
    if (ftruncate(fd, size) < 0)
        fail("ftruncate", path);
    close(fd);
    printf("[нули, %ld байт]   %s\n", (long)size, path);
}

/* Случайные данные читаем из /dev/urandom и переписываем в файл. */
static void new_random_file(const char *path, size_t size)
{
    int in = open("/dev/urandom", O_RDONLY);
    if (in < 0)
        fail("open", "/dev/urandom");

    int out = open_new(path);
    char chunk[1024];
    size_t left = size;
    while (left > 0) {
        size_t part = left > sizeof chunk ? sizeof chunk : left;
        ssize_t got = read(in, chunk, part);
        if (got <= 0)
            fail("read", "/dev/urandom");
        write_full(out, chunk, (size_t)got, path);
        left -= (size_t)got;
    }
    close(out);
    close(in);
    printf("[случ., %zu байт]  %s\n", size, path);
}

/* Символьная ссылка: target отсчитывается ОТ КАТАЛОГА САМОЙ ССЫЛКИ. */
static void new_symlink(const char *linkpath, const char *target)
{
    if (symlink(target, linkpath) < 0)
        fail("symlink", linkpath);
    printf("[симв. ссылка]     %s -> %s\n", linkpath, target);
}

/* Жёсткая ссылка: оба пути отсчитываются от рабочего каталога. */
static void new_hardlink(const char *linkpath, const char *existing)
{
    if (link(existing, linkpath) < 0)
        fail("link", linkpath);
    printf("[жёсткая ссылка]   %s = %s\n", linkpath, existing);
}

int main(void)
{
    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof cwd) == NULL)
        fail("getcwd", ".");
    printf("Создаю структуру в %s\n\n", cwd);

    /*
     * ===== ВАРИАНТ ЗАДАНИЯ (пример из методички) =====
     *
     * a/b/cat.txt   ("catts")
     *  /c/dog.txt   (пустой)
     *  /d           (символьная ссылка на c)
     *  /e/f.txt     (жёсткая ссылка на b/cat.txt)
     *  /e/g.bin     (500 байт, случайный)
     *  /e/h.bin     (35 байт, нули)
     *
     * Сначала каталоги, потом файлы, ссылки — после своих целей.
     */
    new_dir("a");
    new_dir("a/b");
    new_dir("a/c");
    new_dir("a/e");

    new_text_file("a/b/cat.txt", "catts\n");   /* \n — как у echo */
    new_empty_file("a/c/dog.txt");
    new_symlink("a/d", "c");
    new_hardlink("a/e/f.txt", "a/b/cat.txt");
    new_random_file("a/e/g.bin", 500);
    new_zero_file("a/e/h.bin", 35);

    printf("\nГотово. Проверка: tree a   или   ls -laRi a\n");
    return 0;
}
