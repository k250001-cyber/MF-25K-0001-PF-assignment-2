
//momin faisal 25k-0001
#include <stdio.h>
#include <string.h>

int isbns[100];
char titles[100][50];
float prices[100];
int quantities[100];
int bookCount = 0;

int findBookByISBN(int isbn) {
    for (int i = 0; i < bookCount; i++) {
        if (isbns[i] == isbn) {
            return i;
        }
    }
    return -1;
}

void addNewBook() {
    if (bookCount >= 100) {
        printf("Inventory is full. Cannot add more books.\n");
        return;
    }

    int isbn;
    printf("Enter ISBN: ");
    scanf("%d", &isbn);

    if (findBookByISBN(isbn) != -1) {
        printf("Error: A book with this ISBN already exists.\n");
        return;
    }

    isbns[bookCount] = isbn;

    printf("Enter Title: ");
    getchar();
    fgets(titles[bookCount], 50, stdin);
    titles[bookCount][strcspn(titles[bookCount], "\n")] = 0;

    printf("Enter Price: ");
    scanf("%f", &prices[bookCount]);

    printf("Enter Quantity: ");
    scanf("%d", &quantities[bookCount]);

    bookCount++;
    printf("Book added successfully.\n");
}

void processSale() {
    int isbn;
    printf("Enter ISBN of the book sold: ");
    scanf("%d", &isbn);

    int index = findBookByISBN(isbn);

    if (index == -1) {
        printf("Error: Book not found.\n");
        return;
    }

    int numSold;
    printf("Enter number of copies sold: ");
    scanf("%d", &numSold);

    if (numSold > quantities[index]) {
        printf("Error: Out of stock. Only %d copies available.\n", quantities[index]);
    } else {
        quantities[index] -= numSold;
        printf("Sale processed. Remaining quantity: %d\n", quantities[index]);
    }
}

void generateLowStockReport() {
    printf("\n--- Low Stock Report (Quantity < 5) ---\n");
    printf("ISBN\t\tPrice\t\tQuantity\tTitle\n");
    printf("------------------------------------------------------------------\n");
    
    int found = 0;
    for (int i = 0; i < bookCount; i++) {
        if (quantities[i] < 5) {
            printf("%-10d\t$%-10.2f\t%-10d\t%s\n", isbns[i], prices[i], quantities[i], titles[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("No books are currently low on stock.\n");
    }
    printf("------------------------------------------------------------------\n");
}

int main() {
    int choice = 0;

    while (choice != 4) {
        printf("\n--- Liberty Books Inventory Management ---\n");
        printf("1. Add New Book\n");
        printf("2. Process a Sale\n");
        printf("3. Generate Low-Stock Report\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addNewBook();
                break;
            case 2:
                processSale();
                break;
            case 3:
                generateLowStockReport();
                break;
            case 4:
                printf("Exiting system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}
