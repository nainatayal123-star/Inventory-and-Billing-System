#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

typedef struct
{
    int day, month, year;
} Date;

typedef struct
{
    int id;
    char name[50];
    float price;
    int quantity;
    Date expiry;
} Item;

Item inventry[100];
char date[11];

void current_date(void)
{
    time_t raw_time = time(NULL);
    struct tm *local = localtime(&raw_time);
    strftime(date, sizeof(date), "%d %m %Y", local);
}

// Case-insensitive substring search (partial match)
int contains_ignore_case(const char *haystack, const char *needle)
{
    char h[50], n[50];
    int i = 0;
    while (haystack[i] && i < 49)
    {
        h[i] = (char)tolower((unsigned char)haystack[i]);
        i++;
    }
    h[i] = '\0';

    i = 0;
    while (needle[i] && i < 49)
    {
        n[i] = (char)tolower((unsigned char)needle[i]);
        i++;
    }
    n[i] = '\0';

    return strstr(h, n) != NULL;
}

void add(void)
{
    int id, quantity, day, month, yr;
    float price;
    char name[50];

    printf("Enter the item ID : ");
    scanf("%d", &id);
    if (id <= 0)
    {
        printf("ID must be greater than 0. Try again.\n");
        return;
    }
    for (int i = 0; i < 100; i++)
    {
        if (id == inventry[i].id)
        {
            printf("ID %d already exists. Try again.\n", id);
            return;
        }
    }

    printf("Enter the name : ");
    scanf(" %49[^\n]", name);

    printf("Enter the price : ");
    scanf("%f", &price);
    if (price <= 0)
    {
        printf("Price must be greater than 0. Try again.\n");
        return;
    }

    printf("Enter the quantity : ");
    scanf("%d", &quantity);
    if (quantity < 0)
    {
        printf("Quantity must be greater than 0. Try again.\n");
        return;
    }

    printf("Enter the expiry (DD MM YYYY) : ");
    scanf("%d %d %d", &day, &month, &yr);

    current_date();
    int current_year = atoi(&date[6]);
    if (day > 31 || day < 1 || month > 12 || month < 1 || yr < current_year || yr > current_year + 5)
    {
        printf("Invalid date. Try again.\n");
        return;
    }

    for (int i = 0; i < 100; i++)
    {
        if (inventry[i].id == -1)
        {
            inventry[i].id = id;
            strcpy(inventry[i].name, name);
            inventry[i].price = price;
            inventry[i].quantity = quantity;
            inventry[i].expiry.day = day;
            inventry[i].expiry.month = month;
            inventry[i].expiry.year = yr;
            printf("Item added successfully.\n");
            return;
        }
    }
    printf("Inventory is full.\n");
}

void Update(void)
{
    int id, idx = -1;
    printf("Enter the item ID : ");
    scanf("%d", &id);
    if (id <= 0)
    {
        printf("ID must be greater than 0. Try again.\n");
        return;
    }
    for (int i = 0; i < 100; i++)
    {
        if (id == inventry[i].id)
        {
            idx = i;
            break;
        }
    }
    if (idx == -1)
    {
        printf("Item not found.\n");
        return;
    }

    int choice;
    printf("What to update?\n");
    printf("1. Name\n2. Price\n3. Quantity\n4. Expiry\n");
    printf("Enter choice : ");
    scanf("%d", &choice);
    switch (choice)
    {
    case 1:
    {
        char name[50];
        printf("Enter the new name : ");
        scanf(" %49[^\n]", name);
        strcpy(inventry[idx].name, name);
        break;
    }
    case 2:
    {
        float price;
        printf("Enter the new price : ");
        scanf("%f", &price);
        if (price <= 0)
        {
            printf("Price must be greater than 0. Try again.\n");
            return;
        }
        inventry[idx].price = price;
        break;
    }
    case 3:
    {
        int quantity;
        printf("Enter the new quantity : ");
        scanf("%d", &quantity);
        if (quantity < 0)
        {
            printf("Quantity must be greater than 0. Try again.\n");
            return;
        }
        inventry[idx].quantity = quantity;
        break;
    }
    case 4:
    {
        int day, month, yr;
        printf("Enter the expiry (DD MM YYYY) : ");
        scanf("%d %d %d", &day, &month, &yr);

        current_date();
        int current_year = atoi(&date[6]);
        if (day > 31 || day < 1 || month > 12 || month < 1 || yr < current_year || yr > current_year + 5)
        {
            printf("Invalid date. Try again.\n");
            return;
        }
        inventry[idx].expiry.day = day;
        inventry[idx].expiry.month = month;
        inventry[idx].expiry.year = yr;
        break;
    }
    default:
    {
        printf("Invalid input\n");
        return;
    }
    }
    printf("Updated successfully.\n");
}

