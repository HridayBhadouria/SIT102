using static System.Console;

public class Program
{
    public static void Main()
    {
        Write("Enter your name: ");
        string name = ReadLine();

        Greeting greet = new Greeting("Hello World!");
        greet.Print(name);
    }
}

class Greeting
{
    private string _message;

    public Greeting(string message)
    {
        _message = message;
    }

    public void Print(string name)
    {
        WriteLine($"Hello {name}! {_message}");
    }
}