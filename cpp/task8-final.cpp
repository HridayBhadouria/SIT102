#include "splashkit.h"
#include <string>
using std::string;
using std::stoi;
using std::to_string;

// Menu choices
enum menu_option
{
    read_book_option = 1,
    print_book_option,
    quit_option
};

// Book details
struct book_data
{
    string title;
    string location;
    int pages;
};

// Ask user to type book info
book_data read_book()
{
    book_data book;

    write("\nLet's add a new book!\n");
    write("What is the name of the book? ");
    getline(cin, book.title);

    write("Where can we find this book (link or shelf)? ");
    getline(cin, book.location);

    write("How many pages are in the book? ");
    book.pages = stoi(read_line());

    return book;
}

// Show the book info
void print_book(const book_data &book)
{
    write_line("\nHere is your book info:");
    write_line("📘 Title: " + book.title);
    write_line("📍 Location: " + book.location);
    write_line("📄 Pages: " + to_string(book.pages));
}

// Show menu and ask for choice
menu_option read_menu_option()
{
    write_line("\nWhat would you like to do?");
    write_line("1 - Add a new book");
    write_line("2 - Show my book");
    write_line("3 - Quit");
    write("Type your choice (1, 2 or 3): ");

    int choice = stoi(read_line()); 

    return static_cast<menu_option>(choice);
}

// Main game loop
int main()
{
    book_data my_book;
    bool book_added = false;
    menu_option choice;

    write("📚 Welcome to the Book Entry Program! 📚\n");

    do
    {
        choice = read_menu_option();

        if (choice == read_book_option)
        {
            my_book = read_book();
            book_added = true;
        }
        else if (choice == print_book_option)
        {
            if (book_added)
            {
                print_book(my_book);
            }
            else
            {
                write("\nYou haven't added a book yet! 📖\n");
            }
        }
        else if (choice == quit_option)
        {
            write("\nThanks for using the Book Entry Program! Goodbye! 👋\n");
        }
        else
        {
            write("\nOops! That's not a valid choice. Try again.\n");
        }

    } while (choice != quit_option);

    return 0;
}