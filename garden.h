#ifndef GARDEN_H
#define GARDEN_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PRODUCTS 100

typedef struct {
    int   id;
    char  name[50];
    char  category[30];
    float price;
    int   quantity;
} Product;

typedef struct {
    Product items[MAX_PRODUCTS];
    int     count;
} Database;

void printMenu(void);
void clearInputBuffer(void);
void printAll(const Database *db);
void addProduct(Database *db);
void readString(char *buf, int size);
void deleteProduct(Database *db);
void editProduct(Database *db);
void searchByName(const Database *db);
void searchByCategory(const Database *db);
void searchByPriceRange(const Database *db);

#endif