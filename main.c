#include <stdio.h>

int main()
{
    int choice;

    do
    {
        printf("\n--- Stock Management System ---\n");
        printf("1. Add stock item\n");
        printf("2. View all stock items\n");
        printf("3. Update stock\n");
        printf("4. View low-stock items\n");
        printf("5. View stock value summary\n");
        printf("6. Delete stock item\n");
        printf("7. Search stock item\n");
        printf("8. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        if (choice == 8)
            printf("Program closed.\n");

    } while (choice != 8);

    return 0;
}