
#include <stdio.h>
#include <stdlib.h>

struct Product {
    int id;
    char name[30];
    int qty;
    float price;
};

void addProduct();
void viewProducts();
void searchProduct();
void updateStock();

int main() {
    int choice;

    do {
        printf("\n===== Inventory Management System =====\n");
        printf("1. Add Product\n");
        printf("2. View Products\n");
        printf("3. Search Product\n");
        printf("4. Update Stock\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addProduct(); break;
            case 2: viewProducts(); break;
            case 3: searchProduct(); break;
            case 4: updateStock(); break;
            case 5: printf("Exiting program...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while(choice != 5);

    return 0;
}


// Add product
void addProduct() {
    FILE *fp;
    struct Product p;

    fp = fopen("stock.dat", "ab");
    if(fp == NULL) {
        printf("File error!\n");
        return;
    }

    printf("Enter Product ID: ");
    scanf("%d", &p.id);
    printf("Enter Product Name: ");
    scanf("%s", p.name);
    printf("Enter Quantity: ");
    scanf("%d", &p.qty);
    printf("Enter Price: ");
    scanf("%f", &p.price);

    fwrite(&p, sizeof(p), 1, fp);
    fclose(fp);

    printf("Product added successfully!\n");
}

// View all products
void viewProducts() {
    FILE *fp;
    struct Product p;

    fp = fopen("stock.dat", "rb");
    if(fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("\nID\tName\tQty\tPrice\n");
    while(fread(&p, sizeof(p), 1, fp)) {
      
  printf("%d\t%s\t%d\t%.2f\n", p.id, p.name, p.qty, p.price);
    }
    fclose(fp);
}

// Search product
void searchProduct() {
    FILE *fp;
    struct Product p;
    int id, found = 0;

    printf("Enter Product ID to search: ");
    scanf("%d", &id);

    fp = fopen("stock.dat", "rb");
    if(fp == NULL) {
        printf("File error!\n");
        return;
    }

    while(fread(&p, sizeof(p), 1, fp)) {
        if(p.id == id) {
            printf("Product Found!\n");
            printf("ID: %d\nName: %s\nQuantity: %d\nPrice: %.2f\n",
                   p.id, p.name, p.qty, p.price);
            found = 1;
            break;
        }
    }
    fclose(fp);
    if(!found)
        printf("Product not found!\n");
}
// Update stock
void updateStock() {
    FILE *fp;
    struct Product p;
    int id, found = 0;

   
 printf("Enter Product ID to update: ");
    
scanf("%d", &id);

    fp = fopen("stock.dat", "rb+");
    if(fp == NULL) {
        printf("File error!\n");
        return;
    }

    while(fread(&p, sizeof(p), 1, fp)) {
        if(p.id == id) {
            printf("Enter new quantity: ");
            scanf("%d", &p.qty);

            fseek(fp, -sizeof(p), SEEK_CUR);
            fwrite(&p, sizeof(p), 1, fp);
            found = 1;
            break;
        }
    }
    fclose(fp);

    if(found)
        printf("Stock updated successfully!\n");
    else
        printf("Product not found!\n");
}

