#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>

#define MAX 100
#define LOW_LIMIT 5

char name[MAX][50], category[MAX][50];
int quantity[MAX];
double price[MAX];
int count = 0;

/* Read one line and reject input that does not fit the buffer. */
int readLine(const char *prompt, char text[], int size)
{
    int ch;
    printf("%s", prompt);
    if (fgets(text, size, stdin) == NULL)
        return 0;
    if (strchr(text, '\n') != NULL)
        text[strcspn(text, "\r\n")] = '\0';
    else
    {
        ch = getchar();
        if (ch != '\n' && ch != EOF)
        {
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("Input is too long.\n");
            return 0;
        }
    }
    return 1;
}

int readText(const char *prompt, char text[])
{
    if (!readLine(prompt, text, 50))
        return 0;
    for (int i = 0; text[i] != '\0'; i++)
        if (!isspace((unsigned char)text[i]))
            return 1;
    printf("Text cannot be empty.\n");
    return 0;
}

int readInt(const char *prompt, int *value)
{
    char input[100], *end;
    long number;
    if (!readLine(prompt, input, sizeof(input)))
        return 0;
    errno = 0;
    number = strtol(input, &end, 10);
    if (end == input || errno == ERANGE || number < 0 || number > INT_MAX)
        return 0;
    while (isspace((unsigned char)*end)) end++;
    if (*end != '\0') return 0;
    *value = (int)number;
    return 1;
}

int readPrice(const char *prompt, double *value)
{
    char input[100], *end;
    double number;
    if (!readLine(prompt, input, sizeof(input))) return 0;
    errno = 0;
    number = strtod(input, &end);
    if (end == input || errno == ERANGE || !isfinite(number) || number < 0 || number > 1000000000.0)
        return 0;
    while (isspace((unsigned char)*end)) end++;
    if (*end != '\0') return 0;
    *value = number;
    return 1;
}

void addStock(void)
{
    if (count == MAX)
    {
        printf("Stock list is full.\n");
        return;
    }
    if (!readText("Enter item name: ", name[count])) return;
    if (!readText("Enter category: ", category[count])) return;
    if (!readInt("Enter quantity: ", &quantity[count]))
    {
        printf("Invalid quantity.\n");
        return;
    }
    if (!readPrice("Enter unit price: ", &price[count]))
    {
        printf("Invalid price.\n");
        return;
    }
    count++;
    printf("Item added successfully.\n");
}

void viewStock(void)
{
    if (count == 0)
    {
        printf("No stock items available.\n");
        return;
    }
    printf("\n%-5s %-20s %-15s %10s %16s\n", "No.", "Name", "Category", "Quantity", "Unit price");
    for (int i = 0; i < count; i++)
        printf("%-5d %-20s %-15s %10d %16.2f\n", i+1, name[i], category[i], quantity[i], price[i]);
}

void updateStock(void)
{
    int item, option;
    viewStock();
    if (count == 0) return;
    if (!readInt("Enter item number: ", &item) || item < 1 || item > count)
    {
        printf("Item not found.\n");
        return;
    }
    item--;
    printf("1. Update quantity\n2. Update price\n");
    if (!readInt("Enter choice: ", &option)) option = 0;
    if (option == 1)
    {
        if (!readInt("Enter new quantity: ", &quantity[item]))
        {
            printf("Invalid quantity.\n");
            return;
        }
    }
    else if (option == 2)
    {
        if (!readPrice("Enter new price: ", &price[item]))
        {
            printf("Invalid price.\n");
            return;
        }
    }
    else
    {
        printf("Invalid choice.\n");
        return;
    }
    printf("Stock updated successfully.\n");
}

void lowStock(void)
{
    int found = 0;
    for (int i = 0; i < count; i++)
        if (quantity[i] < LOW_LIMIT)
        {
            printf("Warning: %s is low in stock (%d remaining).\n", name[i], quantity[i]);
            found = 1;
        }
    if (!found) printf("No low-stock items found.\n");
}

void stockSummary(void)
{
    double total = 0, value;
    int low = 0;
    printf("\n--- Stock Value Summary ---\n");
    for (int i = 0; i < count; i++)
    {
        value = quantity[i] * price[i];
        printf("%s: %.2f\n", name[i], value);
        total += value;
        if (quantity[i] < LOW_LIMIT) low++;
    }
    printf("Total stock value: %.2f\n", total);
    printf("Number of stock items: %d\n", count);
    printf("Number of low-stock items: %d\n", low);
}

void deleteStock(void)
{
    int item;
    viewStock();
    if (count == 0) return;
    if (!readInt("Enter item number to delete: ", &item) || item < 1 || item > count)
    {
        printf("Item not found.\n");
        return;
    }
    /* Shift all four arrays so the remaining records stay aligned. */
    for (int i = item-1; i < count-1; i++)
    {
        strcpy(name[i], name[i+1]);
        strcpy(category[i], category[i+1]);
        quantity[i] = quantity[i+1];
        price[i] = price[i+1];
    }
    count--;
    printf("Item deleted successfully.\n");
}

void showItem(int i)
{
    printf("\nItem number: %d\nName: %s\nCategory: %s\nQuantity: %d\nUnit price: %.2f\n",
           i+1, name[i], category[i], quantity[i], price[i]);
}

void searchStock(void)
{
    int option, item, found = 0;
    char searchName[50];
    if (count == 0)
    {
        printf("No stock items available.\n");
        return;
    }
    printf("1. Search by name\n2. Search by item number\n");
    if (!readInt("Enter choice: ", &option)) option = 0;
    if (option == 1)
    {
        if (!readText("Enter item name: ", searchName)) return;
        for (int i = 0; i < count; i++)
            if (strcmp(name[i], searchName) == 0)
            {
                showItem(i);
                found = 1;
            }
        if (!found) printf("Item not found.\n");
    }
    else if (option == 2)
    {
        if (!readInt("Enter item number: ", &item) || item < 1 || item > count)
            printf("Item not found.\n");
        else
            showItem(item-1);
    }
    else printf("Invalid choice.\n");
}

int main(void)
{
    int choice = 0;
    do
    {
        printf("\n--- Stock Management System ---\n");
        printf("1. Add stock item\n2. View all stock items\n3. Update stock\n");
        printf("4. View low-stock items\n5. View stock value summary\n");
        printf("6. Delete stock item\n7. Search stock item\n8. Exit\n");
        if (!readInt("Enter your choice: ", &choice))
        {
            if (feof(stdin)) break;
            printf("Invalid choice.\n");
            continue;
        }
        switch (choice)
        {
            case 1: addStock(); break;
            case 2: viewStock(); break;
            case 3: updateStock(); break;
            case 4: lowStock(); break;
            case 5: stockSummary(); break;
            case 6: deleteStock(); break;
            case 7: searchStock(); break;
            case 8: printf("Program closed.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 8);
    return 0;
}
