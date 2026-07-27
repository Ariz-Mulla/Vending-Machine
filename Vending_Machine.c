#include <stdio.h>
#include <stdlib.h> // For Rand functions
#include <time.h> // For Time function

// Constants for password and minimum stock levels
#define PASSWORD 1234
#define MIN_A 2
#define MIN_B 2
#define MIN_C 2

// Prices and quantities of the products
float priceA = 4.50, priceB = 5.00, priceC = 3.25;
int qtyA = 5, qtyB = 5, qtyC = 5;
float total_amount = 0.0;

// Function prototypes for different operations
void purchaseProduct();
void adminMode();
void replenishProducts();
void changeProductPrices();
void displayTotalSales();
void displayProductQuantities();
int main()
{
    int options;
     // Main loop to display options
    while (1) {
        // Displaying the available options for the user
        printf("VENDING MACHINE OPTIONS\n");
        printf("1: Purchase Product\n");
        printf("2: Admin Mode\n");
        printf("3: Exit\n");
        printf("Select an option: ");
        scanf("%d", &options);
         // Checking User option
        if (options == 1) 
            purchaseProduct(); // Call the purchase function
        else if (options == 2)
            adminMode(); // Enter admin mode
        else if (options == 3){
            printf("You Have Successfully Exited.\n");
            break; // Exit the program
        } else 
            printf("Invalid option.\n"); // Display Invalid option and gives the user the option to pick again
    }
    return 0;
}

// Function to handle the product purchase process
void purchaseProduct() {
    //Defining variables
    int choice, selection;
    float price = 0, paid = 0, coin, change;
    char product;

    while (1) {
        // Display available products and their prices
        printf("\nAVAILABLE PRODUCTS:\n");
        printf("1. Product A - Price: %-8.2f AED | Qty: %-8d\n", priceA, qtyA);
        printf("2. Product B - Price: %-8.2f AED | Qty: %-8d\n", priceB, qtyB);
        printf("3. Product C - Price: %-8.2f AED | Qty: %-8d\n", priceC, qtyC);
        printf("0. Cancel\n");
        printf("Choose product: ");
        scanf("%d", &choice);

        // Handle the case where user cancels or selects a product
        if (choice == 0) {
            printf("Successfully Exited Purchase Product Menu \n");
            return; // Exit the purchase process
        }

        if (choice == 1) {
            if (qtyA <= 0) {
                printf("Sorry, Product A is sold out!\n");
                continue; // If product A is sold out, the user gets to choose again
            }
            price = priceA;
            product = 'A';
        } 
        else if (choice == 2) {
            if (qtyB <= 0) {
                printf("Sorry, Product B is sold out!\n");
                continue; // If product B is sold out, the user gets to choose again
            }
            price = priceB;
            product = 'B';
        } 
        else if (choice == 3) {
            if (qtyC <= 0) {
                printf("Sorry, Product C is sold out!\n");
                continue; // If product C is sold out, the user gets to choose again
            }
            price = priceC;
            product = 'C';
        } 
        else {
            printf("Invalid choice.\n");
            continue; // Display Invalid option and gives the user the option to pick again
        }

        // Inform user of their selected product and give them an option to continue or choose another product
        printf("You selected product %c, price %-8.2f AED.\n", product, price);
        printf("Enter 1 to continue with your selection or -1 to choose another product: ");
        scanf("%d", &selection); 

        // If they want to select a new product, restart the loop
        if (selection == -1) {
            printf("Returning to product selection.\n");
            continue; // Go back to product selection
        }

        // If they chose to continue, proceed to insert coins
        if (selection == 1) {
            printf("Insert coins (0.25, 0.5, or 1). Enter -1 to cancel.\n");
            paid = 0; // Initial paid amount set to zero
            int cancelled = 0; // A flag for the user to return to product menu when cancelling

            // Loop to handle coin insertion
            while (paid < price) {
                printf("Remaining: %-8.2f AED. Insert coin: ", price - paid);
                scanf("%f", &coin);

                if (coin == -1) {
                    printf("Purchase cancelled. Please collect your change: %-8.2f\n", paid);
                    cancelled = 1;
                    break; // Cancel purchase if user inputs -1
                }

                if (coin == 0.25 || coin == 0.5 || coin == 1.00) {
                    paid += coin; // Add valid coins to paid amount
                } else {
                    printf("Invalid coin. Try again.\n");
                }
            }

            if (cancelled) continue; // Go back to product selection if purchase is cancelled

            change = paid - price;  // Calculate change
            total_amount += price; // Update total sales

            // Decrease stock based on selected product
            if (product == 'A') 
                qtyA -= 1;
            else if (product == 'B') 
                qtyB -= 1;
            else 
                qtyC -= 1;

            printf("\nPlease collect your product %c.\n", product);
            printf("Please collect your change %-8.2f.\n", change);
            printf("You paid: %-8.2f | Price: %-8.2f | Change: %-8.2f\n", paid, price, change);

            // Check if the stock is low for the selected product
            if ((product == 'A' && qtyA <= MIN_A) ||
                (product == 'B' && qtyB <= MIN_B) ||
                (product == 'C' && qtyC <= MIN_C)) {
                printf("Alert: Product %c is low in stock. Please refill.\n", product);
            }

            break; // Exit product selection after a successful purchase
        }
    }
}


