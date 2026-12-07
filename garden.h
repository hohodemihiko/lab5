#ifndef GARDEN_H
#define GARDEN_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct {
    int   id;
    char  name[50];
    char  category[30];
    float price;
    int   quantity;
} Product;

typedef struct Node {
    Product data;
    struct Node *next;
} Node;

void printMenu(void);
void clearInputBuffer(void);
void readString(char *buf, int size);

void printAll(const Node *head);
void addProduct(Node **head);
void deleteProduct(Node **head);
void editProduct(Node *head);
void searchByName(const Node *head);
void searchByCategory(const Node *head);
void searchByPriceRange(const Node *head);

#endif