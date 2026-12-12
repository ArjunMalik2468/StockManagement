
#include <stdio.h>

#define MAX 100

char name[MAX][50];
char category[MAX][50];
int quantity[MAX];
float price[MAX];
int count = 0;

void clearInput()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

void addStock()
{
    if (count == MAX)
    {
        printf("Stock list is full.\n");
        return;
    }

    printf("Enter item name: ");
    scanf(" %49[^\n]", name[count]);
    clearInput();

    printf("Enter category: ");
    scanf(" %49[^\n]", category[count]);
    clearInput();

    printf("Enter quantity: ");
    if (scanf("%d", &quantity[count]) != 1 || quantity[count] < 0)
    {
        printf("Invalid quantity.\n");
        clearInput();
        return;
    }
    clearInput();

    printf("Enter unit price: ");
    if (scanf("%f", &price[count]) != 1 || price[count] < 0)
    {
        printf("Invalid price.\n");
        clearInput();
        return;
    }
    clearInput();

    count++;
    printf("Item added successfully.\n");
}

void viewStock()
{
    if (count == 0)
    {
        printf("No stock items available.\n");
        return;
    }

    printf("\n%-6s %-20s %-15s %-10s %-10s\n",
           "No.", "Name", "Category", "Quantity", "Price");

    for (int i = 0; i < count; i++)
    {
        printf("%-6d %-20s %-15s %-10d %-10.2f\n",
               i + 1, name[i], category[i], quantity[i], price[i]);
    }
}

int main()
{
    int choice;

    do
    {
        printf("\n--- Stock Management System ---\n");
        printf("1. Add stock item\n");
        printf("2. View all stock items\n");
        printf("8. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            if (feof(stdin))
                break;

            clearInput();
            printf("Invalid choice.\n");
            continue;
        }
        clearInput();

        switch (choice)
        {
            case 1:
                addStock();
                break;

            case 2:
                viewStock();
                break;

            case 8:
                printf("Program closed.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 8);

    return 0;
}
