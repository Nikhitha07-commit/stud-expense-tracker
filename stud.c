#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    float amount;
    char description[50];
    char category[20];
} Expense;

Expense expenses[MAX];
int count = 0;

void addExpense() {
    if (count >= MAX) {
        printf("Expense list full!\n");
        return;
    }
    printf("Enter amount: ");
    scanf("%f", &expenses[count].amount);
    getchar(); // consume newline

    printf("Enter description: ");
    fgets(expenses[count].description, 50, stdin);
    expenses[count].description[strcspn(expenses[count].description, "\n")] = 0;

    printf("Enter category (Food/Transport/Other): ");
    fgets(expenses[count].category, 20, stdin);
    expenses[count].category[strcspn(expenses[count].category, "\n")] = 0;

    count++;
    printf("Expense added successfully!\n");
}

void viewExpenses() {
    if (count == 0) {
        printf("No expenses recorded.\n");
        return;
    }

    float total = 0;
    printf("\nAll Expenses:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. Amount: %.2f, Description: %s, Category: %s\n",
               i+1, expenses[i].amount, expenses[i].description, expenses[i].category);
        total += expenses[i].amount;
    }
    printf("Total Expenses: %.2f\n\n", total);
}

void deleteExpense() {
    if (count == 0) {
        printf("No expenses to delete.\n");
        return;
    }

    viewExpenses();
    int num;
    printf("Enter expense number to delete: ");
    scanf("%d", &num);

    if (num < 1 || num > count) {
        printf("Invalid number.\n");
        return;
    }

    for (int i = num - 1; i < count - 1; i++) {
        expenses[i] = expenses[i + 1];
    }
    count--;
    printf("Expense deleted successfully.\n");
}

int main() {
    int choice;

    while (1) {
        printf("\nStudent Expense Tracker\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Delete Expense\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                addExpense();
                break;
            case 2:
                viewExpenses();
                break;
            case 3:
                deleteExpense();
                break;
            case 4:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}
