#include "storage.h"
#include "garden.h"
#include <stdio.h>

void saveToFile(const Database *db, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("Ошибка: не удалось открыть файл для записи.\n");
        return;
    }

    for (int i = 0; i < db->count; i++) {
        const Product *p = &db->items[i];
        fprintf(f, "%d\n", p->id);
        fprintf(f, "%s\n", p->name);
        fprintf(f, "%s\n", p->category);
        fprintf(f, "%.2f\n", p->price);
        fprintf(f, "%d\n", p->quantity);
    }

    fclose(f);
    printf("Данные сохранены в файл %s\n", filename);
}

void loadFromFile(Database *db, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return; 
    }

    db->count = 0;
    
    while (db->count < MAX_PRODUCTS && fscanf(f, "%d\n", &db->items[db->count].id) == 1) {
        Product *p = &db->items[db->count];
        
        fgets(p->name, sizeof(p->name), f);
        p->name[strcspn(p->name, "\n")] = '\0';
        
        fgets(p->category, sizeof(p->category), f);
        p->category[strcspn(p->category, "\n")] = '\0';
        
        fscanf(f, "%f\n", &p->price);
        fscanf(f, "%d\n", &p->quantity);
        
        db->count++;
    }

    fclose(f);
    printf("Загружено товаров из файла: %d\n", db->count);
}