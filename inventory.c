#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

#define MAX_TRIES 3
#define ITEM_FILE "items.txt"

typedef struct {
    char itemName[100];
    int quantity;
} Item;

void takeinput(char ch[], int size) {
    fgets(ch, size, stdin);
    ch[strcspn(ch, "\n")] = '\0';
}

void takepassword(char pwd[], int size) {
    int i = 0;
    char ch;
    printf("Password: ");
    while (1) {
        ch = getch();
        if (ch == 13 || ch == 9) { 
            pwd[i] = '\0';
            break;
        } 
        else if (ch == 8) {
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        } 
        else if (i < size - 1) {
            pwd[i++] = ch;
            printf("*");
        }
    }
    printf("\n");
}

void addItem();
void viewItems();
void searchItem();

int main() {
    system("color 0b");

    char username[100], password[100];
    int loginAttempts = 0;
    int choice;

    system("cls");
    printf("\t\t====================================================\n");
    printf("\t\t  Welcome to Restaurant Inventory Management System \n");
    printf("\t\t====================================================\n\n");

    while (loginAttempts < MAX_TRIES) {
        printf("Please log in to continue\n");
        printf("Username: ");
        takeinput(username, sizeof(username));
        
        takepassword(password, sizeof(password));

        if (strcmp(username, "project") == 0 && strcmp(password, "12345") == 0) {
            printf("\nLogin successful! Loading menu...\n\n");
            break;
        } else {
            printf("Incorrect username or password.\n\n");
            loginAttempts++;
            if (loginAttempts < MAX_TRIES) {
                printf("Attempts remaining: %d\n\n", MAX_TRIES - loginAttempts);
            } else {
                printf("No attempts left. Exiting program.\n");
                return 0;
            }
        }
    }

    do {
        printf("\n========== MENU ==========\n");
        printf("1. Add Item\n");
        printf("2. View Items\n");
        printf("3. Search Item\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1: addItem(); break;
            case 2: viewItems(); break;
            case 3: searchItem(); break;
            case 4:
                printf("Exiting the program.\n");
                printf("\n\t\t\tTHANK YOU!\n");
                break;
            default:
                printf("Invalid choice. Please choose again.\n");
        }

    } while (choice != 4);

    return 0;
}

void addItem() {
    Item newItem;
    FILE *file;

    printf("Enter item name: ");
    takeinput(newItem.itemName, sizeof(newItem.itemName));
    printf("Enter quantity: ");
    scanf("%d", &newItem.quantity);
    getchar();

    file = fopen(ITEM_FILE, "a");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    fprintf(file, "%s %d\n", newItem.itemName, newItem.quantity);
    fclose(file);

    printf("Item added successfully!\n");
}

void viewItems() {
    Item tempItem;
    FILE *file;

    file = fopen(ITEM_FILE, "r");
    if (file == NULL) {
        printf("No items found. File empty or missing.\n");
        return;
    }

    printf("\n===== Inventory Items =====\n");
    while (fscanf(file, "%s %d", tempItem.itemName, &tempItem.quantity) != EOF) {
        printf("Name: %s  |  Quantity: %d\n", tempItem.itemName, tempItem.quantity);
    }

    fclose(file);
}

void searchItem() {
    char searchName[100];
    Item tempItem;
    int found = 0;
    FILE *file;

    printf("Enter item name to search: ");
    takeinput(searchName, sizeof(searchName));

    file = fopen(ITEM_FILE, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    while (fscanf(file, "%s %d", tempItem.itemName, &tempItem.quantity) != EOF) {
        if (strcmp(tempItem.itemName, searchName) == 0) {
            printf("\nItem Found!\n");
            printf("Name: %s, Quantity: %d\n", tempItem.itemName, tempItem.quantity);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nItem not found.\n");
    }

    fclose(file);
}
