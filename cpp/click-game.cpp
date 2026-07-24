#include "splashkit.h"

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int TARGET_RADIUS = 30;

// Draws the target, score bar, and progress
void draw_game(int targets_left, int total_targets, int target_x, int target_y)
{
  clear_screen(COLOR_WHITE);

  // Draw background of the progress bar
  fill_rectangle(COLOR_GRAY, 20, 20, 300, 30);

  // Fill the bar based on how many targets are left
  float percent = (float)targets_left / total_targets;
  fill_rectangle(COLOR_GREEN, 20, 20, 300 * percent, 30);

  // Show how many are left to click
  draw_text("Targets Left: " + to_string(targets_left), COLOR_BLACK, 20, 60);

  // Draw the red target circle
  fill_circle(COLOR_RED, target_x, target_y, TARGET_RADIUS);

  refresh_screen(60);
}

// Checks if the player clicked inside the target
bool target_clicked(int target_x, int target_y)
{
  return mouse_clicked(LEFT_BUTTON) &&
         point_in_circle(mouse_position(), circle_at(target_x, target_y, TARGET_RADIUS));
}

int main()
{
  write_line("Welcome to Target Click!");
  int total_targets = 0;
  string input = "";

  // Ask the player how many targets they want to hit
  write("What is your target score: ");
  input = read_line();

  // Validate input - must be a number
  while (!is_integer(input))
  {
    write_line("Please enter a whole number");
    write("What is your target score: ");
    input = read_line();
  }

  total_targets = convert_to_integer(input);
  int targets_left = total_targets;

  open_window("Click Game", SCREEN_WIDTH, SCREEN_HEIGHT);

  // Start with a random target position
  int target_x = rnd(SCREEN_WIDTH - 2 * TARGET_RADIUS) + TARGET_RADIUS;
  int target_y = rnd(SCREEN_HEIGHT - 2 * TARGET_RADIUS) + TARGET_RADIUS;

  // Game loop runs until all targets are clicked or window is closed
  while (!window_close_requested("Click Game") && targets_left > 0)
  {
    process_events();

    // If player clicks the target, reduce score and move target
    if (target_clicked(target_x, target_y))
    {
      targets_left--;
      target_x = rnd(SCREEN_WIDTH - 2 * TARGET_RADIUS) + TARGET_RADIUS;
      target_y = rnd(SCREEN_HEIGHT - 2 * TARGET_RADIUS) + TARGET_RADIUS;
    }

    draw_game(targets_left, total_targets, target_x, target_y);
  }

  // Show final message when done
  clear_screen(COLOR_WHITE);
  draw_text("Well done! You hit all the targets!", COLOR_BLACK, SCREEN_WIDTH / 2 - 200, SCREEN_HEIGHT / 2);
  refresh_screen();
  delay(3000);
  return 0;
}