void delete(void)
{
    int id, idx = -1;
    printf("Enter the item ID : ");
    scanf("%d", &id);
    if (id <= 0)
    {
        printf("ID must be greater than 0. Try again.\n");
        return;
    }
    for (int i = 0; i < 100; i++)
    {
        if (id == inventry[i].id)
        {
            idx = i;
            break;
        }
    }
    if (idx == -1)
    {
        printf("Item not found.\n");
        return;
    }

    printf("\n--- Item Details ---\n");
    printf("ID       : %d\n", inventry[idx].id);
    printf("Name     : %s\n", inventry[idx].name);
    printf("Price    : Rs. %.2f\n", inventry[idx].price);
    printf("Quantity : %d\n", inventry[idx].quantity);
    printf("Expiry   : %02d-%02d-%04d\n", inventry[idx].expiry.day, inventry[idx].expiry.month, inventry[idx].expiry.year);

    char choice;
    printf("Do you want to delete this item (y/n) : ");
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y')
    {
        inventry[idx].id = -1;
        strcpy(inventry[idx].name, "Null");
        inventry[idx].price = 0;
        inventry[idx].quantity = 0;
        inventry[idx].expiry.day = 0;
        inventry[idx].expiry.month = 0;
        inventry[idx].expiry.year = 0;
        printf("Item deleted successfully.\n");
    }
    else
    {
        printf("Item deletion cancelled.\n");
    }
}

void name_search(void)
{
    char name[50];
    int count = 0;
    printf("Enter search text : ");
    scanf(" %49[^\n]", name);

    for (int i = 0; i < 100; i++)
    {
        if (inventry[i].id != -1 && contains_ignore_case(inventry[i].name, name))
        {
            count++;
        }
    }

    if (count == 0)
    {
        printf("No items found matching \"%s\".\n", name);
        return;
    }

    printf("\nFound %d item(s):\n", count);
    printf("%-6s %-24s %10s %6s   %10s\n", "ID", "Name", "Price", "Qty", "Expiry");
    printf("-----------------------------------------------------------------\n");
    for (int i = 0; i < 100; i++)
    {
        if (inventry[i].id != -1 && contains_ignore_case(inventry[i].name, name))
        {
            printf("%-6d %-24s %10.2f %6d   %02d-%02d-%04d\n",
                   inventry[i].id,
                   inventry[i].name,
                   inventry[i].price,
                   inventry[i].quantity,
                   inventry[i].expiry.day,
                   inventry[i].expiry.month,
                   inventry[i].expiry.year);
        }
    }
    printf("-----------------------------------------------------------------\n");
}

