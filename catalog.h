#ifndef CATALOG_H
#define CATALOG_H

#define DB_FILE "glasses.bin"

typedef struct {
    int id;
    char name[50];
    double price;
    char type[50];
} Glasses;

typedef struct Node {
    Glasses item;
    struct Node *next;
} Node;

typedef struct {
    Node *first;
    Node *last;
    int n;
} Catalog;

int appendCatalog(Catalog *list, Glasses item);
Node *getGlasses(Catalog *list, int index);
int delGlasses(Catalog *list, int index);
void printGlasses(Glasses item, int index);
void printCatalog(Catalog *list);
void searchItem(Catalog *list, char name[], char type[]);
void freeCatalog(Catalog *list);
int saveToFile(Catalog *list, const char *filename);
int loadFromFile(Catalog *list, const char *filename);
void printMenu(void);
void cleanInputBuffer(void);
int readInt(const char *prompt, int *value);
int readLine(const char *prompt, char text[], int size);
int readGlasses(Glasses *item);

#endif
