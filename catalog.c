#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "catalog.h"

int appendCatalog(Catalog *list, Glasses item) {
    Node *node = malloc(sizeof(Node));
    if (node == NULL) return 0;

    node->item = item;
    node->next = NULL;

    if (list->first == NULL) {
        list->first = node;
    } else {
        list->last->next = node;
    }
    list->last = node;
    list->n++;
    return 1;
}

Node *getGlasses(Catalog *list, int index) {
    if (index < 0 || index >= list->n) return NULL;

    Node *current = list->first;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    return current;
}

int delGlasses(Catalog *list, int index) {
    if (index < 0 || index >= list->n) return 0;

    Node *current = getGlasses(list, index);
    Node *prev = getGlasses(list, index - 1);

    if (prev == NULL) {
        list->first = current->next;
    } else {
        prev->next = current->next;
    }

    if (current == list->last) {
        list->last = prev;
    }
    free(current);
    list->n--;
    return 1;
}

void printGlasses(Glasses item, int index) {
    printf("[%d] ID: %d | Название: %s | Цена: %.2f руб. | Тип: %s\n",
           index, item.id, item.name, item.price, item.type);
}

void printCatalog(Catalog *list) {
    if (list->first == NULL) {
        puts("Каталог пуст.");
    }
    Node *current = list->first;
    int i = 0;
    while (current != NULL) {
        printGlasses(current->item, i);
        current = current->next;
        i++;
    }
}

void searchItem(Catalog *list, char name[], char type[]) {
    Node *current = list->first;
    int i = 0;
    int found = 0;
    while (current != NULL) {
        if (strcmp(current->item.name, name) == 0 &&
            strcmp(current->item.type, type) == 0) {
            printGlasses(current->item, i);
            found = 1;
        }
        current = current->next;
        i++;
    }
    if (found == 0) puts("Товар не найден.");
}

void freeCatalog(Catalog *list) {
    while (list->first != NULL) {
        Node *temp = list->first;
        list->first = temp->next;
        free(temp);
    }
    list->last = NULL;
    list->n = 0;
}

int saveToFile(Catalog *list, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) return 0;

    if (fwrite(&list->n, sizeof(int), 1, file) != 1) {
        fclose(file);
        return 0;
    }
    Node *current = list->first;
    while (current != NULL) {
        if (fwrite(&current->item, sizeof(Glasses), 1, file) != 1) {
            fclose(file);
            return 0;
        }
        current = current->next;
    }
    return fclose(file) == 0;
}

int loadFromFile(Catalog *list, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) return 1;

    int count;
    if (fread(&count, sizeof(int), 1, file) != 1 || count < 0) {
        fclose(file);
        return 0;
    }
    if (count == 0) {
        fclose(file);
        return 1;
    }

    // Динамический массив нужен только для чтения базы из файла.
    Glasses *items = malloc(count * sizeof(Glasses));
    if (items == NULL) {
        fclose(file);
        return 0;
    }
    if (fread(items, sizeof(Glasses), count, file) != (size_t)count) {
        free(items);
        fclose(file);
        return 0;
    }
    fclose(file);

    // Переносим данные из массива в связный список.
    for (int i = 0; i < count; i++) {
        if (!appendCatalog(list, items[i])) {
            free(items);
            freeCatalog(list);
            return 0;
        }
    }
    free(items);
    return 1;
}

void printMenu(void) {
    puts("\n=== МАГАЗИН ОПТИКИ ===");
    puts("1. Показать каталог");
    puts("2. Добавить очки");
    puts("3. Удалить очки");
    puts("4. Узнать количество товаров");
    puts("5. Найти очки по названию и типу");
    puts("6. Редактировать очки");
    puts("0. Выход");
}

void cleanInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int readInt(const char *prompt, int *value) {
    printf("%s", prompt);
    int result = scanf("%d", value);
    cleanInputBuffer();
    return result == 1;
}

int readLine(const char *prompt, char text[], int size) {
    printf("%s", prompt);
    if (fgets(text, size, stdin) == NULL) return 0;
    if (strchr(text, '\n') == NULL) {
        cleanInputBuffer();
        return 0;
    }
    text[strcspn(text, "\n")] = '\0';
    return text[0] != '\0';
}

int readGlasses(Glasses *item) {
    Glasses g = {0};
    if (!readInt("Введите ID: ", &g.id) || g.id <= 0) return 0;
    if (!readLine("Введите название очков: ", g.name, sizeof(g.name))) return 0;

    printf("Введите цену (руб.): ");
    int result = scanf("%lf", &g.price);
    cleanInputBuffer();
    if (result != 1 || !(g.price >= 0)) return 0;

    if (!readLine("Введите тип очков: ", g.type, sizeof(g.type))) return 0;
    *item = g;
    return 1;
}

