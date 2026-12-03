#ifndef CATALOG_H
#define CATALOG_H

#include <stddef.h>

#define DB_FILE "glasses.bin"

typedef struct {
    int id;
    char name[50];
    double price;
    char type[50];
} Glasses;

typedef struct {
    Glasses* items;
    int n;
} Catalog;

// Работа с каталогом
int appendCatalog(Catalog* list, Glasses item);
Glasses* getGlasses(Catalog* list, int index);
int delGlasses(Catalog* list, int index);
void printCatalog(const Catalog* list);
void searchItem(const Catalog* list, const char* name, const char* type);
void freeCatalog(Catalog* list);

// Работа с файлами
int saveToFile(const Catalog* list, const char* filename);
int loadFromFile(Catalog* list, const char* filename);

// Интерфейс
void printMenu(void);
void cleanInputBuffer(void);
int readLine(const char* prompt, char* buffer, size_t size);
int readInt(const char* prompt, int* value);
int readGlasses(Glasses* item);

#endif
