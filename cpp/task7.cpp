#include "splashkit.h"
#include <string>
using std::string;
using std::to_string;

// Function to read a valid whole number
int read_integer(string prompt)
{
    string input;
    write(prompt);
    input = read_line();

    while (!is_integer(input))
    {
        write_line("Please enter a whole number");
        write(prompt);
        input = read_line();
    }

    return convert_to_integer(input);
}

// Function to read a team name
string read_team_name(string prompt)
{
    write(prompt);
    return read_line();
}

// Function to calculate score
int calculate_score(int goals, int behinds)
{
    return (goals * 6) + behinds;
}

// Function to print team details
void print_team_details(string name, int goals, int behinds, int score)
{
    write_line(name + ": " + to_string(goals) + ", " + to_string(behinds) + ", " + to_string(score));
}

// Function to print who is winning
void print_winner(string team1, int score1, string team2, int score2)
{
    if (score1 > score2)
        write_line("The " + team1 + " are winning");
    else if (score2 > score1)
        write_line("The " + team2 + " are winning");
    else
        write_line("It is currently a draw!");
}

// Function to print menu
int print_menu()
{
    write_line("\nMenu:");
    write_line("1: Update Team 1 goals");
    write_line("2: Update Team 1 behinds");
    write_line("3: Update Team 2 goals");
    write_line("4: Update Team 2 behinds");
    write_line("5: Print details");
    write_line("6: Quit");
    return read_integer("Option: ");
}

int main()
{
    write_line("Welcome to the AFL score calculator!");

    string team1 = read_team_name("Enter team 1 name: ");
    int goals1 = read_integer("goals: ");
    int behinds1 = read_integer("behinds: ");

    string team2 = read_team_name("Enter team 2 name: ");
    int goals2 = read_integer("goals: ");
    int behinds2 = read_integer("behinds: ");

    bool quit = false;
    while (!quit)
    {
        int score1 = calculate_score(goals1, behinds1);
        int score2 = calculate_score(goals2, behinds2);
        write_line("\nCalculating details...");
        print_winner(team1, score1, team2, score2);

        print_team_details(team1, goals1, behinds1, score1);
        print_team_details(team2, goals2, behinds2, score2);

        int choice = print_menu();
        switch (choice)
        {
        case 1:
            goals1 = read_integer("goals: ");
            break;
        case 2:
            behinds1 = read_integer("behinds: ");
            break;
        case 3:
            goals2 = read_integer("goals: ");
            break;
        case 4:
            behinds2 = read_integer("behinds: ");
            break;
        case 5:
            continue;
        case 6:
        {
            string confirm;
            do
            {
                write("Are you sure you want to quit? [Y/n]: ");
                confirm = read_line();
            } while (confirm != "y" && confirm != "n" && confirm != "Y" && confirm != "N");

            if (confirm == "y" || confirm == "Y")
            {
                quit = true;
                write_line("Bye!");
            }
            break;
        }
        default:
            write_line("Please enter a number between 1 and 6");
        }
    }

    return 0;
}