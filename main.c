#include <stdio.h>
#include "catalog.h"

int main(void) {
    Catalog list = {NULL, NULL, 0};
    if (!loadFromFile(&list, DB_FILE)) {
        puts("Ошибка чтения базы данных.");
        return 1;
    }

    int choice;
    while (1) {
        printMenu();
        if (!readInt("Введите номер: ", &choice)) {
            if (feof(stdin)) break;
            puts("Введите число.");
            continue;
        }
        if (choice == 0) break;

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
                } else {
                    puts("Товар не найден.");
                }
                break;
            }
            case 4:
                printf("Количество товаров: %d\n", list.n);
                break;
            case 5: {
                char name[50], type[50];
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
                Node *node = getGlasses(&list, index);
                if (node == NULL) {
                    puts("Товар не найден.");
                } else if (readGlasses(&node->item)) {
                    puts("Товар изменён.");
                } else {
                    puts("Некорректные данные. Изменения отменены.");
                }
                break;
            }
            default:
                puts("Неизвестный пункт меню.");
        }
    }

    int saved = saveToFile(&list, DB_FILE);
    freeCatalog(&list);
    if (!saved) {
        puts("Ошибка сохранения базы данных.");
        return 1;
    }
    puts("База сохранена. Выход из программы.");
    return 0;
}
