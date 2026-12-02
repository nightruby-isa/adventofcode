using System.Text;
using AdventOfCode.Loader;

namespace AdventOfCode.Days;

public static class Day02
{
    private const string Waypoints = "roygbv";
    
    [AdventOfCodeTask(day: 2, challengeType: ChallengeType.First)]
    public static void Run1()
    {
        var totalDistance = TravelDistance(Input);
        Console.WriteLine($"Part 1: {totalDistance}");
    }

    [AdventOfCodeTask(day: 2, challengeType: ChallengeType.Second)]
    public static void Run2()
    {
        var waypointOrder = Waypoints.First() + new string(Waypoints.Skip(1).Reverse().ToArray());
        
        var countByWaypoint = Input.ToLookup(x => x);

        var sb = new StringBuilder();
        foreach (var waypoint in waypointOrder)
        {
            sb.Append(waypoint, countByWaypoint[waypoint].Count());
        }

        var modifiedProgram = sb.ToString();
        var totalDistance = TravelDistance(modifiedProgram);
        Console.WriteLine($"Part 2: {totalDistance}");
    }

    private static int TravelDistance(string prog)
    {
        var posByWaypoint = Waypoints
            .Select((c, i) => (c, i))
            .ToDictionary(g => g.c, g => g.i);

        var totalDistance = 0;
        
        var curPos = 0;
        foreach (var nw in prog)
        {
            var nextPos = posByWaypoint[nw];
            var distance = Mod(nextPos - curPos, Waypoints.Length);
            curPos = nextPos;
            totalDistance += distance == 0 ? Waypoints.Length : distance;
        }

        return totalDistance;
    }

    private static int Mod(int x, int m)
    {
        return (x % m + m) % m;
    }

    private const string Input = "gogggvgoygogooooygggvyvrovogrovgyooyyrgggovogvogroryvorrgorrovvogvgogvroygoygvvovvgvroygoyrgvovvgoovyyrrroyvovvogrgvoorgggoovoyvvoogggrvroogyryygyyrogroorgogrgvyrvooyvvoggvgoygroogrovrgygggoygovgvvyrvvvovovorgggooorgvvgrrgyvgyoyogvgoyyovgoyrvvogvyvovoovoogrvggoggoooyoorgorrgrrvyrvyyggorggoogyrgyoovrgrgogorgyoovvrrovooorrovvorrryrvvorryrvgggvogrorrvoroggovvggoovovgoygvgrvgooorvvooooyyoogvroyrgorggrggogyygogggggyrogygrvgrooovoooorvoyrovvgygororvvvvrovroygyogryoogyyogogvygyororrgvgrggorgggvvvogrygrroyvoorovrovvgorgvygrvvovoyvovggyovoygggovrooygggovggogvrgvgrooogooooyoovrrgggggoogvyorvorvgggggyroryogrrgryoyvrgvgorgogoogovyvvyggvgrgroyrvgggogovvvovgrvvgooogggyvrggyrovvggrvvgggrrrvgvgoorvgogvryrvorvrvgoyoogoovgvgyygggyvgvyggoogrvoogovoyryvvvvgvrogovyovorrorgggyvvvvvgyvgvrgyvggvyggrogogrogoyrogoogoyoyovygoggvrgogovoggyyrgogggrggvoorvyooogyorooggrvyyogryggogrovvgvyvgyooovggrgyrrgovvgyroovyovggvyygggrgvrrggvvyggvvoovvvrovyvvgvovogrgvgvogoyrvovvogovgyvroorvgyovoyvgoooorgogrooyg";
}