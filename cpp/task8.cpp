#include "splashkit.h"

// Constants for game settings
const string GAME_TIMER = "GameTimer";
const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int SPIDER_RADIUS = 25;
const int SPIDER_SPEED = 3;
const int FLY_RADIUS = 10;

// Struct for Fly Data
struct fly_data
{
    bool appeared;
    double x, y;
    long appear_at_time;
    long escape_at_time;
};

// Struct for Spider Data
struct spider_data
{
    double x, y;
};

// Struct for Game Data
struct game_data
{
    spider_data spider;
    fly_data fly;
};

// Draw spider on screen
void draw_spider(const spider_data &spider)
{
    fill_circle(COLOR_BLACK, spider.x, spider.y, SPIDER_RADIUS);
}

// Draw fly if it has appeared
void draw_fly(const fly_data &fly)
{
    if (fly.appeared)
    {
        fill_circle(COLOR_DARK_GREEN, fly.x, fly.y, FLY_RADIUS);
    }
}

// Draw the full game scene
void draw_game(const game_data &game)
{
    clear_screen(COLOR_WHITE);
    draw_spider(game.spider);
    draw_fly(game.fly);
    refresh_screen(60);
}

// Initialize a new spider at the center
spider_data new_spider()
{
    return {SCREEN_WIDTH / 2.0, SCREEN_HEIGHT / 2.0};
}

// Initialize fly at random position, set appearance time
fly_data new_fly()
{
    fly_data result;
    result.x = rnd(SCREEN_WIDTH);
    result.y = rnd(SCREEN_HEIGHT);
    result.appeared = false;
    result.appear_at_time = 1000 + rnd(2000);
    result.escape_at_time = 0;
    return result;
}

// Check if it's time for the fly to appear
bool time_to_appear(const fly_data &fly, long current_time)
{
    return !fly.appeared && current_time > fly.appear_at_time;
}

// Check if it's time for the fly to disappear
bool time_to_escape(const fly_data &fly, long current_time)
{
    return fly.appeared && current_time > fly.escape_at_time;
}

// Check if spider has caught the fly
bool spider_caught_fly(const spider_data &spider, const fly_data &fly)
{
    return fly.appeared && circles_intersect(
        spider.x, spider.y, SPIDER_RADIUS,
        fly.x, fly.y, FLY_RADIUS);
}

// Main game loop
int main()
{
    game_data game;
    game.spider = new_spider();
    game.fly = new_fly();

    open_window("Fly Catch", SCREEN_WIDTH, SCREEN_HEIGHT);
    create_timer(GAME_TIMER);
    start_timer(GAME_TIMER);

    while (!quit_requested())
    {
        // Handle Spider Movement
        if (key_down(RIGHT_KEY) && game.spider.x + SPIDER_RADIUS < SCREEN_WIDTH)
            game.spider.x += SPIDER_SPEED;
        if (key_down(LEFT_KEY) && game.spider.x - SPIDER_RADIUS > 0)
            game.spider.x -= SPIDER_SPEED;
        if (key_down(DOWN_KEY) && game.spider.y + SPIDER_RADIUS < SCREEN_HEIGHT)
            game.spider.y += SPIDER_SPEED;
        if (key_down(UP_KEY) && game.spider.y - SPIDER_RADIUS > 0)
            game.spider.y -= SPIDER_SPEED;

        long current_time = timer_ticks(GAME_TIMER);

        // Fly appearance and escape logic
        if (time_to_appear(game.fly, current_time))
        {
            game.fly.appeared = true;
            game.fly.x = rnd(SCREEN_WIDTH);
            game.fly.y = rnd(SCREEN_HEIGHT);
            game.fly.escape_at_time = current_time + 2000 + rnd(5000);
        }
        else if (time_to_escape(game.fly, current_time))
        {
            game.fly.appeared = false;
            game.fly.appear_at_time = current_time + 1000 + rnd(2000);
        }

        // Check if spider caught the fly
        if (spider_caught_fly(game.spider, game.fly))
        {
            game.fly.appeared = false;
            game.fly.appear_at_time = current_time + 1000 + rnd(2000);
        }

        draw_game(game);
        process_events();
    }

    return 0;
}