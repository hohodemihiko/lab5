#include "garden.h"
#include "storage.h"

int main(void) {
    Node *head = NULL;

    loadFromFile(&head, "garden.txt");

    int choice;
    do {
        printMenu();
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer(); choice = -1;
        } else {
            clearInputBuffer();
        }

        switch (choice) {
            case 1: printAll(head); break;
            case 2: addProduct(&head); break;
            case 3: deleteProduct(&head); break;
            case 4: editProduct(head); break;
            case 5: searchByName(head); break;
            case 6: searchByCategory(head); break;
            case 7: searchByPriceRange(head); break;
            case 0: 
                saveToFile(head, "garden.txt"); 
                printf("Выход...\n"); 
                break;
            default: printf("Неверный пункт\n");
        }
    } while (choice != 0);

    return 0;
}