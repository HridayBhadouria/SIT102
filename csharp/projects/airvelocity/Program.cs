using static System.Convert;
using static System.Console;

const double STROUHAL_LOW_EFFICIENCY = 0.4;
const double STROUHAL_HIGH_EFFICIENCY = 0.2;

string birdName, line;
double freq, amp;
WriteLine("Bird Airspeed Calculator");
WriteLine("This program calculates the airspeed of a bird based on its wingbeat frequency and amplitude.");

Write("Enter the name of the bird: ");
birdName = ReadLine();

Write("Enter the wingbeat frequency (Hz): ");
line = ReadLine();
freq = ToDouble(line);

Write("Enter the wingbeat amplitude (m): ");
line = ReadLine();
amp = ToDouble(line);

double resultMax, resultMin;
resultMax = freq * amp / STROUHAL_HIGH_EFFICIENCY;
resultMin = freq * amp / STROUHAL_LOW_EFFICIENCY;

WriteLine();
WriteLine($"The bird '{birdName}' has an estimated airspeed between {resultMin:F2} m/s and {resultMax:F2} m/s.");

WriteLine("Press any key to exit...");
ReadKey();
