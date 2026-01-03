#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Product {
    int id;
    char name[50];
    int qty;
    float price;
    float total;
};

void addProducts();
void displayProducts();
void searchProduct();

int main() {
    int choice;

    while (1) {
        printf("\n==== SHOP MANAGEMENT MENU ====\n");
        printf("1. Add Products\n");
        printf("2. Display Products & Total Bill\n");
        printf("3. Search Product by ID\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addProducts();
                break;
            case 2:
                displayProducts();
                break;
            case 3:
                searchProduct();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void addProducts() {
    FILE *fp;
    struct Product p;
    int i;

    fp = fopen("products.dat", "ab");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter details for 5 products:\n");
    for (i = 0; i < 5; i++) {
        printf("\nProduct %d\n", i + 1);
        printf("Enter Product ID: ");
        scanf("%d", &p.id);
        printf("Enter Product Name: ");
        scanf("%s", p.name);
        printf("Enter Quantity: ");
        scanf("%d", &p.qty);
        printf("Enter Price: ");
        scanf("%f", &p.price);

        p.total = p.qty * p.price;

        fwrite(&p, sizeof(p), 1, fp);
    }

    fclose(fp);
    printf("\nProducts added successfully!\n");
}

void displayProducts() {
    FILE *fp;
    struct Product p;
    float grandTotal = 0;

    fp = fopen("products.dat", "rb");
    if (fp == NULL) {
        printf("No records found! Add products first.\n");
        return;
    }

    printf("\n==================== PRODUCTS LIST ====================\n");
    printf("ID\tName\tQty\tPrice\tTotal\n");
    printf("-------------------------------------------------------\n");

    while (fread(&p, sizeof(p), 1, fp) == 1) {
        printf("%d\t%s\t%d\t%.2f\t%.2f\n", p.id, p.name, p.qty, p.price, p.total);
        grandTotal += p.total;
    }

    printf("-------------------------------------------------------\n");
    printf("TOTAL BILL = %.2f\n", grandTotal);

    fclose(fp);
}

void searchProduct() {
    FILE *fp;
    struct Product p;
    int searchID;
    int found = 0;

    fp = fopen("products.dat", "rb");
    if (fp == NULL) {
        printf("No records found! Add products first.\n");
        return;
    }

    printf("\nEnter Product ID to search: ");
    scanf("%d", &searchID);

    while (fread(&p, sizeof(p), 1, fp) == 1) {
        if (p.id == searchID) {
            printf("\nProduct Found!\n");
            printf("ID: %d\n", p.id);
            printf("Name: %s\n", p.name);
            printf("Quantity: %d\n", p.qty);
            printf("Price: %.2f\n", p.price);
            printf("Total Price: %.2f\n", p.total);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Product with ID %d not found!\n", searchID);
    }

    fclose(fp);
}