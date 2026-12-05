#include "garden.h"

void printMenu(void) {
    printf("\n=== Сад ===\n");
    printf("1 - показать все товары\n");
    printf("2 - добавить товар\n");
    printf("3 - удалить товар\n");
    printf("4 - редактировать товар\n");
    printf("5 - поиск по названию\n");
    printf("6 - поиск по категории\n");
    printf("7 - поиск по цене\n");
    printf("0 - выход\n");
    printf("Выбор: ");
}

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

void readString(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

void printAll(const Database *db) {
    if (db->count == 0) {
        printf("База данных пуста.\n");
        return;
    }

    printf("\n%-5s %-25s %-15s %-10s %-8s\n", "ID", "Название", "Категория", "Цена", "Кол-во");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < db->count; i++) {
        const Product *p = &db->items[i];
        printf("%-5d %-25s %-15s %-10.2f %-8d\n", 
               p->id, p->name, p->category, p->price, p->quantity);
    }
    printf("---------------------------------------------------------------\n");
}

void addProduct(Database *db) {
    if (db->count >= MAX_PRODUCTS) {
        printf("Ошибка: База данных заполнена!\n");
        return;
    }

    Product *p = &db->items[db->count];

    p->id = (db->count == 0) ? 1 : db->items[db->count - 1].id + 1;

    printf("Введите название: ");
    readString(p->name, sizeof(p->name));
    printf("Введите категорию: ");
    readString(p->category, sizeof(p->category));

    printf("Введите цену: ");
    scanf("%f", &p->price);
    clearInputBuffer();

    printf("Введите количество: ");
    scanf("%d", &p->quantity);
    clearInputBuffer();

    db->count++;
    printf("Товар успешно добавлен! (ID: %d)\n", p->id);
}

void deleteProduct(Database *db) {
    int id;
    printf("Введите ID товара для удаления: ");
    scanf("%d", &id);
    clearInputBuffer();

    int pos = -1;
    for (int i = 0; i < db->count; i++) {
        if (db->items[i].id == id) {
            pos = i;
            break;
        }
    }


    if (pos == -1) {
        printf("Товар с ID %d не найден.\n", id);
        return;
    }


    for (int i = pos; i < db->count - 1; i++) {
        db->items[i] = db->items[i + 1];
    }

    db->count--;
    printf("Товар с ID %d успешно удален!\n", id);
}

void editProduct(Database *db) {
    int id;
    printf("Введите ID товара для редактирования: ");
    scanf("%d", &id);
    clearInputBuffer();

    int pos = -1;
    for (int i = 0; i < db->count; i++) {
        if (db->items[i].id == id) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf("Товар с ID %d не найден.\n", id);
        return;
    }

    
    Product *p = &db->items[pos];
    
    printf("Текущее название: %s\n", p->name);
    printf("Введите новое название (или нажмите Enter, чтобы оставить): ");
    char buffer[50];
    readString(buffer, sizeof(buffer));
    if (buffer[0] != '\0') {
        strcpy(p->name, buffer);
    }

    printf("Текущая категория: %s\n", p->category);
    printf("Введите новую категорию: ");
    readString(buffer, sizeof(buffer));
    if (buffer[0] != '\0') {
        strcpy(p->category, buffer);
    }

    printf("Текущая цена: %.2f\n", p->price);
    printf("Введите новую цену (или -1, чтобы оставить): ");
    float new_price;
    scanf("%f", &new_price);
    clearInputBuffer();
    if (new_price != -1.0f) {
        p->price = new_price;
    }

    printf("Текущее количество: %d\n", p->quantity);
    printf("Введите новое количество (или -1, чтобы оставить): ");
    int new_quantity;
    scanf("%d", &new_quantity);
    clearInputBuffer();
    if (new_quantity != -1) {
        p->quantity = new_quantity;
    }

    printf("Товар успешно отредактирован!\n");
}


void searchByName(const Database *db) {
    if (db->count == 0) { printf("База пуста.\n"); return; }

    char query[50];
    printf("Введите часть названия для поиска: ");
    readString(query, sizeof(query));

    int found = 0;
    printf("\n--- Результаты поиска ---\n");
    for (int i = 0; i < db->count; i++) {
        if (strstr(db->items[i].name, query) != NULL) {
            printf("ID: %-3d | Название: %-20s | Цена: %.2f\n", 
                   db->items[i].id, db->items[i].name, db->items[i].price);
            found++;
        }
    }
    
    if (found == 0) {
        printf("Ничего не найдено.\n");
    } else {
        printf("Найдено товаров: %d\n", found);
    }
}

void searchByCategory(const Database *db) {
    if (db->count == 0) { printf("База пуста.\n"); return; }

    char query[30];
    printf("Введите категорию для поиска (например, 'Саженцы'): ");
    readString(query, sizeof(query));

    int found = 0;
    printf("\n--- Результаты поиска ---\n");
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->items[i].category, query) == 0) {
            printf("ID: %-3d | Название: %-20s | Цена: %.2f\n", 
                   db->items[i].id, db->items[i].name, db->items[i].price);
            found++;
        }
    }
    
    if (found == 0) {
        printf("Ничего не найдено.\n");
    } else {
        printf("Найдено товаров: %d\n", found);
    }
}

void searchByPriceRange(const Database *db) {
    if (db->count == 0) { printf("База пуста.\n"); return; }

    float min_price, max_price;
    printf("Введите минимальную цену: ");
    scanf("%f", &min_price);
    printf("Введите максимальную цену: ");
    scanf("%f", &max_price);
    clearInputBuffer();

    if (min_price > max_price) {
        float temp = min_price;
        min_price = max_price;
        max_price = temp;
    }

    int found = 0;
    printf("\n--- Результаты поиска ---\n");
    for (int i = 0; i < db->count; i++) {
        if (db->items[i].price >= min_price && db->items[i].price <= max_price) {
            printf("ID: %-3d | Название: %-20s | Цена: %.2f\n", 
                   db->items[i].id, db->items[i].name, db->items[i].price);
            found++;
        }
    }
    
    if (found == 0) {
        printf("Ничего не найдено в этом диапазоне цен.\n");
    } else {
        printf("Найдено товаров: %d\n", found);
    }
}