using SplashKitSDK;
using static SplashKitSDK.SplashKit;

class FlyCatchGame
{
    static void Main()
    {
        const string GAME_TIMER = "GameTimer";

        const int SCREEN_WIDTH = 800;
        const int SCREEN_HEIGHT = 600;
        const int SPIDER_RADIUS = 25;
        const int SPIDER_SPEED = 3;
        const int FLY_RADIUS = 10;

        int spiderX = SCREEN_WIDTH / 2;
        int spiderY = SCREEN_HEIGHT / 2;

        int flyX = Rnd(SCREEN_WIDTH);
        int flyY = Rnd(SCREEN_HEIGHT);
        bool flyAppeared = false;
        long appearAtTime = 1000 + Rnd(2000);
        long escapeAtTime = 0;
        int score = 0;

        OpenWindow("Fly Catch", SCREEN_WIDTH, SCREEN_HEIGHT);
        CreateTimer(GAME_TIMER);
        StartTimer(GAME_TIMER);

        while (!QuitRequested())
        {
            ProcessEvents();

            if (KeyDown(KeyCode.RightKey) && spiderX + SPIDER_RADIUS < SCREEN_WIDTH)
                spiderX += SPIDER_SPEED;
            if (KeyDown(KeyCode.LeftKey) && spiderX - SPIDER_RADIUS > 0)
                spiderX -= SPIDER_SPEED;
            if (KeyDown(KeyCode.DownKey) && spiderY + SPIDER_RADIUS < SCREEN_HEIGHT)
                spiderY += SPIDER_SPEED;
            if (KeyDown(KeyCode.UpKey) && spiderY - SPIDER_RADIUS > 0)
                spiderY -= SPIDER_SPEED;

            if (!flyAppeared && TimerTicks(GAME_TIMER) > appearAtTime)
            {
                flyAppeared = true;
                flyX = Rnd(SCREEN_WIDTH);
                flyY = Rnd(SCREEN_HEIGHT);
                escapeAtTime = TimerTicks(GAME_TIMER) + 2000 + Rnd(5000);
            }
            else if (flyAppeared && TimerTicks(GAME_TIMER) > escapeAtTime)
            {
                flyAppeared = false;
                appearAtTime = TimerTicks(GAME_TIMER) + 1000 + Rnd(2000);
            }

            if (flyAppeared && CirclesIntersect(spiderX, spiderY, SPIDER_RADIUS, flyX, flyY, FLY_RADIUS))
            {
                flyAppeared = false;
                appearAtTime = TimerTicks(GAME_TIMER) + 1000 + Rnd(2000);
                score++;
            }

            ClearScreen(ColorWhite());
            FillCircle(ColorBlack(), spiderX, spiderY, SPIDER_RADIUS);
            if (flyAppeared)
                FillCircle(ColorDarkGreen(), flyX, flyY, FLY_RADIUS);

            DrawText($"Score: {score}", ColorRed(), "Arial", 20, 10, 10);
            RefreshScreen(60);
        }
    }
}