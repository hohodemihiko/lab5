#include <storage.h>

void loadFromFile(Node **head, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return;

    *head = NULL;
    char buffer[100];
    
    while (fgets(buffer, sizeof(buffer), f) != NULL) {
        Node *newNode = (Node*)malloc(sizeof(Node));
        newNode->data.id = atoi(buffer);
        
        fgets(newNode->data.name, sizeof(newNode->data.name), f);
        newNode->data.name[strcspn(newNode->data.name, "\n")] = '\0';
        
        fgets(newNode->data.category, sizeof(newNode->data.category), f);
        newNode->data.category[strcspn(newNode->data.category, "\n")] = '\0';
        
        fgets(buffer, sizeof(buffer), f);
        newNode->data.price = atof(buffer);
        
        fgets(buffer, sizeof(buffer), f);
        newNode->data.quantity = atoi(buffer);
        
        newNode->next = NULL;
        
        // Добавляем в конец
        if (*head == NULL) {
            *head = newNode;
        } else {
            Node *temp = *head;
            while (temp->next != NULL) temp = temp->next;
            temp->next = newNode;
        }
    }
    fclose(f);
}