// Admin mode function to manage machine settings
void adminMode() {
    int pass; //Defining variable
    printf("Enter admin password: ");
    scanf("%d", &pass);

     // Check if the entered password is correct
    if (pass != PASSWORD) { 
        printf("Wrong password!\n"); 
        return; // Exit admin mode if password is incorrect
        }
    int option;
    while (1) {
        // Display admin options menu
        printf("\n ADMIN MENU \n");
        printf("1. Replenish Products\n");
        printf("2. Change Product Prices\n");
        printf("3. Display Total Sales\n");
        printf("4. Display Product Quantities\n");
        printf("0. Exit Admin Mode\n");
        printf("Select option: ");
        scanf("%d", &option);
        // Admin operations based on the chosen option
        if (option == 1) 
            replenishProducts(); //calls replinshProducts function
        else if (option == 2) 
            changeProductPrices(); //calls changeProductPrices function
        else if (option == 3) 
            displayTotalSales(); //calls displayTotalSales function
        else if (option == 4) 
            displayProductQuantities(); //calls displayProductQuantities function
        else if (option == 0) {
            printf("Succesfully exited and returning to main menu. \n");
            break; // Exit admin mode
        }
        else 
        printf("Invalid option.\n");
    }
}

// Replenish product quantities with random values between 1 and 20
void replenishProducts() {
    srand(time(0)); //Random number generator
    qtyA = rand() % 20 + 1;
    qtyB = rand() % 20 + 1;
    qtyC = rand() % 20 + 1;
    printf("Products replenished successfully!\n");
    displayProductQuantities(); //calls displayProductQuantities function
}

// Change the prices of the products
void changeProductPrices() {
    printf("Enter new price for Product A: \n");
    scanf("%f", &priceA);
    printf("Enter new price for Product B: \n");
    scanf("%f", &priceB);
    printf("Enter new price for Product C: \n");
    scanf("%f", &priceC);
    printf("Prices updated.\n");
}

// Display the total sales so far and option to reset sales counter
void displayTotalSales() {
    char reset; //Defining variable
    printf("Total sales so far: %-8.2f AED\n", total_amount);
    printf("Reset total sales to zero? (y/n): ");
    scanf(" %c", &reset);
    // Checking user option
    if (reset == 'y' || reset == 'Y') {
        total_amount = 0.0; // Reset total sales to zero
        printf("Total sales reset. Please collect the money!\n");
    }
}

// Display the current stock quantities of all products
void displayProductQuantities() {
    printf("\nCurrent stock:\n");
    printf("Product A: %-8d\n", qtyA);
    printf("Product B: %-8d\n", qtyB);
    printf("Product C: %-8d\n", qtyC);
}