void sort_price_acc(int *arr, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (inventry[arr[j]].price > inventry[arr[j + 1]].price)
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void sort_price_dec(int *arr, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (inventry[arr[j]].price < inventry[arr[j + 1]].price)
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void sort_qty(int *arr, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (inventry[arr[j]].quantity < inventry[arr[j + 1]].quantity)
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void sort_name(int *arr, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (strcmp(inventry[arr[j]].name, inventry[arr[j + 1]].name) > 0)
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void sort(void)
{
    int choice;
    printf("Sort by:\n1. Price (low to high)\n2. Price (high to low)\n3. Quantity\n4. Name (A-Z)\n");
    printf("Enter choice : ");
    scanf("%d", &choice);

    int idx[100];
    int count = 0;
    for (int i = 0; i < 100; i++)
    {
        if (inventry[i].id != -1)
        {
            idx[count++] = i;
        }
    }

    if (count == 0)
    {
        printf("Inventory is empty.\n");
        return;
    }

    switch (choice)
    {
    case 1:
        sort_price_acc(idx, count);
        break;
    case 2:
        sort_price_dec(idx, count);
        break;
    case 3:
        sort_qty(idx, count);
        break;
    case 4:
        sort_name(idx, count);
        break;
    default:
        printf("Invalid input\n");
        return;
    }

    printf("\n%-6s %-24s %10s %6s   %10s\n", "ID", "Name", "Price", "Qty", "Expiry");
    printf("-----------------------------------------------------------------\n");
    for (int i = 0; i < count; i++)
    {
        int k = idx[i];
        printf("%-6d %-24s %10.2f %6d   %02d-%02d-%04d\n",
               inventry[k].id,
               inventry[k].name,
               inventry[k].price,
               inventry[k].quantity,
               inventry[k].expiry.day,
               inventry[k].expiry.month,
               inventry[k].expiry.year);
    }
    printf("-----------------------------------------------------------------\n");
}

void bill(void)
{
    int id, cart_count = 0, quantity;
    int item[15], qty[15];
    float total = 0.0f;

    printf("\n--- BILLING ---\n");
    do
    {
        printf("Item ID (0 to finish): ");
        scanf("%d", &id);
        if (id == 0)
            break;

        int idx = -1;
        for (int j = 0; j < 100; j++)
        {
            if (id == inventry[j].id && inventry[j].id != -1)
            {
                idx = j;
                break;
            }
        }
        if (idx == -1)
        {
            printf("Item does not exist. Try again.\n");
            continue;
        }

        // Calculate quantity already pending in cart for this item
        int existing_cart_idx = -1;
        int already_in_cart = 0;
        for (int k = 0; k < cart_count; k++)
        {
            if (item[k] == idx)
            {
                existing_cart_idx = k;
                already_in_cart = qty[k];
                break;
            }
        }

        printf("Quantity: ");
        scanf("%d", &quantity);
        if (quantity <= 0)
        {
            printf("Quantity must be greater than 0.\n");
            continue;
        }

        if (already_in_cart + quantity > inventry[idx].quantity)
        {
            int remaining_avail = inventry[idx].quantity - already_in_cart;
            printf("Only %d available in stock (you already selected %d).\n", remaining_avail, already_in_cart);
            if (remaining_avail <= 0)
                continue;
            printf("Enter quantity up to %d: ", remaining_avail);
            scanf("%d", &quantity);
            if (quantity <= 0 || quantity > remaining_avail)
                continue;
        }

        current_date();
        int cur_d, cur_m, cur_y;
        sscanf(date, "%d %d %d", &cur_d, &cur_m, &cur_y);

        int is_expired = 0;
        if (cur_y > inventry[idx].expiry.year)
            is_expired = 1;
        else if (cur_y == inventry[idx].expiry.year && cur_m > inventry[idx].expiry.month)
            is_expired = 1;
        else if (cur_y == inventry[idx].expiry.year && cur_m == inventry[idx].expiry.month && cur_d > inventry[idx].expiry.day)
            is_expired = 1;

        if (is_expired)
        {
            printf("Item expired on %02d-%02d-%04d... cannot be sold.\n",
                   inventry[idx].expiry.day, inventry[idx].expiry.month, inventry[idx].expiry.year);
            continue;
        }

        // Merge quantities if already present; append only if it's new
        if (existing_cart_idx != -1)
        {
            qty[existing_cart_idx] += quantity;
            printf("Added: %s x %d (Total in cart: %d)\n",
                   inventry[idx].name, quantity, qty[existing_cart_idx]);
        }
        else
        {
            if (cart_count >= 15)
            {
                printf("Cart limit reached (max 15 items).\n");
                break;
            }
            item[cart_count] = idx;
            qty[cart_count] = quantity;
            cart_count++;
            printf("Added: %s x %d\n", inventry[idx].name, quantity);
        }

    } while (id != 0);

    if (cart_count == 0)
    {
        printf("No items billed.\n");
        return;
    }

    // Receipt formatting
    printf("\n=======================================================\n");
    printf("                     SHOP MANAGER                      \n");
    printf("Date: %-20s                             \n", date);
    printf("=======================================================\n");
    printf("%-24s %5s   %9s   %12s\n", "Item", "Qty", "Rate", "Amount");
    printf("-------------------------------------------------------\n");

    for (int j = 0; j < cart_count; j++)
    {
        int k = item[j];
        float line_amount = inventry[k].price * qty[j];
        printf("%-24.24s %5d   %9.2f   %12.2f\n", inventry[k].name, qty[j], inventry[k].price, line_amount);
        total += line_amount;
    }

    printf("-------------------------------------------------------\n");
    printf("%-40s %14.2f\n", "Subtotal", total);
    if (total > 1000.0f)
    {
        float discount = total * 0.10f;
        printf("%-40s %14.2f\n", "Discount (10%)", -discount);
        printf("-------------------------------------------------------\n");
        total -= discount;
        printf("%-40s %14.2f\n", "TOTAL", total);
    }
    printf("=======================================================\n");

    char choice;
    printf("Confirm and update stock? (y/n): ");
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y')
    {
        for (int j = 0; j < cart_count; j++)
        {
            inventry[item[j]].quantity -= qty[j];
        }
        printf("Stock updated. Thank you!\n");
    }
    else
    {
        printf("Transaction cancelled. Stock unchanged.\n");
    }
}

void expiry_alert(void)
{
    current_date();
    int d, m, y, flag = 0;
    sscanf(date, "%d %d %d", &d, &m, &y);

    printf("\n--- EXPIRY ALERTS (next 30 days) ---\n");
    for (int i = 0; i < 100; i++)
    {
        if (inventry[i].id != -1)
        {
            if (inventry[i].expiry.month == m && inventry[i].expiry.year == y)
            {
                if (d > inventry[i].expiry.day)
                {
                    flag = 1;
                    printf("ALREADY EXPIRED:\n");
                    printf("  %-6d %-22s expired %2d day(s) ago   Qty %d\n",
                           inventry[i].id, inventry[i].name, d - inventry[i].expiry.day, inventry[i].quantity);
                }
            }
        }
    }
    for (int i = 0; i < 100; i++)
    {
        if (inventry[i].id != -1)
        {
            if (inventry[i].expiry.month == m && inventry[i].expiry.year == y)
            {
                if (d <= inventry[i].expiry.day)
                {
                    flag = 1;
                    printf("EXPIRING SOON:\n");
                    printf("  %-6d %-22s expires in %2d day(s)    Qty %d\n",
                           inventry[i].id, inventry[i].name, inventry[i].expiry.day - d, inventry[i].quantity);
                }
            }
        }
    }
    if (flag == 0)
    {
        printf("No items expiring within 30 days.\n");
    }
}

void save_and_exit(void)
{
    FILE *fp = fopen("inventory.dat", "wb");
    if (fp == NULL)
    {
        printf("Error: Could not open file to save data.\n");
        return;
    }

    fwrite(inventry, sizeof(Item), 100, fp);
    fclose(fp);
    printf("All 100 records saved successfully to inventory.dat.\n");
}

int main(void)
{
    FILE *fp = fopen("inventory.dat", "rb");
    if (fp != NULL)
    {
        fread(inventry, sizeof(Item), 100, fp);
        fclose(fp);
    }
    else
    {
        for (int i = 0; i < 100; i++)
        {
            inventry[i].id = -1;
        }
    }

    int choice;
    do
    {
        printf("\n=========================== SHOP MANAGER ===========================\n");
        printf("1. Add items\n2. Update items\n3. Delete items\n4. Search item by name\n5. Display all items (Sorted)\n6. Billing\n7. Expiry alert\n8. Save and exit\n");
        printf("Enter your choice : ");
        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n');
            continue;
        }
        switch (choice)
        {
        case 1:
            add();
            break;
        case 2:
            Update();
            break;
        case 3:
            delete();
            break;
        case 4:
            name_search();
            break;
        case 5:
            sort();
            break;
        case 6:
            bill();
            break;
        case 7:
            expiry_alert();
            break;
        case 8:
            save_and_exit();
            break;
        default:
            printf("Invalid input\n");
            break;
        }
    } while (choice != 8);

    return 0;
}
