using AdventOfCode.Command;
using AdventOfCode.Loader;

namespace AdventOfCode.Days;

[CommandContaining(typeof(long), nameof(Input))]
public static partial class Day05
{
    [AdventOfCodeTask(day: 5, challengeType: ChallengeType.First)]
    public static void Run1()
    {
        var single = Commands.Select(c => c(0)).Distinct().ToList();
        var @double = single.SelectMany(l1 => Commands.Select(c2 => c2(l1))).Distinct().ToList();
        var triple = @double.SelectMany(l2 => Commands.Select(c3 => c3(l2))).Distinct().ToList();
        
        var allResults = single.Union(@double).Union(triple).Distinct();
        Console.WriteLine($"Part 1: {allResults.Sum()}");
    }
    
    [AdventOfCodeTask(day: 5, challengeType: ChallengeType.Second)]
    public static void Run2()
    {
        var lastSize = 0;
        IList<long> possibleNumbers = [0];

        while (lastSize != possibleNumbers.Count)
        {
            lastSize = possibleNumbers.Count;
            possibleNumbers = possibleNumbers
                .SelectMany(l => Commands.Select(c => c(l)))
                .Where(l => l < 10000)
                .Distinct()
                .ToList();
        }
        
        Console.WriteLine($"Part 1: {possibleNumbers.Sum()}");
    }

    [Command(@"\[([0-9]+?)\]")]
    private static long Value(long input, long a) =>
        input == 0
            ? a
            : long.Parse($"{input}{a}");

    [Command(@"\[\*([0-9]+?)\]")]
    private static long Mul(long input, long a) => input * a;

    [Command(@"\[/([0-9]+?)\]")]
    private static long Div(long input, long a) => input / a;

    [Command(@"\[([0-9]+?)->([0-9]+?)\]")]
    private static long Replace(long input, long a, long b) =>
        long.Parse(input.ToString().Replace(a.ToString(), b.ToString()));

    [Command(@"\[oct\]")]
    private static long Oct(long input) => long.Parse(Convert.ToString(input, 8));

    [Command(@"\[bksp\]")]
    private static long Bksp(long input) =>
        input < 10
            ? 0
            : long.Parse(input.ToString().SkipLast(1).ToArray());

    private const string Input = "[7] [*5] [1->9] [/3] [oct] [0->5] [9] [*9] [bksp]";
}