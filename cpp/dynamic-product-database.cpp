#include <stdio.h>
#include <string>

using namespace std;

struct Product
{
    string name;
    float cost_price;
    float sale_price;
    int stock;
};

struct Store
{
    Product *products;
    int count;
    int capacity;
    float total_sales;
    float total_profit;
};

void init_store(Store &store)
{
    store.capacity = 10;
    store.count = 0;
    store.total_sales = 0;
    store.total_profit = 0;
    store.products = new Product[store.capacity];
}

void resize_store(Store &store)
{
    int new_capacity = store.capacity * 2;
    Product *new_products = new Product[new_capacity];

    for (int i = 0; i < store.count; i++)
    {
        new_products[i] = store.products[i];
    }

    delete[] store.products;
    store.products = new_products;
    store.capacity = new_capacity;
}

void add_product(Store &store)
{
    if (store.count == store.capacity)
    {
        resize_store(store);
    }

    char temp_name[100];
    float cost, sale;
    int stock;

    printf("Enter product name: ");
    scanf(" %[^\n]", temp_name);

    printf("Enter cost price: ");
    scanf("%f", &cost);

    printf("Enter sale price: ");
    scanf("%f", &sale);

    printf("Enter stock quantity: ");
    scanf("%d", &stock);

    Product &p = store.products[store.count];
    p.name = temp_name;
    p.cost_price = cost;
    p.sale_price = sale;
    p.stock = stock;

    store.count++;
    printf("Product added successfully.\n");
}

int search_product(const Store &store)
{
    char search_term[100];
    printf("Enter part of product name: ");
    scanf(" %[^\n]", search_term);

    int matches[store.count];
    int found = 0;

    for (int i = 0; i < store.count; i++)
    {
        if (store.products[i].name.find(search_term) != string::npos)
        {
            printf("%d. %s\n", found, store.products[i].name.c_str());
            matches[found++] = i;
        }
    }

    if (found == 0)
    {
        printf("No matching product.\n");
        return -1;
    }

    int choice;
    printf("Enter number to select: ");
    scanf("%d", &choice);

    if (choice >= 0 && choice < found)
        return matches[choice];

    return -1;
}

void delete_product(Store &store)
{
    int index = search_product(store);
    if (index == -1) return;

    for (int i = index; i < store.count - 1; i++)
    {
        store.products[i] = store.products[i + 1];
    }

    store.count--;
    printf("Product deleted.\n");
}

void update_product(Store &store)
{
    int index = search_product(store);
    if (index == -1) return;

    Product &p = store.products[index];
    int choice;

    do
    {
        printf("\nUpdating: %s\n", p.name.c_str());
        printf("1. Update name\n2. Update cost price\n3. Update sale price\n4. Update stock\n5. Quit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            char new_name[100];
            printf("Enter new name: ");
            scanf(" %[^\n]", new_name);
            p.name = new_name;
        }
        else if (choice == 2)
        {
            printf("Enter new cost price: ");
            scanf("%f", &p.cost_price);
        }
        else if (choice == 3)
        {
            printf("Enter new sale price: ");
            scanf("%f", &p.sale_price);
        }
        else if (choice == 4)
        {
            printf("Enter new stock: ");
            scanf("%d", &p.stock);
        }

    } while (choice != 5);
}

void sell_product(Store &store)
{
    int index = search_product(store);
    if (index == -1) return;

    Product &p = store.products[index];
    int qty;
    printf("Enter quantity to sell: ");
    scanf("%d", &qty);

    if (qty > p.stock)
    {
        printf("Not enough stock.\n");
        return;
    }

    float sale_value = qty * p.sale_price;
    float cost_value = qty * p.cost_price;

    p.stock -= qty;
    store.total_sales += sale_value;
    store.total_profit += (sale_value - cost_value);

    printf("Sold %d of %s\n", qty, p.name.c_str());
}

void print_status(const Store &store)
{
    float stock_value = 0;
    int low_stock = 0;

    for (int i = 0; i < store.count; i++)
    {
        stock_value += store.products[i].cost_price * store.products[i].stock;
        if (store.products[i].stock < 10)
            low_stock++;
    }

    printf("\n--- Store Status ---\n");
    printf("Products: %d\n", store.count);
    printf("Total Sales: $%.2f\n", store.total_sales);
    printf("Total Profit: $%.2f\n", store.total_profit);
    printf("Stock Value: $%.2f\n", stock_value);
    printf("Low Stock (<10): %d\n", low_stock);
}

void free_store(Store &store)
{
    delete[] store.products;
}

int main()
{
    Store store;
    init_store(store);

    int choice;
    while (true)
    {
        printf("\n--- Store POS Menu ---\n");
        printf("1. Add product\n2. Delete product\n3. Update product\n4. Sell product\n5. Print status\n6. Quit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) add_product(store);
        else if (choice == 2) delete_product(store);
        else if (choice == 3) update_product(store);
        else if (choice == 4) sell_product(store);
        else if (choice == 5) print_status(store);
        else if (choice == 6) break;
        else printf("Invalid choice.\n");
    }

    free_store(store);
    return 0;
}