#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_LINE_LENGTH 100

// ürünleri saklayacak struct
struct Product {
    int id;
    char name[50];
    char unit[20];
    int quantity;
};

int i;

// kullanýlacak tüm fonksiyonlar
void printMenu();
void printProducts(struct Product *products, int count);
void addProduct(struct Product *products, int *count, const char *filename);
void updateProduct(struct Product *products, int count, const char *filename);
void searchProductByName(struct Product *products, int count);
void increaseProductQuantity(struct Product *products, int count, const char *filename);
void decreaseProductQuantity(struct Product *products, int count, const char *filename);
void listAllProducts(struct Product *products, int count);
void writeProductsToFile(struct Product *products, int count, const char *filename);

int main() {
    FILE *file;
    char *filename = "product.txt";
    char line[MAX_LINE_LENGTH];
    struct Product products[MAX_PRODUCTS];
    int count = 0;
    int choice;
    
    // dosyayý aç
    file = fopen(filename, "r");
    if (file == NULL) {
        // dosya yoksa yeni dosya oluþtur ve ürünleri ekle
        printf("The file does not exist, a new file has been created: %s\n", filename);
        file = fopen(filename, "w");
        if (file == NULL) {
            printf("Could not create file: %s\n", filename);
            return 1;
        }

        struct Product defaultProducts[] = {
            {100, "Oil", "5 kg", 25},
            {101, "Milk", "1 kg", 30},
            {102, "Milk", "200 ml", 50},
            {103, "Egg", "10 pieces", 24},
            {104, "Cottage Cheese", "200 gr", 15},
            {200, "Lavender Liquid Soap", "1 kg", 10},
            {201, "Rose Liquid Soap", "1 kg", 12},
            {202, "Dalin Shampoo", "400 gr", 8},
            {203, "Dalin Shampoo", "600 gr", 12},
            {204, "Omo Washing Powder", "7 kg", 26},
            {205, "Finish Dishwasher Detergent", "78 pieces", 18}
        };
        int defaultCount = sizeof(defaultProducts) / sizeof(defaultProducts[0]);

        for (i = 0; i < defaultCount; i++) {
            products[i] = defaultProducts[i];
        }
        count = defaultCount;

        writeProductsToFile(products, count, filename);

        fclose(file);
    } else {
        // dosyadan verileri al ve struct ile tut
        while (fgets(line, sizeof(line), file)) {
            // satýrý parçalara ayýr - virgülle ayrýlmýþ olarak yazýlmasý için
            char *token;
            token = strtok(line, ",");

            // id
            products[count].id = atoi(token);

            // name
            token = strtok(NULL, ",");
            strcpy(products[count].name, token);

            // unit
            token = strtok(NULL, ",");
            strcpy(products[count].unit, token);

            // quantity
            token = strtok(NULL, ",");
            products[count].quantity = atoi(token);

            count++;
        }

        // dosyayý kapat
        fclose(file);
    }

    // fonksiyonla kullannýcýya menüyü göster ve seçim yaptýr - switch case yapýsýyla seçime göre gerekli fonksiyonu çaðýr
    do {
        printMenu();
        printf("Enter your choise:\n");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                addProduct(products, &count, filename);
                break;
            case 2:
                updateProduct(products, count, filename);
                break;
            case 3:
                searchProductByName(products, count);
                break;
            case 4:
                increaseProductQuantity(products, count, filename);
                break;
            case 5:
                decreaseProductQuantity(products, count, filename);
                break;
            case 6:
                listAllProducts(products, count);
                break;
            case 7:
                printf("The program is closing.\n");
                break;
            default:
                printf("Invalid selection! Please try again.\n");
        }
    } while (choice != 7);

    return 0;
}

// menüyü yazdýran fonksiyon
void printMenu() {
    printf("\n\n-*-*-*-*-*-*- MENU -*-*-*-*-*-*-\n\n");
    printf("1. Add a new product\n");
    printf("2. Update a product\n");
    printf("3. Search for a product with name\n");
    printf("4. Increase quantity of a product\n");
    printf("5. Decrease quantity of a product\n");
    printf("6. List all products\n");
    printf("7. Exit\n\n");
}

