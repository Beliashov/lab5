#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "catalog.h"

int appendCatalog(Catalog* list, Glasses item) {
    Glasses* temp = realloc(list->items, (list->n + 1) * sizeof(Glasses));
    if (temp == NULL) return 0;

    list->items = temp;
    list->items[list->n] = item;
    list->n++;
    return 1;
}

Glasses* getGlasses(Catalog* list, int index) {
    if (index < 0 || index >= list->n) return NULL;
    return &list->items[index];
}

int delGlasses(Catalog* list, int index) {
    if (index < 0 || index >= list->n) return 0;

    for (int i = index; i < list->n - 1; i++) {
        list->items[i] = list->items[i + 1];
    }
    list->n--;

    if (list->n == 0) {
        free(list->items);
        list->items = NULL;
    }
    return 1;
}

void printCatalog(const Catalog* list) {
    if (list->n == 0) {
        printf("Каталог пуст.\n");
        return;
    }

    for (int i = 0; i < list->n; i++) {
        Glasses g = list->items[i];
        printf("[%d] ID: %d | Название: %s | Цена: %.2f руб. | Тип: %s\n",
               i, g.id, g.name, g.price, g.type);
    }
}

void searchItem(const Catalog* list, const char* name, const char* type) {
    int found = 0;
    for (int i = 0; i < list->n; i++) {
        Glasses g = list->items[i];
        if (strcmp(g.name, name) == 0 && strcmp(g.type, type) == 0) {
            printf("[%d] ID: %d | Название: %s | Цена: %.2f руб. | Тип: %s\n",
                   i, g.id, g.name, g.price, g.type);
            found = 1;
        }
    }
    if (found == 0) printf("Товар не найден.\n");
}

void freeCatalog(Catalog* list) {
    free(list->items);
    list->items = NULL;
    list->n = 0;
}

int saveToFile(const Catalog* list, const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) return 0;

    if (fwrite(&list->n, sizeof(int), 1, file) != 1) {
        fclose(file);
        return 0;
    }
    if (list->n > 0) {
        if (fwrite(list->items, sizeof(Glasses), list->n, file) != (size_t)list->n) {
            fclose(file);
            return 0;
        }
    }
    return fclose(file) == 0;
}

int loadFromFile(Catalog* list, const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) return 1;

    int count;
    if (fread(&count, sizeof(int), 1, file) != 1 || count < 0) {
        fclose(file);
        return 0;
    }

    if (count > 0) {
        list->items = malloc(count * sizeof(Glasses));
        if (list->items == NULL) {
            fclose(file);
            return 0;
        }
        if (fread(list->items, sizeof(Glasses), count, file) != (size_t)count) {
            freeCatalog(list);
            fclose(file);
            return 0;
        }
    }
    list->n = count;
    fclose(file);
    return 1;
}

void printMenu(void) {
    printf("\n=== МАГАЗИН ОПТИКИ ===\n");
    printf("1. Показать каталог\n");
    printf("2. Добавить очки\n");
    printf("3. Удалить очки\n");
    printf("4. Узнать количество товаров\n");
    printf("5. Найти очки по названию и типу\n");
    printf("6. Редактировать очки\n");
    printf("0. Выход\n");
}

void cleanInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int readLine(const char* prompt, char* buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) return 0;
    if (strchr(buffer, '\n') == NULL) {
        cleanInputBuffer();
        return 0;
    }
    buffer[strcspn(buffer, "\n")] = '\0';
    return buffer[0] != '\0';
}

int readInt(const char* prompt, int* value) {
    printf("%s", prompt);
    int result = scanf("%d", value);
    cleanInputBuffer();
    return result == 1;
}

int readGlasses(Glasses* item) {
    Glasses g = {0};
    if (!readInt("Введите ID: ", &g.id) || g.id <= 0) return 0;
    if (!readLine("Введите название очков: ", g.name, sizeof(g.name))) return 0;

    printf("Введите цену (руб.): ");
    int result = scanf("%lf", &g.price);
    cleanInputBuffer();
    if (result != 1 || g.price < 0) return 0;

    if (!readLine("Введите тип очков: ", g.type, sizeof(g.type))) return 0;
    *item = g;
    return 1;
}
