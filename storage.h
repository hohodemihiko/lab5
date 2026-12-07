#ifndef STORAGE_H
#define STORAGE_H

#include "garden.h"

void loadFromFile(Node **head, const char *filename);
void saveToFile(const Node *head, const char *filename);

#endif