// ürünleri yazdýran fonksiyon
void printProducts(struct Product *products, int count) {
    for (i = 0; i < count; i++) {
        printf("%d,%s,%s,%d\n", products[i].id, products[i].name, products[i].unit, products[i].quantity);
    }
}

// yeni ürün ekleme fonksiyonu
void addProduct(struct Product *products, int *count, const char *filename) {
    struct Product newProduct;
    printf("Enter new product information:\n");
    printf("ID: ");
    scanf("%d", &newProduct.id);
    printf("Name: ");
    scanf("%s", newProduct.name);
    printf("Unit: ");
    scanf("%s", newProduct.unit);
    printf("Quantity: ");
    scanf("%d", &newProduct.quantity);

    products[*count] = newProduct;
    (*count)++;

    // dosyaya yeni ürünün bilgilerini ekle
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        printf("File could not be opened: %s\n", filename);
        return;
    }
    fprintf(file, "%d,%s,%s,%d\n", newProduct.id, newProduct.name, newProduct.unit, newProduct.quantity);
    fclose(file);

    printf("New product added.\n");
}

// ürün güncelleme fonksiyonu
void updateProduct(struct Product *products, int count, const char *filename) {
    int id;
    int found = 0;

    printf("Enter the ID of the product to be updated: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++) {
        if (products[i].id == id) {
            printf("Enter new ID: ");
            scanf("%d", &products[i].id);
            printf("Enter new name: ");
            scanf("%s", products[i].name);
            printf("Enter new unit: ");
            scanf("%s", products[i].unit);
            printf("Enter new quantity: ");
            scanf("%d", &products[i].quantity);
            printf("Product information has been updated.\n");

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("ID not found! Please enter a valid ID.\n");
        return;
    }
    
    writeProductsToFile(products, count, filename);
}


// isimle ürün arama fonksiyonu
void searchProductByName(struct Product *products, int count) {
    char name[50];
    int found = 0;

    printf("Enter the product name to be searched: ");
    scanf("%s", name);

    printf("Searched products:\n");
    for (i = 0; i < count; i++) {
        if (strcmp(products[i].name, name) == 0) {
            printf("%d,%s,%s,%d\n", products[i].id, products[i].name, products[i].unit, products[i].quantity);
            found = 1;
        }
    }

    if (!found) {
        printf("The requested product was not found.\n");
    }
}

// ürün adedini artýrma fonksiyonu
void increaseProductQuantity(struct Product *products, int count, const char *filename) {
    int id;
    int quantity;
    int found = 0;

    printf("Enter the ID of the product to be increased: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++) {
        if (products[i].id == id) {
            printf("Enter the quantity to be increased: ");
            scanf("%d", &quantity);
            products[i].quantity += quantity;
            printf("The number of products has been increased.\n");

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("ID not found! Please enter a valid ID.\n");
        return;
    }

    writeProductsToFile(products, count, filename);
}

// ürün adedini azaltma fonksiyonu
void decreaseProductQuantity(struct Product *products, int count, const char *filename) {
    int id;
    int quantity;
    int found = 0;

    printf("Enter the ID of the product to be reduced: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++) {
        if (products[i].id == id) {
            printf("Enter the quantity to be reduced: ");
            scanf("%d", &quantity);
            if (products[i].quantity >= quantity) {
                products[i].quantity -= quantity;
                printf("The number of products has been reduced.\n");
            } else {
                printf("There are not enough items!\n");
            }

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("ID not found! Please enter a valid ID.\n");
        return;
    }


    writeProductsToFile(products, count, filename);
}

// tüm ürünleri listeleyen fonksiyon
void listAllProducts(struct Product *products, int count) {
	printf("\n");
    printf("All products:\n");
    printProducts(products, count);
}

// ürün bilgilerini dosyaya yazan fonksiyon - (güncellemelerden sonra yeni hali için)
void writeProductsToFile(struct Product *products, int count, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("File could not be opened: %s\n", filename);
        return;
    }
    for (i = 0; i < count; i++) {
        fprintf(file, "%d,%s,%s,%d\n", products[i].id, products[i].name, products[i].unit, products[i].quantity);
    }
    fclose(file);
}


