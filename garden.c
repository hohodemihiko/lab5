#include "garden.h"

void printMenu(void) {
    printf("\n=== БАЗА ДАННЫХ: САД ===\n");
    printf("1 - Показать все товары\n");
    printf("2 - Добавить товар\n");
    printf("3 - Удалить товар\n");
    printf("4 - Редактировать товар\n");
    printf("5 - Поиск по названию\n");
    printf("6 - Поиск по категории\n");
    printf("7 - Поиск по цене (диапазон)\n");
    printf("0 - Выход (с сохранением)\n");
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

void printAll(const Node *head) {
    if (head == NULL) {
        printf("База данных пуста.\n");
        return;
    }

    printf("\n%-5s %-25s %-15s %-10s %-8s\n", "ID", "Название", "Категория", "Цена", "Кол-во");
    printf("---------------------------------------------------------------\n");
    
    const Node *current = head;
    while (current != NULL) {
        printf("%-5d %-25s %-15s %-10.2f %-8d\n", 
               current->data.id, current->data.name, current->data.category, 
               current->data.price, current->data.quantity);
        current = current->next;
    }
    printf("---------------------------------------------------------------\n");
}


void addProduct(Node **head) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Ошибка: не удалось выделить память.\n");
        return;
    }

    int max_id = 0;
    Node *temp = *head;
    while (temp != NULL) {
        if (temp->data.id > max_id) max_id = temp->data.id;
        temp = temp->next;
    }
    newNode->data.id = max_id + 1;

    printf("Введите название: ");
    readString(newNode->data.name, sizeof(newNode->data.name));
    printf("Введите категорию: ");
    readString(newNode->data.category, sizeof(newNode->data.category));
    printf("Введите цену: ");
    scanf("%f", &newNode->data.price);
    clearInputBuffer();
    printf("Введите количество: ");
    scanf("%d", &newNode->data.quantity);
    clearInputBuffer();

    newNode->next = NULL;
    if (*head == NULL) {
        *head = newNode;
        Node *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
    printf("Товар успешно добавлен! (ID: %d)\n", newNode->data.id);
}


void deleteProduct(Node **head) {
    int id;
    printf("Введите ID товара для удаления: ");
    scanf("%d", &id);
    clearInputBuffer();

    Node *current = *head;
    Node *prev = NULL;


    while (current != NULL && current->data.id != id) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Товар с ID %d не найден.\n", id);
        return;
    }


    if (prev == NULL) {
        *head = current->next;
    } else {
        prev->next = current->next;
    }

    free(current);
    printf("Товар с ID %d успешно удален!\n", id);
}


void editProduct(Node *head) {
    int id;
    printf("Введите ID товара для редактирования: ");
    scanf("%d", &id);
    clearInputBuffer();

    Node *current = head;

    while (current != NULL && current->data.id != id) {
        current = current->next;
    }

    if (current == NULL) {
        printf("Товар с ID %d не найден.\n", id);
        return;
    }

    printf("Текущее название: %s\n", current->data.name);
    printf("Введите новое название (или Enter, чтобы оставить): ");
    char buffer[50];
    readString(buffer, sizeof(buffer));
    if (buffer[0] != '\0') {
        strcpy(current->data.name, buffer);
    }

    printf("Текущая категория: %s\n", current->data.category);
    printf("Введите новую категорию: ");
    readString(buffer, sizeof(buffer));
    if (buffer[0] != '\0') {
        strcpy(current->data.category, buffer);
    }

    printf("Текущая цена: %.2f\n", current->data.price);
    printf("Введите новую цену (или -1, чтобы оставить): ");
    float new_price;
    scanf("%f", &new_price);
    clearInputBuffer();
    if (new_price != -1.0f) {
        current->data.price = new_price;
    }

    printf("Текущее количество: %d\n", current->data.quantity);
    printf("Введите новое количество (или -1, чтобы оставить): ");
    int new_quantity;
    scanf("%d", &new_quantity);
    clearInputBuffer();
    if (new_quantity != -1) {
        current->data.quantity = new_quantity;
    }

    printf("Товар успешно отредактирован!\n");
}

void searchByName(const Node *head) {
    if (head == NULL) { printf("База пуста.\n"); return; }

    char query[50];
    printf("Введите часть названия для поиска: ");
    readString(query, sizeof(query));

    int found = 0;
    printf("\n--- Результаты поиска ---\n");
    
    const Node *current = head;
    while (current != NULL) {
        if (strstr(current->data.name, query) != NULL) {
            printf("ID: %-3d | Название: %-20s | Цена: %.2f\n", 
                   current->data.id, current->data.name, current->data.price);
            found++;
        }
        current = current->next;
    }
    
    if (found == 0) {
        printf("Ничего не найдено.\n");
    } else {
        printf("Найдено товаров: %d\n", found);
    }
}

void searchByCategory(const Node *head) {
    if (head == NULL) { printf("База пуста.\n"); return; }

    char query[30];
    printf("Введите категорию для поиска (например, 'Саженцы'): ");
    readString(query, sizeof(query));

    int found = 0;
    printf("\n--- Результаты поиска ---\n");
    
    const Node *current = head;
    while (current != NULL) {
        if (strcmp(current->data.category, query) == 0) {
            printf("ID: %-3d | Название: %-20s | Цена: %.2f\n", 
                   current->data.id, current->data.name, current->data.price);
            found++;
        }
        current = current->next;
    }
    
    if (found == 0) {
        printf("Ничего не найдено.\n");
    } else {
        printf("Найдено товаров: %d\n", found);
    }
}


void searchByPriceRange(const Node *head) {
    if (head == NULL) { printf("База пуста.\n"); return; }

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
    
    const Node *current = head;
    while (current != NULL) {
        if (current->data.price >= min_price && current->data.price <= max_price) {
            printf("ID: %-3d | Название: %-20s | Цена: %.2f\n", 
                   current->data.id, current->data.name, current->data.price);
            found++;
        }
        current = current->next;
    }
    
    if (found == 0) {
        printf("Ничего не найдено в этом диапазоне цен.\n");
    } else {
        printf("Найдено товаров: %d\n", found);
    }
}