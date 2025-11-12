#include <stdio.h>
#include <stdlib.h>     
#include <string.h>     
#include <conio.h>      

#define MAX_MENU_ITEMS 7
#define MAX_ORDER_ITEMS 20
#define TAX_RATE 0.05 

typedef struct {
    int id;
    char name[30];
    double price;
} MenuItem;

typedef struct {
    MenuItem item;
    int quantity;
} OrderItem;

MenuItem menu[MAX_MENU_ITEMS] = {
    {1, "Attikan Estate Espresso", 150.00},
    {2, "Vienna Roast Latte", 220.00},
    {3, "Cold Brew", 180.00},
    {4, "Classic Cappuccino", 210.00},
    {5, "Croissant", 120.00},
    {6, "Almond Biscotti", 60.00},
    {7, "Banana Bread Slice", 140.00}
};

OrderItem currentOrder[MAX_ORDER_ITEMS];
int orderCount = 0;
char customerName[50]; 

void clearScreen();
void printHeader(const char* title);
void displayMenu();
MenuItem* findItemById(int id);
void takeOrder();
void displayBill();
void processPayment(double total);
void clearInputBuffer();


int main() {
    clearScreen();
    printHeader("WELCOME TO BLUE TOKAI"); 
    
    printf("\n\tPlease enter your name: ");
    fgets(customerName, 50, stdin);
    customerName[strcspn(customerName, "\n")] = 0;


    clearScreen(); 
    displayMenu();
    takeOrder();

    if (orderCount > 0) {
        displayBill();
    } else {
        clearScreen();
        printHeader("No items ordered. Goodbye!");
    }

    
    printf("\n\n\tThank you for visiting Blue Tokai, %s!\n", customerName);
    printf("\tPress any key to exit...");
    getch(); 

    return 0;
}


void clearScreen() {
    system("cls");
}


void printHeader(const char* title) {
    int width = 44;
    int title_len = strlen(title);
    int padding = (width - title_len - 2) / 2; 

    printf("\n\t");
    printf("\xC9"); 
    for (int i = 0; i < width; i++) printf("\xCD"); 
    printf("\xBB\n"); 

    printf("\t\xBA");
    for (int i = 0; i < padding; i++) printf(" ");
    printf(" %s ", title);
    for (int i = 0; i < width - padding - title_len - 2; i++) printf(" ");
    printf("\xBA\n"); 

    printf("\t");
    printf("\xC8"); 
    for (int i = 0; i < width; i++) printf("\xCD");
    printf("\xBC\n\n"); 
}



void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}


void displayMenu() {
    printHeader("MENU - BLUE TOKAI");
    printf("\t\xC9\xCD\xCD\xCD\xCD\xCB\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCB\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xBB\n");
    printf("\t\xBA ID \xBA         Item Name         \xBA  Price   \xBA\n");
    printf("\t\xCC\xCD\xCD\xCD\xCD\xCE\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCE\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xB9\n");

    for (int i = 0; i < MAX_MENU_ITEMS; i++) {
        printf("\t\xBA %-2d \xBA %-23s \xBA Rs.%7.2f \xBA\n", menu[i].id, menu[i].name, menu[i].price);
    }
    
    printf("\t\xC8\xCD\xCD\xCD\xCD\xCA\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCA\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xBC\n");
}


MenuItem* findItemById(int id) {
    for (int i = 0; i < MAX_MENU_ITEMS; i++) {
        if (menu[i].id == id) {
            return &menu[i];
        }
    }
    return NULL;
}


void takeOrder() {
    int id, quantity;

    while (1) {
        printf("\n\tEnter Item ID to add (or 0 to Finish): ");
        if (scanf("%d", &id) != 1) {
            printf("\n\t[!] Invalid input! Please enter a number.\n");
            clearInputBuffer();
            continue;
        }

        if (id == 0) {
            break; 
        }

        MenuItem* item = findItemById(id);
        if (item == NULL) {
            printf("\n\t[!] Invalid Item ID! Please try again.\n");
            continue;
        }

        printf("\tEnter Quantity for %s: ", item->name);
        if (scanf("%d", &quantity) != 1 || quantity <= 0) {
            printf("\n\t[!] Invalid Quantity! Must be 1 or more.\n");
            clearInputBuffer();
            continue;
        }
        
        clearInputBuffer(); 

        
        currentOrder[orderCount].item = *item;
        currentOrder[orderCount].quantity = quantity;
        orderCount++;
        
        printf("\t[+] Added %d x %s to your order.\n", quantity, item->name);
    }
}


void displayBill() {
    double subtotal = 0, tax, total;

    clearScreen();
    printHeader("FINAL BILL");

    
    printf("\t Customer: %s\n", customerName);
    printf("\t ---------------------------------------\n");
   

    printf("\t QTY |         Item Name         |   Total\n");
    printf("\t\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\n");

    for (int i = 0; i < orderCount; i++) {
        double itemTotal = currentOrder[i].item.price * currentOrder[i].quantity;
        printf("\t %-3d | %-23s | Rs.%7.2f\n",
               currentOrder[i].quantity,
               currentOrder[i].item.name,
               itemTotal);
        subtotal += itemTotal;
    }

    printf("\t\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\n");

    tax = subtotal * TAX_RATE;
    total = subtotal + tax;

    printf("\t Subtotal:                  Rs.%9.2f\n", subtotal);
    printf("\t GST (%.0f%%):                Rs.%9.2f\n", TAX_RATE * 100, tax);
    printf("\t ---------------------------------------\n");
    printf("\t TOTAL:                     Rs.%9.2f\n", total);
    printf("\t\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\xCD\n");

    processPayment(total);
}


void processPayment(double totalAmount) {
    int choice;
    printf("\n\tPlease select your payment mode:\n");
    printf("\t  [1] Cash\n");
    printf("\t  [2] Credit/Debit Card\n");
    printf("\t  [3] UPI / Digital Wallet\n");
    printf("\n\tEnter your choice (1-3): ");

    while (scanf("%d", &choice) != 1 || choice < 1 || choice > 3) {
        printf("\t[!] Invalid choice. Please enter 1, 2, or 3: ");
        clearInputBuffer();
    }
    clearInputBuffer(); 

    printf("\n");
    switch (choice) {
        case 1:
            printf("\t-> Please pay Rs. %.2f in CASH at the counter.\n", totalAmount);
            break;
        case 2:
            printf("\t-> Please tap or insert your CARD at the terminal.\n");
            break;
        case 3:
            printf("\t-> Please scan the QR code to pay via UPI.\n");
            break;
    }
}