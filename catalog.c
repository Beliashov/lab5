#include "catalog.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void catalog_init(Catalog *catalog) {
    catalog->first = NULL;
    catalog->last = NULL;
    catalog->n = 0;
}

void catalog_free(Catalog *catalog) {
    Glasses *current = catalog->first;
    while (current != NULL) {
        Glasses *next = current->next;
        free(current);
        current = next;
    }
    catalog_init(catalog);
}

static int valid_data(int id, const char *name, double price,
                      const char *type) {
    return id > 0 && name && *name && strlen(name) < TEXT_SIZE &&
           type && *type && strlen(type) < TEXT_SIZE &&
           isfinite(price) && price >= 0.0;
}

const Glasses *catalog_find_id(const Catalog *catalog, int id) {
    for (const Glasses *p = catalog->first; p != NULL; p = p->next) {
        if (p->id == id) return p;
    }
    return NULL;
}

int catalog_add(Catalog *catalog, int id, const char *name,
                double price, const char *type) {
    if (!valid_data(id, name, price, type) || catalog_find_id(catalog, id))
        return 0;
    Glasses *node = calloc(1, sizeof *node);
    if (node == NULL) return 0;
    node->id = id;
    strcpy(node->name, name);
    node->price = price;
    strcpy(node->type, type);
    node->next = NULL;
    if (catalog->last != NULL)
        catalog->last->next = node;
    else
        catalog->first = node;
    catalog->last = node;
    ++catalog->n;
    return 1;
}

int catalog_delete(Catalog *catalog, int id) {
    Glasses *prev = NULL;
    Glasses *current = catalog->first;
    while (current != NULL && current->id != id) {
        prev = current;
        current = current->next;
    }
    if (current == NULL) return 0;
    if (prev != NULL)
        prev->next = current->next;
    else
        catalog->first = current->next;
    if (catalog->last == current)
        catalog->last = prev;
    free(current);
    --catalog->n;
    return 1;
}

int catalog_edit(Catalog *catalog, int id, const char *name,
                 double price, const char *type) {
    if (!valid_data(id, name, price, type)) return 0;
    for (Glasses *p = catalog->first; p != NULL; p = p->next) {
        if (p->id == id) {
            char new_name[TEXT_SIZE], new_type[TEXT_SIZE];
            strcpy(new_name, name);
            strcpy(new_type, type);
            strcpy(p->name, new_name);
            strcpy(p->type, new_type);
            p->price = price;
            return 1;
        }
    }
    return 0;
}

size_t catalog_count(const Catalog *catalog) {
    return catalog->n;
}

static void print_item(const Glasses *p) {
    printf("ID: %d | Название: %s | Цена: %.2f | Тип: %s\n",
           p->id, p->name, p->price, p->type);
}

void catalog_print(const Catalog *catalog) {
    if (catalog->first == NULL) puts("Каталог пуст.");
    for (const Glasses *p = catalog->first; p != NULL; p = p->next)
        print_item(p);
}

void catalog_search_name(const Catalog *catalog, const char *name) {
    int found = 0;
    for (const Glasses *p = catalog->first; p != NULL; p = p->next) {
        if (strstr(p->name, name)) {
            print_item(p);
            found = 1;
        }
    }
    if (!found) puts("Товары не найдены.");
}

void catalog_search_type(const Catalog *catalog, const char *type) {
    int found = 0;
    for (const Glasses *p = catalog->first; p != NULL; p = p->next) {
        if (strstr(p->type, type)) {
            print_item(p);
            found = 1;
        }
    }
    if (!found) puts("Товары не найдены.");
}


