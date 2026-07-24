using System;
using SplashKitSDK;

public class SavingsCalculator
{
    public static void Main()
    {
        new Window("Savings Calculator", 400, 300);
        string title;
        double goalAmount, targetWeeks, currentSavings, weeklySavings;
        
        Console.Write("What are you saving for? Enter title: ");
        title = Console.ReadLine();

        Console.Write("How much do you need to save? Enter dollars: ");
        goalAmount = Convert.ToDouble(Console.ReadLine());

        Console.Write("How long before the purchase? Enter weeks: ");
        targetWeeks = Convert.ToDouble(Console.ReadLine());

        Console.Write("How much do you have already? Enter dollars: ");
        currentSavings = Convert.ToDouble(Console.ReadLine());

        Console.Write("How much can you save each week? Enter dollars: ");
        weeklySavings = Convert.ToDouble(Console.ReadLine());

        double requiredPerWeek = goalAmount / targetWeeks;
        double weeksNeeded = (goalAmount - currentSavings) / weeklySavings;

        Console.WriteLine($"\nFor the {title}, you need to save {requiredPerWeek:F2} dollars a week.");
        Console.WriteLine($"Based on current savings, you will need {weeksNeeded:F1} weeks to save ${goalAmount}");

        do
        {
            SplashKit.ProcessEvents();
            SplashKit.ClearScreen(Color.White);

            SplashKit.DrawText($"Saving for: {title}", Color.Black, 50, 50);
            SplashKit.DrawText($"Target: ${goalAmount}", Color.Black, 50, 80);
            SplashKit.DrawText($"You must save: ${requiredPerWeek:F2}/week", Color.Black, 50, 110);
            SplashKit.DrawText($"Time needed: {weeksNeeded:F1} weeks", Color.Black, 50, 140);

            SplashKit.RefreshScreen(60);
        } while (!SplashKit.WindowCloseRequested("Savings Calculator"));
    }
}
