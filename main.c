#include "garden.h"
#include "storage.h"

int main(void) {
    Database db;
    db.count = 0;

    loadFromFile(&db, "garden.txt");
    int choice;

    do {
        printMenu();
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            choice = -1;
        } else {
            clearInputBuffer();
        }

        switch (choice) {
            case 1: printAll(&db); break;
            case 2: addProduct(&db); break;
            case 3: deleteProduct(&db); break;
            case 4: editProduct(&db); break;
            case 5: searchByName(&db); break;
            case 6: searchByCategory(&db); break;
            case 7: searchByPriceRange(&db); break;
            case 8: /* sortByPrice(&db);        */ break;
            case 9: /* printStats(&db);         */ break;
            case 0: 
                saveToFile(&db, "garden.txt");
                printf("Выход...\n"); 
                break;
            default: printf("Неверный пункт\n");
        }
    } while (choice != 0);

    return 0;
}