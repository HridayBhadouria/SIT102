#include "splashkit.h"
#include <string>

using namespace std;

struct Account
{
    string name;
    double interestRate;
    double balance;
};

enum BankState
{
    ENTER_NAME,
    ENTER_RATE,
    ENTER_BALANCE,
    SHOW_MENU,
    DEPOSIT,
    WITHDRAW,
    ADD_INTEREST,
    SHOW_DETAILS,
    DONE
};

void draw_text_centered(string message, int y, color c = COLOR_BLACK)
{
    int w = text_width(message, "Arial", 20);
    draw_text(message, c, "Arial", 20, (800 - w) / 2, y);
}

void show_input_screen(string prompt, string input)
{
    clear_screen(COLOR_WHITE);
    draw_text_centered(prompt, 200);
    draw_text_centered(input + "_", 250, COLOR_DARK_BLUE);
    refresh_screen();
}

void show_menu()
{
    clear_screen(COLOR_WHITE);
    draw_text_centered("1: Print account details", 150);
    draw_text_centered("2: Deposit", 180);
    draw_text_centered("3: Withdraw", 210);
    draw_text_centered("4: Add interest", 240);
    draw_text_centered("5: Quit", 270);
    refresh_screen();
}

void show_account(const Account &acc)
{
    clear_screen(COLOR_WHITE);
    draw_text_centered("Account: " + acc.name, 150, COLOR_DARK_BLUE);
    draw_text_centered("Rate: " + to_string(acc.interestRate) + "%", 180, COLOR_DARK_GREEN);
    draw_text_centered("Balance: Rs " + to_string(acc.balance), 210, COLOR_DARK_RED);
    refresh_screen();
    delay(2500);
}

void deposit(Account &acc, double amount)
{
    if (amount >= 0)
        acc.balance += amount;
}

void withdraw(Account &acc, double amount)
{
    if (amount >= 0)
        acc.balance -= amount;
}

void add_interest(Account &acc, int days)
{
    double rate_per_day = acc.interestRate / 365.0;
    double total_rate = rate_per_day * days;
    double interest = (total_rate / 100.0) * acc.balance;
    acc.balance += interest;

    clear_screen(COLOR_WHITE);
    draw_text_centered("Rate is " + to_string(acc.interestRate) + "% = " + to_string(total_rate) + "%", 150);
    draw_text_centered("Interest = " + to_string(interest), 180);
    draw_text_centered("Balance = Rs " + to_string(acc.balance), 210, COLOR_DARK_GREEN);
    refresh_screen();
    delay(3000);
}

int main()
{
    open_window("Bank System", 800, 600);

    Account acc;
    string input = "";
    BankState state = ENTER_NAME;

    while (!window_close_requested("Bank System") && state != DONE)
    {
        process_events();

        if (key_typed(BACKSPACE_KEY) && !input.empty())
        {
            input.pop_back();
        }

        for (char c = ' '; c <= '~'; c++)
        {
            if (key_typed(static_cast<key_code>(c)))
            {
                input += c;
            }
        }

        if (key_typed(RETURN_KEY))
        {
            switch (state)
            {
            case ENTER_NAME:
                acc.name = input;
                input = "";
                state = ENTER_RATE;
                break;
            case ENTER_RATE:
                acc.interestRate = stod(input);
                input = "";
                state = ENTER_BALANCE;
                break;
            case ENTER_BALANCE:
                acc.balance = stod(input);
                input = "";
                state = SHOW_MENU;
                break;
            case DEPOSIT:
                deposit(acc, stod(input));
                input = "";
                state = SHOW_MENU;
                break;
            case WITHDRAW:
                withdraw(acc, stod(input));
                input = "";
                state = SHOW_MENU;
                break;
            case ADD_INTEREST:
                add_interest(acc, stoi(input));
                input = "";
                state = SHOW_MENU;
                break;
            default:
                break;
            }
        }

        if (state == ENTER_NAME)
            show_input_screen("Enter account name:", input);
        else if (state == ENTER_RATE)
            show_input_screen("Enter interest %:", input);
        else if (state == ENTER_BALANCE)
            show_input_screen("Enter initial amount:", input);
        else if (state == SHOW_MENU)
        {
            show_menu();
            if (key_typed(NUM_1_KEY)) state = SHOW_DETAILS;
            if (key_typed(NUM_2_KEY)) state = DEPOSIT;
            if (key_typed(NUM_3_KEY)) state = WITHDRAW;
            if (key_typed(NUM_4_KEY)) state = ADD_INTEREST;
            if (key_typed(NUM_5_KEY)) state = DONE;
        }
        else if (state == SHOW_DETAILS)
        {
            show_account(acc);
            state = SHOW_MENU;
        }
        else if (state == DEPOSIT)
            show_input_screen("Amount deposited:", input);
        else if (state == WITHDRAW)
            show_input_screen("Amount withdrawn:", input);
        else if (state == ADD_INTEREST)
            show_input_screen("Interest for how many days:", input);
    }

    return 0;
}