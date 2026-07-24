#include "splashkit.h"

int main()
{
    const string TIMER = "GameTimer";
    const int Screen_Width = 1000;
    const int Screen_Height = 800;
    const int SpiderRadius = 20;
    const int SpiderSpeed = 4;
    const int FlyRadius = 10;

    int spiderX = Screen_Width / 2;
    int spiderY = Screen_Height / 2;
    int flyX = rnd(Screen_Width), flyY = rnd(Screen_Height);
    bool flyAppeared = false;
    long appearAtTime = 500 + rnd(1000);
    long escapeAtTime = 0;

    open_window("Fly Catch", Screen_Width, Screen_Height);

    create_timer(TIMER);
    start_timer(TIMER);

    while (!quit_requested())
    {
        if (key_down(RIGHT_KEY) && spiderX + SpiderRadius < Screen_Width)
        {
            spiderX += SpiderSpeed;
        }
        if (key_down(LEFT_KEY) && spiderX - SpiderRadius > 0)
        {
            spiderX -= SpiderSpeed;
        }

        if (key_down(UP_KEY) && spiderY - SpiderRadius > 0)
        {
            spiderY -= SpiderSpeed;
        }
        if (key_down(DOWN_KEY) && spiderY + SpiderRadius < Screen_Height)
        {
            spiderY += SpiderSpeed;
        }

        if (!flyAppeared && timer_ticks(TIMER) > appearAtTime)
        {
            flyAppeared = true;
            flyX = rnd(Screen_Width);
            flyY = rnd(Screen_Height);

            escapeAtTime = timer_ticks(TIMER) + 2000 + rnd(5000);
        }
        else if (flyAppeared && timer_ticks(TIMER) > escapeAtTime)
        {
            flyAppeared = false;
            appearAtTime = timer_ticks(TIMER) + 1000 + rnd(2000);
        }

        if (circles_intersect(spiderX, spiderY, SpiderRadius, flyX, flyY, FlyRadius))
        {
            flyAppeared = false;
            appearAtTime = timer_ticks(TIMER) + 1000 + rnd(2000);
        }

        clear_screen(color_white());
        fill_circle(color_black(), spiderX, spiderY, SpiderRadius);

        if (flyAppeared)
        {
            fill_circle(color_dark_green(), flyX, flyY, FlyRadius);
        }

        refresh_screen(60);
        process_events();
    }
}
