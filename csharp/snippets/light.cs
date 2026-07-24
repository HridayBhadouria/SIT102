using System;
using SplashKitSDK;

public class Program
{
    public static void Main()
    {
        SplashKit.OpenWindow("Light Switch", 300, 300);

        SplashKit.DownloadBitmap("On", "/Users/hriday/Documents/Code/MyCppCode/MyLightProject/Resources/medium-on-light.png", 443);
        SplashKit.DownloadBitmap("Off", "/Users/hriday/Documents/Code/MyCppCode/MyLightProject/Resources/medium-off-light.png", 443);

        Light lamp = new Light(100, 100);

        while (!SplashKit.WindowCloseRequested("Light Switch"))
        {
            SplashKit.ProcessEvents();

            if (SplashKit.MouseClicked(MouseButton.LeftButton) && lamp.IsUnderPointer())
            {
                lamp.Switch();
            }

            SplashKit.ClearScreen(lamp.Powered ? Color.Black : Color.White);
            lamp.Draw();
            SplashKit.RefreshScreen();
        }
    }
}

public class Light
{
    private Bitmap _on, _off;
    private double _x, _y;
    private bool _powered;

  public Light(double x, double y)
{
    _on = SplashKit.LoadBitmap("On", "Resources/medium-on-light.png");
    _off = SplashKit.LoadBitmap("Off", "Resources/medium-off-light.png");
    _x = x;
    _y = y;
    _powered = false;
}

    public void Switch()
    {
        _powered = !_powered;
    }

    public void Draw()
    {
        SplashKit.DrawBitmap(_powered ? _on : _off, _x, _y);
    }

    public bool IsUnderPointer()
    {
        Rectangle rect = SplashKit.BitmapBoundingRectangle(_on);
        rect.X = _x;
        rect.Y = _y;
        return SplashKit.PointInRectangle(SplashKit.MousePosition(), rect);
    }

    public bool Powered => _powered;
}