#include "splashkit.h"
#include "dynamic-array-2.hpp"
#include <string>
using namespace std;

// Item structure to store product details
struct Item
{
    string item_name;
    double base_price;
    double selling_price;
    int quantity;
};

// Store structure to hold all items and financials
struct Store
{
    dynamic_array<Item> inventory;
    double revenue = 0;
    double profit = 0;

    Store() : inventory(10) {}
};

// Input helpers
int get_int(const string &msg)
{
    write_line(msg);
    return stoi(read_line());
}

double get_double(const string &msg)
{
    write_line(msg);
    return stod(read_line());
}

// Convert text to lowercase
string to_lower(const string &input)
{
    string result = input;
    for (char &ch : result)
        ch = tolower(ch);
    return result;
}

// Add a new item to the store
void insert_item(Store &s)
{
    Item i;
    write_line("Product name:");
    i.item_name = read_line();
    i.base_price = get_double("Base price:");
    i.selling_price = get_double("Selling price:");
    i.quantity = get_int("Quantity in stock:");
    s.inventory.add(i);
    write_line("Item successfully added.");
}

// Return matching item indices for a search string
dynamic_array<int> find_items(const Store &s, const string &keyword)
{
    dynamic_array<int> results(5);
    string key = to_lower(keyword);
    for (int i = 0; i < s.inventory.size; i++)
    {
        if (to_lower(s.inventory[i].item_name).find(key) != string::npos)
            results.add(i);
    }
    return results;
}

// Remove an item
void remove_item(Store &s)
{
    string term;
    write_line("Search item to delete:");
    term = read_line();
    dynamic_array<int> found = find_items(s, term);

    if (found.size == 0)
    {
        write_line("No matches.");
        return;
    }

    for (int i = 0; i < found.size; i++)
        write_line(to_string(i + 1) + ". " + s.inventory[found[i]].item_name);

    int selection = get_int("Choose number to delete:");
    if (selection < 1 || selection > found.size)
    {
        write_line("Invalid input.");
        return;
    }

    s.inventory.remove(found[selection - 1]);
    write_line("Item deleted.");
}

// Modify item data
void modify_item(Store &s)
{
    string term;
    write_line("Search item to edit:");
    term = read_line();
    dynamic_array<int> found = find_items(s, term);

    if (found.size == 0)
    {
        write_line("No matches.");
        return;
    }

    for (int i = 0; i < found.size; i++)
        write_line(to_string(i + 1) + ". " + s.inventory[found[i]].item_name);

    int selection = get_int("Choose number to update:");
    if (selection < 1 || selection > found.size)
    {
        write_line("Invalid input.");
        return;
    }

    Item &itm = s.inventory[found[selection - 1]];

    while (true)
    {
        write_line("Edit Menu:");
        write_line("1. Name: " + itm.item_name);
        write_line("2. Cost: $" + to_string(itm.base_price));
        write_line("3. Price: $" + to_string(itm.selling_price));
        write_line("4. Stock: " + to_string(itm.quantity));
        write_line("5. Exit Edit Mode");

        int ch = get_int("What do you want to update?");
        if (ch == 1)
        {
            write_line("New name:");
            itm.item_name = read_line();
        }
        else if (ch == 2)
        {
            itm.base_price = get_double("New base price:");
        }
        else if (ch == 3)
        {
            itm.selling_price = get_double("New sale price:");
        }
        else if (ch == 4)
        {
            itm.quantity = get_int("New stock count:");
        }
        else if (ch == 5)
            break;
        else
            write_line("Invalid option.");
    }
}

// Sell product
void process_sale(Store &s)
{
    string term;
    write_line("Search item to sell:");
    term = read_line();
    dynamic_array<int> found = find_items(s, term);

    if (found.size == 0)
    {
        write_line("No matches.");
        return;
    }

    for (int i = 0; i < found.size; i++)
        write_line(to_string(i + 1) + ". " + s.inventory[found[i]].item_name);

    int selection = get_int("Choose number to sell:");
    if (selection < 1 || selection > found.size)
    {
        write_line("Invalid input.");
        return;
    }

    Item &itm = s.inventory[found[selection - 1]];
    int qty = get_int("How many units to sell:");

    if (qty <= 0 || qty > itm.quantity)
    {
        write_line("Not enough stock or invalid quantity.");
        return;
    }

    double sale = itm.selling_price * qty;
    double gain = (itm.selling_price - itm.base_price) * qty;

    s.revenue += sale;
    s.profit += gain;
    itm.quantity -= qty;

    write_line("Sold " + to_string(qty) + " of " + itm.item_name + ".");
}

// Display store stats
void report(const Store &s)
{
    double inventory_value = 0;
    int low_stock_count = 0;

    for (int i = 0; i < s.inventory.size; i++)
    {
        const Item &itm = s.inventory[i];
        inventory_value += itm.base_price * itm.quantity;
        if (itm.quantity < 10) low_stock_count++;
    }

    write_line("--- Store Report ---");
    write_line("Total Revenue: $" + to_string(s.revenue));
    write_line("Total Profit: $" + to_string(s.profit));
    write_line("Products Listed: " + to_string(s.inventory.size));
    write_line("Inventory Value: $" + to_string(inventory_value));
    write_line("Low-stock Items: " + to_string(low_stock_count));
    write_line("---------------------");
}

// Menu loop
int main()
{
    Store mystore;

    while (true)
    {
        write_line("\n=== Store Menu ===");
        write_line("1. Add Item");
        write_line("2. Delete Item");
        write_line("3. Edit Item");
        write_line("4. Make a Sale");
        write_line("5. View Report");
        write_line("6. Exit");

        int option = get_int("Select option:");

        if (option == 1) insert_item(mystore);
        else if (option == 2) remove_item(mystore);
        else if (option == 3) modify_item(mystore);
        else if (option == 4) process_sale(mystore);
        else if (option == 5) report(mystore);
        else if (option == 6)
        {
            write_line("Exiting program.");
            break;
        }
        else
            write_line("Invalid choice. Try again.");
    }

    return 0;
}