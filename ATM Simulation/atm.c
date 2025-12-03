#include <stdio.h>
#include <stdlib.h>

int main() {
    // Variable declarations
    int choice;                     // User's menu choice
    double balance = 1000.0;        // Initial balance (default value)
    double amount;                  // Amount to deposit or withdraw
    int pin = 1234;                 // Default PIN
    int enteredPin;                 // PIN entered by the user
    int newPin;                     // New PIN entered by user for change
    int attempts = 3;               // Number of PIN attempts allowed
    char exitChoice;                // Choice to perform another transaction
    char viewBalance;               // Choice to view updated balance after transaction

    // FILE HANDLING: Load balance from file 
    FILE *file = fopen("balance.txt", "r");     // Open balance file in read mode
    if (file != NULL) {
        fscanf(file, "%lf", &balance);          // Read balance from file
        fclose(file);                           // Close the file
    }

    // FILE HANDLING: Load PIN
    FILE *pinFile = fopen("pin.txt", "r");      // Open PIN file in read mode
    if (pinFile != NULL) {
        fscanf(pinFile, "%d", &pin);            // Read PIN from file
        fclose(pinFile);                        // Close the file
    }

    system("cls");  // Clear console screen
    printf("\nGood Day! Welcome to the Simple ATM!\n\n");

    // PIN verification with 3 attempts
    while (attempts > 0) {
        printf("Enter your 4-digit PIN: ");
        scanf("%d", &enteredPin);

        if (enteredPin == pin) {
            break; 
        } else {
            attempts--;
            system("cls");
            printf("\nIncorrect PIN. Attempts left: %d\n", attempts);
        }

        if (attempts == 0) {
            system("cls");
            printf("\nToo many incorrect attempts. Exiting...\n\n");
            system("pause");
            return 0;
        }
    }

    // ATM Menu Loop
    do {
        system("cls");

        printf("\n====== ATM Menu ======\n");
        printf("|  1. Check Balance  |\n");
        printf("|  2. Deposit Money  |\n");
        printf("|  3. Withdraw Money |\n");
        printf("|  4. Change PIN     |\n");
        printf("|  5. Exit           |");
        printf("\n======================\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            // --- Check Balance ---
            case 1:
                system("cls");
                printf("\nYour current balance is: %.2lf\n", balance);
                break;

            // --- Deposit Money ---
            case 2:
                system("cls");
                printf("\nEnter amount to deposit: ");
                scanf("%lf", &amount);
                if (amount > 0) {
                    balance += amount; // Add deposit to balance

                    // FILE HANDLING: Save updated balance to file
                    file = fopen("balance.txt", "w");
                    fprintf(file, "%.2lf", balance);
                    fclose(file);

                    // FILE HANDLING: Log transaction
                    FILE *transFile = fopen("transactions.txt", "a");
                    fprintf(transFile, "Deposit: %.2lf\n", amount);
                    fclose(transFile);

                    system("cls");
                    printf("\nDeposited %.2lf successfully.\n", amount);

                    // Ask if user wants to view updated balance
                    do {
                        printf("\nDo you want to view your updated balance? (y/n): ");
                        scanf(" %c", &viewBalance);
                        if (viewBalance != 'y' && viewBalance != 'Y' && viewBalance != 'n' && viewBalance != 'N') {
                            printf("Invalid input. Please enter 'y' or 'n'.\n");
                        }
                    } while (viewBalance != 'y' && viewBalance != 'Y' && viewBalance != 'n' && viewBalance != 'N');

                    if (viewBalance == 'y' || viewBalance == 'Y') {
                        system("cls");
                        printf("\nYour updated balance is: %.2lf\n", balance);
                    }

                } else {
                    printf("Invalid amount.\n");
                }
                break;
            
            // --- Withdraw Money ---
            case 3:
                system("cls");
                printf("Enter amount to withdraw: ");
                scanf("%lf", &amount);
                if (amount > 0 && amount <= balance) {
                    balance -= amount;

                    // FILE HANDLING: Save updated balance to file
                    file = fopen("balance.txt", "w");
                    fprintf(file, "%.2lf", balance);
                    fclose(file);

                    // FILE HANDLING: Log transaction
                    FILE *transFile = fopen("transactions.txt", "a");
                    fprintf(transFile, "Withdraw: %.2lf\n", amount);
                    fclose(transFile);

                    system("cls");
                    printf("Withdrawn %.2lf successfully.\n", amount);
                    
                    // Ask if user wants to view updated balance
                    do {
                        printf("\nDo you want to view your updated balance? (y/n): ");
                        scanf(" %c", &viewBalance);
                        if (viewBalance != 'y' && viewBalance != 'Y' && viewBalance != 'n' && viewBalance != 'N') {
                            printf("Invalid input. Please enter 'y' or 'n'.\n");
                        }
                    } while (viewBalance != 'y' && viewBalance != 'Y' && viewBalance != 'n' && viewBalance != 'N');

                    if (viewBalance == 'y' || viewBalance == 'Y') {
                        system("cls");
                        printf("\nYour updated balance is: %.2lf\n", balance);
                    }

                } else {
                    system("cls");
                    printf("Invalid amount or insufficient balance.\n");
                }
                break;
            
            // --- Change PIN ---
            case 4:
                system("cls");
                printf("Enter new 4-digit PIN: ");
                scanf("%d", &newPin);
                if (newPin >= 1000 && newPin <= 9999) {     // Ensure PIN is 4 digits
                    pin = newPin;

                    // FILE HANDLING: Save new PIN to file
                    pinFile = fopen("pin.txt", "w");
                    fprintf(pinFile, "%d", pin);
                    fclose(pinFile);

                    system("cls");
                    printf("PIN changed successfully.\n");
                } else {
                    printf("Invalid PIN format.\n");
                }
                break;
            
            // --- Exit ATM ---
            case 5:
                system("cls");
                printf("Thank you for using the ATM. Goodbye!\n\n");
                system("pause");
                return 0;

            default:
                printf("Invalid choice. Please try again.\n");
        }

        //Ask if user wants to perform another transaction
        do {
            printf("\nDo you want to perform another transaction? (y/n): ");
            scanf(" %c", &exitChoice);
            if (exitChoice != 'y' && exitChoice != 'Y' && exitChoice != 'n' && exitChoice != 'N') {
                printf("Invalid input. Please enter 'y' or 'n'.\n");
            }
        } while (exitChoice != 'y' && exitChoice != 'Y' && exitChoice != 'n' && exitChoice != 'N');

    } while (exitChoice == 'y' || exitChoice == 'Y');

    // Exit message
    system("cls");
    printf("Thank you for using the ATM. Goodbye!\n");
    system("pause");

    return 0;
}
