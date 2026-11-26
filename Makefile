# Лабораторная работа 1. Файлы и каталоги
CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -O2
PROGS   = create_dir delete_dir

all: $(PROGS)

%: %.c
	$(CC) $(CFLAGS) -o $@ $<

# make run    — создать каталог программой и показать результат
run: create_dir
	./create_dir
	ls -laRi a

# make script — создать каталог sh-скриптом
script:
	sh ./create.sh

# make remove — удалить каталог программой
remove: delete_dir
	./delete_dir a

# make clean  — удалить собранные программы и каталог a
clean:
	rm -f $(PROGS)
	rm -rf a

.PHONY: all run script remove clean
