//Momin Faisal 25k-0001
#include <stdio.h>
#include <string.h>

char customerName[100];
char customerCNIC[20];

char productCodes[4][4] = {"001", "002", "003", "004"};
int stock[4] = {50, 10, 20, 8};
float prices[4] = {100, 200, 300, 150};

char cartCodes[50][4];
int cartQuantities[50];
int cartItemCount = 0;
double totalBill = 0.0;
double finalBill = 0.0;
int discountApplied = 0;

void getCustomerInfo() {
    printf("Enter Customer Name: ");
    getchar(); 
    fgets(customerName, 100, stdin);
    customerName[strcspn(customerName, "\n")] = 0;

    printf("Enter Customer CNIC: ");
    fgets(customerCNIC, 20, stdin);
    customerCNIC[strcspn(customerCNIC, "\n")] = 0;
    printf("Customer information saved.\n");
}

void displayInventory() {
    printf("\n--- Current Inventory ---\n");
    printf("Product code\tQuantity in stock\tPrice per product\n");
    printf("----------------------------------------------------------\n");
    for (int i = 0; i < 4; i++) {
        printf("%-15s\t%-17d\t%-17.2f\n", productCodes[i], stock[i], prices[i]);
    }
    printf("----------------------------------------------------------\n");
}

int findProductIndex(char code[]) {
    for (int i = 0; i < 4; i++) {
        if (strcmp(productCodes[i], code) == 0) {
            return i;
        }
    }
    return -1;
}

void updateInventory(int index, int quantity) {
    stock[index] -= quantity;
}

void addItemToCart() {
    char code[4];
    int quantity;
    printf("Enter Product code: ");
    scanf("%s", code);

    int index = findProductIndex(code);
    if (index == -1) {
        printf("Error: Invalid product code.\n");
        return;
    }

    printf("Enter quantity: ");
    scanf("%d", &quantity);

    if (quantity <= 0) {
        printf("Error: Invalid quantity.\n");
        return;
    }

    if (quantity > stock[index]) {
        printf("Error: Not enough stock. Available: %d\n", stock[index]);
        return;
    }

    strcpy(cartCodes[cartItemCount], code);
    cartQuantities[cartItemCount] = quantity;
    cartItemCount++;
    
    updateInventory(index, quantity);
    printf("Item added to cart and inventory updated.\n");
}

void displayTotalBill() {
    totalBill = 0.0;
    discountApplied = 0;

    for (int i = 0; i < cartItemCount; i++) {
        int index = findProductIndex(cartCodes[i]);
        totalBill += cartQuantities[i] * prices[index];
    }

    printf("Your total bill is: %.2f\n", totalBill);
    finalBill = totalBill;

    char promo[10];
    printf("Do you have a promo code? (yes/no): ");
    scanf("%s", promo);

    if (strcmp(promo, "yes") == 0) {
        printf("Enter promo code: ");
        scanf("%s", promo);
        if (strcmp(promo, "Eid2025") == 0) {
            finalBill = totalBill * 0.75;
            discountApplied = 1;
            printf("Promo code applied! 25%% discount given.\n");
        } else {
            printf("Invalid promo code.\n");
        }
    }
    printf("Proceed to 'Show Invoice' to finalize.\n");
}

void showInvoice() {
    printf("\n--- FINAL INVOICE ---\n");
    printf("Customer Name: %s\n", customerName);
    printf("Customer CNIC: %s\n", customerCNIC);
    printf("-----------------------\n");
    printf("Items Purchased:\n");
    for (int i = 0; i < cartItemCount; i++) {
        int index = findProductIndex(cartCodes[i]);
        printf("  - Code: %s, Qty: %d, Price: %.2f, Subtotal: %.2f\n",
               cartCodes[i], cartQuantities[i], prices[index],
               cartQuantities[i] * prices[index]);
    }
    printf("-----------------------\n");
    printf("Total Bill (Before Discount): %.2f\n", totalBill);
    if (discountApplied) {
        printf("Discount (25%%): -%.2f\n", totalBill * 0.25);
        printf("Final Bill (After Discount): %.2f\n", finalBill);
    } else {
        printf("Final Bill: %.2f\n", finalBill);
    }
    printf("-----------------------\n");
    printf("Thank you for shopping!\n");
}

int main() {
    int choice = 0;

    while (choice != 7) {
        printf("\n--- Supermarket Menu ---\n");
        printf("1. Enter Customer Information\n");
        printf("2. Display Inventory\n");
        printf("3. Add Item to Cart\n");
        printf("4. Display Total Bill & Apply Promo\n");
        printf("5. Show Invoice\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                getCustomerInfo();
                break;
            case 2:
                displayInventory();
                break;
            case 3:
                addItemToCart();
                break;
            case 4:
                displayTotalBill();
                break;
            case 5:
                showInvoice();
                cartItemCount = 0;
                totalBill = 0.0;
                finalBill = 0.0;
                break;
            case 6:
                printf("Exiting system.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}
