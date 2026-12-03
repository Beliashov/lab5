#include <stdio.h>
#include "catalog.h"

int main(void) {
    Catalog list = {NULL, 0};
    if (!loadFromFile(&list, DB_FILE)) {
        puts("Ошибка чтения базы данных.");
        return 1;
    }

    int choice;
    while (1) {
        printMenu();
        if (!readInt("Введите номер: ", &choice)) {
            if (feof(stdin)) break;
            puts("Ошибка ввода. Введите число.");
            continue;
        }

        int changed = 0;
        switch (choice) {
            case 1:
                printCatalog(&list);
                break;

            case 2: {
                Glasses item;
                if (!readGlasses(&item)) {
                    puts("Некорректные данные.");
                } else if (appendCatalog(&list, item)) {
                    puts("Товар добавлен.");
                    changed = 1;
                } else {
                    puts("Ошибка выделения памяти.");
                }
                break;
            }

            case 3: {
                int index;
                printCatalog(&list);
                if (readInt("Введите индекс для удаления: ", &index) &&
                    delGlasses(&list, index)) {
                    puts("Товар удалён.");
                    changed = 1;
                } else {
                    puts("Товар с таким индексом не найден.");
                }
                break;
            }

            case 4:
                printf("Количество товаров: %d\n", list.n);
                break;

            case 5: {
                char name[50];
                char type[50];
                if (readLine("Введите название: ", name, sizeof(name)) &&
                    readLine("Введите тип: ", type, sizeof(type))) {
                    searchItem(&list, name, type);
                }
                break;
            }

            case 6: {
                int index;
                printCatalog(&list);
                if (!readInt("Введите индекс для редактирования: ", &index)) {
                    puts("Некорректный индекс.");
                    break;
                }
                Glasses* item = getGlasses(&list, index);
                if (item == NULL) {
                    puts("Товар с таким индексом не найден.");
                    break;
                }
                printf("Редактируем: %s\n", item->name);
                if (readGlasses(item)) {
                    puts("Товар изменён.");
                    changed = 1;
                } else {
                    puts("Некорректные данные. Изменения отменены.");
                }
                break;
            }

            case 0:
                puts("Выход из программы...");
                break;

            default:
                puts("Неизвестный пункт меню.");
        }

        if (changed && !saveToFile(&list, DB_FILE)) {
            puts("Ошибка сохранения базы данных.");
        }
        if (choice == 0) break;
    }

    int saved = saveToFile(&list, DB_FILE);
    freeCatalog(&list);
    if (!saved) {
        puts("Ошибка сохранения базы данных.");
        return 1;
    }
    return 0;
}
