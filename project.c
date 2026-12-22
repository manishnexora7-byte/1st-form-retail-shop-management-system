
#include <stdio.h>
#include <string.h>

#define MAX 100

struct Product {
    int id;
    char name[50];
    float price;
    int quantity;
};

struct Product p[MAX];
int count = 0;
float totalSales = 0;

// Check whether product ID exists
int searchIndex(int id) {
    int i;
    for (i = 0; i < count; i++) {
        if (p[i].id == id)
            return i;
    }
    return -1;
}

// Add product
void addProduct() {
    int id;

    if (count >= MAX) {
        printf("\nInventory is full!\n");
        return;
    }

    printf("\nEnter Product ID: ");
    scanf("%d", &id);

    if (searchIndex(id) != -1) {
        printf("Product ID already exists!\n");
        return;
    }

    p[count].id = id;

    printf("Enter Product Name (without spaces): ");
    scanf("%49s", p[count].name);

    printf("Enter Price: ");
    scanf("%f", &p[count].price);

    printf("Enter Quantity: ");
    scanf("%d", &p[count].quantity);

    if (p[count].price < 0 || p[count].quantity < 0) {
        printf("Invalid price or quantity!\n");
        return;
    }

    count++;
    printf("\nProduct added successfully!\n");
}

// Display products
void displayProducts() {
    int i;

    if (count == 0) {
        printf("\nNo products available!\n");
        return;
    }

    printf("\n----------- INVENTORY -----------\n");
    printf("ID\tName\t\tPrice\tQuantity\n");

    for (i = 0; i < count; i++) {
        printf("%d\t%-12s\t%.2f\t%d\n",
               p[i].id, p[i].name,
               p[i].price, p[i].quantity);
    }
}

// Search product
void searchProduct() {
    int id, index;

    printf("\nEnter Product ID to search: ");
    scanf("%d", &id);

    index = searchIndex(id);

    if (index == -1) {
        printf("Product not found!\n");
    } else {
        printf("\nProduct Found!\n");
        printf("ID: %d\n", p[index].id);
        printf("Name: %s\n", p[index].name);
        printf("Price: %.2f\n", p[index].price);
        printf("Quantity: %d\n", p[index].quantity);
    }
}

// Update product
void updateProduct() {
    int id, index;

    printf("\nEnter Product ID to update: ");
    scanf("%d", &id);

    index = searchIndex(id);

    if (index == -1) {
        printf("Product not found!\n");
        return;
    }

    printf("Enter New Price: ");
    scanf("%f", &p[index].price);

    printf("Enter New Quantity: ");
    scanf("%d", &p[index].quantity);

    if (p[index].price < 0 || p[index].quantity < 0) {
        printf("Invalid values! Please update again.\n");
        return;
    }

    printf("Product updated successfully!\n");
}

// Delete product
void deleteProduct() {
    int id, index, i;

    printf("\nEnter Product ID to delete: ");
    scanf("%d", &id);

    index = searchIndex(id);

    if (index == -1) {
        printf("Product not found!\n");
        return;
    }

    for (i = index; i < count - 1; i++) {
        p[i] = p[i + 1];
    }

    count--;
    printf("Product deleted successfully!\n");
}

// Generate bill
void generateBill() {
    int id, qty, index;
    float amount, billTotal = 0;

    if (count == 0) {
        printf("\nInventory is empty!\n");
        return;
    }

    printf("\n----------- CUSTOMER BILL -----------\n");

    while (1) {
        printf("\nEnter Product ID (0 to finish): ");
        scanf("%d", &id);

        if (id == 0)
            break;

        index = searchIndex(id);

        if (index == -1) {
            printf("Product not found!\n");
            continue;
        }

        printf("Enter Quantity: ");
        scanf("%d", &qty);

        if (qty <= 0) {
            printf("Invalid quantity!\n");
            continue;
        }

        if (qty > p[index].quantity) {
            printf("Insufficient stock! Available: %d\n",
                   p[index].quantity);
            continue;
        }

        amount = p[index].price * qty;
        billTotal += amount;
        p[index].quantity -= qty;

        printf("%s x %d = Rs. %.2f\n",
               p[index].name, qty, amount);
    }

    if (billTotal > 0) {
        printf("\n-------------------------------------\n");
        printf("Total Bill: Rs. %.2f\n", billTotal);
        printf("-------------------------------------\n");

        totalSales += billTotal;
        printf("Thank you for shopping!\n");
    } else {
        printf("\nNo items purchased.\n");
    }
}

// Display total sales
void displaySales() {
    printf("\n----------- SALES REPORT -----------\n");
    printf("Total Sales: Rs. %.2f\n", totalSales);
    printf("------------------------------------\n");
}

// Main function
int main() {
    int choice;

    do {
        printf("\n\n====================================");
        printf("\n   RETAIL SHOP MANAGEMENT SYSTEM");
        printf("\n====================================");
        printf("\n1. Add Product");
        printf("\n2. Display Products");
        printf("\n3. Search Product");
        printf("\n4. Update Product");
        printf("\n5. Delete Product");
        printf("\n6. Generate Bill");
        printf("\n7. Sales Report");
        printf("\n8. Exit");
        printf("\n====================================");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addProduct();
                break;

            case 2:
                displayProducts();
                break;

            case 3:
                searchProduct();
                break;

            case 4:
                updateProduct();
                break;

            case 5:
                deleteProduct();
                break;

            case 6:
                generateBill();
                break;

            case 7:
                displaySales();
                break;

            case 8:
                printf("\nThank you! Exiting program...\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 8);

    return 0;
}

