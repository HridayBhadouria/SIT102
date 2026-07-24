#include "splashkit.h"
#include <string>  // Needed for std::to_string

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define PLAYER_RADIUS 30
#define MAX_ROCKS 100

struct Rock
{
    double x, y;
    double size;
    double speed;
};

struct GameData
{
    Rock rocks[MAX_ROCKS];
    int rock_count;
    double player_x, player_y;
    int score;
    int lives;
    unsigned int next_rock_time;
};

// Create a new rock
Rock create_rock()
{
    Rock rock;
    rock.size = rnd(20, 200);
    rock.x = rnd(rock.size / 2, SCREEN_WIDTH - rock.size / 2);
    rock.y = -rock.size;
    rock.speed = rnd(1, 5);
    return rock;
}

// Check collision using squared distance (no geometry, no sqrt)
bool circles_collide(double x1, double y1, double r1, double x2, double y2, double r2)
{
    double dx = x1 - x2;
    double dy = y1 - y2;
    double r_sum = r1 + r2;
    return (dx * dx + dy * dy) < (r_sum * r_sum);
}

// Add a new rock to the game
void add_rock(GameData &game)
{
    if (game.rock_count >= MAX_ROCKS) return;
    game.rocks[game.rock_count] = create_rock();
    game.rock_count++;
    game.score += 1;
    game.next_rock_time = current_ticks() + rnd(1000, 6000);
}

// Update the position of rocks and handle collisions
void update_rocks(GameData &game)
{
    for (int i = 0; i < game.rock_count;)
    {
        Rock &rock = game.rocks[i];
        rock.y += rock.speed;

        if (rock.y - rock.size > SCREEN_HEIGHT)
        {
            game.score += (int)rock.size;
            game.rocks[i] = game.rocks[game.rock_count - 1];
            game.rock_count--;
        }
        else if (circles_collide(rock.x, rock.y, rock.size / 2, game.player_x, game.player_y, PLAYER_RADIUS))
        {
            game.lives--;
            game.rocks[i] = game.rocks[game.rock_count - 1];
            game.rock_count--;
        }
        else
        {
            i++;
        }
    }
}

// Move player left/right based on input
void handle_input(GameData &game)
{
    if (key_down(LEFT_KEY)) game.player_x -= 3;
    if (key_down(RIGHT_KEY)) game.player_x += 3;

    // Clamp player position
    if (game.player_x < PLAYER_RADIUS) game.player_x = PLAYER_RADIUS;
    if (game.player_x > SCREEN_WIDTH - PLAYER_RADIUS) game.player_x = SCREEN_WIDTH - PLAYER_RADIUS;
}

// Draw the player, rocks, and UI
void draw_game(const GameData &game)
{
    clear_screen(COLOR_BLACK);

    draw_text("Score: " + std::to_string(game.score), COLOR_WHITE, 20, 20);
    draw_text("Lives: " + std::to_string(game.lives), COLOR_WHITE, 20, 50);

    fill_circle(COLOR_BLUE, game.player_x, game.player_y, PLAYER_RADIUS);

    for (int i = 0; i < game.rock_count; i++)
    {
        fill_circle(COLOR_RED, game.rocks[i].x, game.rocks[i].y, game.rocks[i].size / 2);
    }

    refresh_screen(60);
}

// Main loop
int main()
{
    open_window("Rock Dodge Game", SCREEN_WIDTH, SCREEN_HEIGHT);

    GameData game;
    game.rock_count = 0;
    game.score = 0;
    game.lives = 3;
    game.player_x = SCREEN_WIDTH / 2;
    game.player_y = SCREEN_HEIGHT - 50;
    game.next_rock_time = current_ticks() + rnd(1000, 6000);

    while (!window_close_requested("Rock Dodge Game") && game.lives > 0)
    {
        process_events();

        if (current_ticks() > game.next_rock_time)
        {
            add_rock(game);
        }

        handle_input(game);
        update_rocks(game);
        draw_game(game);
    }

    // Game Over screen
    clear_screen(COLOR_BLACK);
    draw_text("GAME OVER", COLOR_RED, "arial", 36, SCREEN_WIDTH / 2 - 100, SCREEN_HEIGHT / 2 - 30);
    draw_text("Final Score: " + std::to_string(game.score), COLOR_WHITE, "arial", 24, SCREEN_WIDTH / 2 - 90, SCREEN_HEIGHT / 2 + 20);
    refresh_screen();
    delay(3000);

    return 0;
}