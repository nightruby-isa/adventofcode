using System.Text;
using System.Text.RegularExpressions;
using AdventOfCode.Data;
using AdventOfCode.Loader;

namespace AdventOfCode.Days;

public static partial class Day08
{
    [AdventOfCodeTask(day: 8, challengeType: ChallengeType.First)]
    public static void Run01()
    {
        var password = GetPassword(
            seed: GetGroupValue(SeedRegex, Input),
            start: int.Parse(GetGroupValue(StartRegex, Input)),
            length: int.Parse(GetGroupValue(LengthRegex, Input)));
        Console.WriteLine($"Part 1: {password}");
    }
    
    [AdventOfCodeTask(day: 8, challengeType: ChallengeType.Second)]
    public static void Run02()
    {
        var password = GetPassword(
            seed: GetGroupValue(SeedRegex, Input),
            start: 100000000000000 + long.Parse(GetGroupValue(StartRegex, Input)),
            length: int.Parse(GetGroupValue(LengthRegex, Input)));
        Console.WriteLine($"Part 2: {password}");
    }

    private static string GetPassword(string seed, long start, int length)
    {
        // 1+2+3+4+..+n = n*(n+1)/2 = x => so sqrt(x*2) rounded up should end up bigger than n
        var maxI = (long)Math.Ceiling(Math.Sqrt((start + length) * 2));
        var str = new SparseBigString(maxI, (int)maxI, 30);
        str.Append(seed);
        
        var i = 1;
        while (str.Length < start + length)
        {
            str.Append(str.Substring(i - 1, i).Reverse());
            i++;
        }
        return str.Substring(start-1, length);
    }

    private static string GetGroupValue(Regex regex, string input) => regex.Match(input).Groups[1].Value;

    [GeneratedRegex(@"Seed: (.*)")]
    private static partial Regex SeedRegex { get; }

    [GeneratedRegex(@"Password start: ([0-9]*)")]
    private static partial Regex StartRegex { get; }

    [GeneratedRegex(@"Password length: ([0-9]*)")]
    private static partial Regex LengthRegex { get; }

    private const string Input = "Seed: wsgmctdp\nPassword start: 1568\nPassword length: 16";
}