#!/bin/sh
# Лабораторная работа 1. Файлы и каталоги.
# Скрипт создаёт командами оболочки ту же структуру, что и программа create_dir.
#
#   a/b/cat.txt   ("catts")
#    /c/dog.txt   (пустой)
#    /d           (символьная ссылка на c)
#    /e/f.txt     (жёсткая ссылка на b/cat.txt)
#    /e/g.bin     (500 байт, случайные данные)
#    /e/h.bin     (35 байт, нули)
#
# Запуск:  chmod u+x create.sh && ./create.sh

set -e   # остановиться при первой же ошибке

if [ -e a ]; then
    echo "Каталог a уже существует. Удалите его: ./delete_dir a" >&2
    exit 1
fi

# --- каталоги ---
mkdir -p a/b a/c a/e

# --- файлы ---
echo catts > a/b/cat.txt                  # текст (echo добавляет \n)
touch a/c/dog.txt                         # пустой файл
head -c 500 /dev/urandom > a/e/g.bin      # 500 случайных байт
truncate -s 35 a/e/h.bin                  # 35 байт нулей

# --- ссылки ---
ln -s c a/d                               # симв. ссылка: путь от места ссылки
ln a/b/cat.txt a/e/f.txt                  # жёсткая ссылка на cat.txt

echo "Структура создана:"
if command -v tree >/dev/null 2>&1; then
    tree -a a
fi
ls -laRi a
