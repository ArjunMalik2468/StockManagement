
#include <stdio.h>
#include <math.h>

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

// Add a new item
void addStock()
{
    if (count == MAX)
    {
        printf("Stock list is full.\n");
        return;
    }

    printf("Enter item name: ");
    if (scanf(" %49[^\n]", name[count]) != 1)
        return;

    clearInput();

    printf("Enter category: ");
    if (scanf(" %49[^\n]", category[count]) != 1)
        return;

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
    if (scanf("%f", &price[count]) != 1 ||
        !isfinite(price[count]) || price[count] < 0)
    {
        printf("Invalid price.\n");
        clearInput();
        return;
    }
    clearInput();

    count++;
    printf("Item added successfully.\n");
}

// Display all items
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

// Update quantity or price
void updateStock()
{
    int item, option;

    viewStock();

    if (count == 0)
        return;

    printf("Enter item number: ");

    if (scanf("%d", &item) != 1 || item < 1 || item > count)
    {
        clearInput();
        printf("Item not found.\n");
        return;
    }

    clearInput();
    item--;

    printf("1. Update quantity\n");
    printf("2. Update price\n");
    printf("Enter choice: ");

    if (scanf("%d", &option) != 1)
    {
        clearInput();
        printf("Invalid choice.\n");
        return;
    }

    clearInput();

    if (option == 1)
    {
        int newQuantity;

        printf("Enter new quantity: ");

        if (scanf("%d", &newQuantity) != 1 || newQuantity < 0)
        {
            clearInput();
            printf("Invalid quantity.\n");
            return;
        }

        quantity[item] = newQuantity;
    }
    else if (option == 2)
    {
        float newPrice;

        printf("Enter new price: ");

        if (scanf("%f", &newPrice) != 1 ||
            !isfinite(newPrice) || newPrice < 0)
        {
            clearInput();
            printf("Invalid price.\n");
            return;
        }

        price[item] = newPrice;
    }
    else
    {
        printf("Invalid choice.\n");
        return;
    }

    clearInput();
    printf("Stock updated successfully.\n");
}

// Find items with quantity below 5
void lowStock()
{
    int found = 0;

    for (int i = 0; i < count; i++)
    {
        if (quantity[i] < 5)
        {
            printf("Warning: %s is low in stock (%d remaining).\n",
                   name[i], quantity[i]);

            found = 1;
        }
    }

    if (found == 0)
        printf("No low-stock items found.\n");
}

// Calculate individual and total stock value
void stockSummary()
{
    double total = 0;
    double value;
    int low = 0;

    printf("\n--- Stock Value Summary ---\n");

    for (int i = 0; i < count; i++)
    {
        value = (double)quantity[i] * price[i];

        printf("%s: %.2f\n", name[i], value);

        total += value;

        if (quantity[i] < 5)
            low++;
    }

    printf("\nTotal stock value: %.2f\n", total);
    printf("Number of stock items: %d\n", count);
    printf("Number of low-stock items: %d\n", low);
}

int main()
{
    int choice = 0;

    do
    {
        printf("\n--- Stock Management System ---\n");
        printf("1. Add stock item\n");
        printf("2. View all stock items\n");
        printf("3. Update stock\n");
        printf("4. View low-stock items\n");
        printf("5. View stock value summary\n");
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

            case 3:
                updateStock();
                break;

            case 4:
                lowStock();
                break;

            case 5:
                stockSummary();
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
