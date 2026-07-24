#include <stdio.h>
#include <cstdlib>
#include <string>
#include "splashkit.h"
#include "dynamic_array.hpp"

using std::string;
using std::to_string;

// --- Helper Functions for Input ---
double read_double(string prompt)
{
    write(prompt);
    return convert_to_double(read_line());
}

int read_integer(string prompt)
{
    write(prompt);
    return convert_to_integer(read_line());
}

// --- Transaction Types ---
enum TransactionType
{
    Deposit,
    Withdrawal,
    BalanceCheck
};

// --- Transaction Struct ---
struct Transaction
{
    TransactionType type;
    double amount;
    string description;
};

// --- Account Struct with Dynamic Array of Transactions ---
struct Account
{
    string name;
    int pin;
    double balance;
    int failed_attempts;
    bool is_locked;
    dynamic_array<Transaction> transactions;
};

// --- Add Transaction Entry ---
void add_transaction(Account &acc, TransactionType type, double amount)
{
    Transaction tx;
    tx.type = type;
    tx.amount = amount;

    if (type == Deposit)
        tx.description = "Deposited $" + to_string(amount);
    else if (type == Withdrawal)
        tx.description = "Withdrew $" + to_string(amount);
    else
        tx.description = "Checked balance";

    add_to_dynamic_array(acc.transactions, tx);
}

// --- Deposit Money ---
void deposit(Account &acc)
{
    double amt = read_double("Enter amount to deposit: ");
    if (amt <= 0)
    {
        write_line("Invalid amount.");
        return;
    }

    acc.balance += amt;
    add_transaction(acc, Deposit, amt);
    write_line("Deposit successful.");
}

// --- Withdraw Money ---
void withdraw(Account &acc)
{
    double amt = read_double("Enter amount to withdraw: ");
    if (amt <= 0)
    {
        write_line("Invalid amount.");
        return;
    }

    if (amt > acc.balance)
    {
        write_line("Insufficient balance.");
        return;
    }

    acc.balance -= amt;
    add_transaction(acc, Withdrawal, amt);
    write_line("Withdrawal successful.");
}

// --- Check Balance ---
void show_balance(Account &acc)
{
    write("Your balance is: $");
    write_line(to_string(acc.balance));
    add_transaction(acc, BalanceCheck, 0);
}

// --- Display Transaction History ---
void view_transactions(const Account &acc)
{
    write_line("--- Transaction History ---");
    if (length(acc.transactions) == 0)
    {
        write_line("No transactions found.");
        return;
    }

    for (int i = 0; i < length(acc.transactions); i++)
    {
        write_line(acc.transactions[i].description);
    }
}

// --- Display ATM Menu ---
void show_menu()
{
    write_line("\n--- ATM Menu ---");
    write_line("1. Deposit");
    write_line("2. Withdraw");
    write_line("3. Check Balance");
    write_line("4. View Transactions");
    write_line("5. Exit");
}

// --- Authenticate PIN ---
int authenticate(Account accounts[], int size)
{
    for (int attempt = 1; attempt <= 3; attempt++)
    {
        int input_pin = read_integer("Enter your 4-digit PIN: ");

        for (int i = 0; i < size; i++)
        {
            if (accounts[i].pin == input_pin)
            {
                if (accounts[i].is_locked)
                {
                    write_line("Account is locked.");
                    return -1;
                }

                accounts[i].failed_attempts = 0;
                write_line("Welcome, " + accounts[i].name + "!");
                return i;
            }
        }

        write_line("Incorrect PIN.");
    }

    return -1;
}

// --- MAIN FUNCTION ---
int main()
{
    Account accounts[3] = {
        {"Alice", 1234, 1000.0, 0, false, new_dynamic_array<Transaction>()},
        {"Bob", 2345, 1500.0, 0, false, new_dynamic_array<Transaction>()},
        {"Charlie", 3456, 2000.0, 0, false, new_dynamic_array<Transaction>()}
    };

    write_line("=== Welcome to the Enhanced ATM Simulator ===");

    int user_index = authenticate(accounts, 3);
    if (user_index == -1)
    {
        write_line("Access denied. Exiting...");
        return 0;
    }

    Account &user = accounts[user_index];
    int choice;

    do
    {
        show_menu();
        choice = read_integer("Choose an option: ");
        switch (choice)
        {
        case 1:
            deposit(user);
            break;
        case 2:
            withdraw(user);
            break;
        case 3:
            show_balance(user);
            break;
        case 4:
            view_transactions(user);
            break;
        case 5:
            write_line("Thank you! Logging out...");
            break;
        default:
            write_line("Invalid option.");
        }
    } while (choice != 5);

    return 0;
}