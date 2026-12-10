using AdventOfCode.Loader;

Console.WriteLine("AdventOfCode 2026 Runner");

Console.WriteLine("Enter Day to run:");
var day = Convert.ToInt32(Console.ReadLine());

Console.WriteLine("Enter Challenge Part ([f]irst, [s]econd):");
var challangeType = Console.ReadLine() switch
{
    "f" => ChallengeType.First,
    "s" => ChallengeType.Second,
    _ => throw new NotImplementedException()
};

await AdventOfCodeTaskLoader.ExecuteAsync(day, challangeType);

Console.WriteLine($"Day {day} {challangeType} part executed at: {DateTime.Now}");
