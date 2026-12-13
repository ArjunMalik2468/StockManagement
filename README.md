# Stock Management System

A C console application for a small shop, developed for CMS403 Software Development 1.

## Run on Windows (GCC)
Open the project folder in VS Code, open a PowerShell terminal and enter:

```powershell
gcc -std=c11 -Wall -Wextra main.c -o stock.exe
.\stock.exe
```

On Linux: `gcc -std=c11 -Wall -Wextra main.c -o stock && ./stock`

## Menu
1. Add stock item
2. View all stock items
3. Update quantity or unit price by item number
4. View low-stock items (quantity below 5)
5. View stock value summary
6. Delete stock item
7. Search by name or item number
8. Exit

## Assumptions
- Up to 100 records; names and categories contain up to 49 characters.
- Quantity is a non-negative integer; price is finite and between 0 and 1,000,000,000 inclusive. Values are displayed to two decimal places using double precision, not an exact decimal currency representation.
- Item numbers are positions, starting at 1; deletion renumbers later items.
- Name searches are exact and case-sensitive; duplicate names are allowed.
- Records are stored in memory and are lost on exit. No database or file storage is required.
- Invalid inputs return to the menu without completing the requested action.

## Testing
TEST_RESULTS.txt contains automated checks run in the assistant's Linux environment. CONSOLE_TEST_LOG.txt contains actual selected console transcripts. Repeat representative tests locally and capture screenshots for the report. Do not label assistant-generated evidence as your own local testing.

## Assistance
ChatGPT assisted with code examples, input validation, testing and documentation. Review and understand the code and acknowledge the actual extent of assistance in your report.
