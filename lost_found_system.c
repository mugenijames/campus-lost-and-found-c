#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 100
#define FILE_NAME "items.txt"

struct Item {
    int id;
    char type[10];
    char name[50];
    char category[30];
    char description[100];
    char location[50];
    char date[20];
};

struct Item items[MAX_ITEMS];
int itemCount = 0;

/* Function declarations */
void menu();
void addItem(char type[]);
void viewItems(char type[]);
void searchItem();
void deleteItem();
void saveToFile();
void loadFromFile();

int main() {
    int choice;

    loadFromFile();   // Load saved data at startup

    while (1) {
        menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                addItem("Lost");
                break;
            case 2:
                addItem("Found");
                break;
            case 3:
                viewItems("Lost");
                break;
            case 4:
                viewItems("Found");
                break;
            case 5:
                searchItem();
                break;
            case 6:
                deleteItem();
                break;
            case 7:
                saveToFile();
                printf("Data saved. Exiting program...\n");
                return 0;
            default:
                printf("Invalid choice. Try again.\n");
        }
    }
}

void menu() {
    printf("\n==============================\n");
    printf("  LOST AND FOUND SYSTEM\n");
    printf("==============================\n");
    printf("1. Report Lost Item\n");
    printf("2. Report Found Item\n");
    printf("3. View Lost Items\n");
    printf("4. View Found Items\n");
    printf("5. Search Item\n");
    printf("6. Delete Item\n");
    printf("7. Save and Exit\n");
}

void addItem(char type[]) {
    if (itemCount >= MAX_ITEMS) {
        printf("Storage full.\n");
        return;
    }

    struct Item *item = &items[itemCount];
    item->id = itemCount + 1;
    strcpy(item->type, type);

    printf("Item name: ");
    fgets(item->name, sizeof(item->name), stdin);

    printf("Category: ");
    fgets(item->category, sizeof(item->category), stdin);

    printf("Description: ");
    fgets(item->description, sizeof(item->description), stdin);

    printf("Location: ");
    fgets(item->location, sizeof(item->location), stdin);

    printf("Date: ");
    fgets(item->date, sizeof(item->date), stdin);

    itemCount++;
    printf("Item recorded successfully.\n");
}

void viewItems(char type[]) {
    int found = 0;

    printf("\n--- %s Items ---\n", type);

    for (int i = 0; i < itemCount; i++) {
        if (strcmp(items[i].type, type) == 0) {
            printf("ID: %d\n", items[i].id);
            printf("Name: %s", items[i].name);
            printf("Category: %s", items[i].category);
            printf("Description: %s", items[i].description);
            printf("Location: %s", items[i].location);
            printf("Date: %s\n", items[i].date);
            found = 1;
        }
    }

    if (!found) {
        printf("No items found.\n");
    }
}

void searchItem() {
    char name[50];
    int found = 0;

    printf("Enter item name to search: ");
    fgets(name, sizeof(name), stdin);

    for (int i = 0; i < itemCount; i++) {
        if (strstr(items[i].name, name) != NULL) {
            printf("\nID: %d\n", items[i].id);
            printf("Type: %s\n", items[i].type);
            printf("Name: %s", items[i].name);
            printf("Location: %s", items[i].location);
            found = 1;
        }
    }

    if (!found) {
        printf("Item not found.\n");
    }
}

void deleteItem() {
    int id;
    printf("Enter item ID to delete: ");
    scanf("%d", &id);
    getchar();

    if (id < 1 || id > itemCount) {
        printf("Invalid ID.\n");
        return;
    }

    for (int i = id - 1; i < itemCount - 1; i++) {
        items[i] = items[i + 1];
        items[i].id = i + 1;
    }

    itemCount--;
    printf("Item deleted successfully.\n");
}

void saveToFile() {
    FILE *file = fopen(FILE_NAME, "w");

    if (file == NULL) {
        printf("Error saving file.\n");
        return;
    }

    fprintf(file, "%d\n", itemCount);

    for (int i = 0; i < itemCount; i++) {
        fprintf(file, "%d\n", items[i].id);
        fprintf(file, "%s", items[i].type);
        fprintf(file, "%s", items[i].name);
        fprintf(file, "%s", items[i].category);
        fprintf(file, "%s", items[i].description);
        fprintf(file, "%s", items[i].location);
        fprintf(file, "%s", items[i].date);
    }

    fclose(file);
}

void loadFromFile() {
    FILE *file = fopen(FILE_NAME, "r");

    if (file == NULL) {
        return;  // File does not exist yet
    }

    fscanf(file, "%d\n", &itemCount);

    for (int i = 0; i < itemCount; i++) {
        fscanf(file, "%d\n", &items[i].id);
        fgets(items[i].type, sizeof(items[i].type), file);
        fgets(items[i].name, sizeof(items[i].name), file);
        fgets(items[i].category, sizeof(items[i].category), file);
        fgets(items[i].description, sizeof(items[i].description), file);
        fgets(items[i].location, sizeof(items[i].location), file);
        fgets(items[i].date, sizeof(items[i].date), file);
    }

    fclose(file);
}
