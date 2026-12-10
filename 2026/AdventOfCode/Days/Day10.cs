using System.Collections;
using System.Collections.Concurrent;
using System.Collections.Frozen;
using System.Runtime.InteropServices;
using AdventOfCode.Data;
using AdventOfCode.Helper;
using AdventOfCode.Loader;

namespace AdventOfCode.Days;

public static class Day10
{
    [AdventOfCodeTask(day: 10, challengeType: ChallengeType.First)]
    public static void Run01()
    {
        var mulLength = Input.Split("\n\n")
            .Select(ConvertToMap)
            .Select(r => r.RobotPositions.Sum(p => CalculateShelterDistance(r.Map, p)))
            .Aggregate(1L, (a, b) => a * b);
        
        Console.WriteLine($"Part 1: {mulLength}");
    }
    
    [AdventOfCodeTask(day: 10, challengeType: ChallengeType.Second)]
    public static void Run02()
    {
        var mulLength = Input.Split("\n\n").Select(ConvertToMap)
            .Select(r => CalculateBroadcastShelterDistance(r.Map, r.RobotPositions))
            .Aggregate(1L, (a, b) => a * b);;
        
        Console.WriteLine($"Part 2: {mulLength}");
    }

    private static Region ConvertToMap(string regionDefinition)
    {
        var robotPosition = new List<Vector>();
        
        var map = regionDefinition.Split('\n').Select(r => r.ToCharArray()).ToMatrix((t, r, c) =>
        {
            if (t == '@')
            {
                robotPosition.Add(new Vector(c, r));
                return Tile.Path;
            }
            
            return t switch
            {
                '#' => Tile.Crystal,
                '.' => Tile.Path,
                'S' => Tile.Shelter,
                _ => Tile.Unknown
            };
        });
        
        
        return new Region(map, robotPosition);
    }

    private static long CalculateShelterDistance(Tile[,] map, Vector startPosition)
    {
        var distance = 0L;
        var visited = new HashSet<Vector>();
        visited.Add(startPosition);

        List<Vector> currentPositions = [startPosition];

        while (distance < long.MaxValue)
        {
            distance++;

            var nextPositions = new List<Vector>();
            foreach (var position in currentPositions)
            {
                foreach (var dir in Directions)
                {
                    var next = position + dir;
                    if (visited.Contains(next)) continue;
                    
                    var tile = map[next.Y, next.X];
                    switch (tile)
                    {
                        case Tile.Shelter: return distance;
                        case Tile.Path:
                            nextPositions.Add(next);
                            visited.Add(next);
                            break;
                    }
                }
            }

            currentPositions = nextPositions;
        }

        return distance;
    }
    
    private static long CalculateBroadcastShelterDistance(Tile[,] map, IReadOnlyList<Vector> startPositions)
    {
        var distance = 0L;
        var startMove = new Move(startPositions.ToArray());
        var checkedRobotPositions = new HashSet<Move>();
        checkedRobotPositions.Add(startMove);

        List<Move> lastMoves = [startMove];

        while (distance < long.MaxValue)
        {
            distance++;

            var currentMoveLists = new ConcurrentBag<List<Move>>();
            var result = new ConcurrentBag<long>();

            var currentDistance = distance;
            Parallel.ForEach(
                source: lastMoves,
                localInit: () => new List<Move>(128),
                body: (lastMove, state, localCurrentMoves) =>
                {
                    foreach (var dir in Directions)
                    {
                        var sheltered = true;
                        var blocked = true;
                        var nextPositions = new Vector[lastMove.RobotPositions.Length];
                        for (var i = 0; i < lastMove.RobotPositions.Length; i++)
                        {
                            if (state.ShouldExitCurrentIteration) return localCurrentMoves;
                            var next = lastMove.RobotPositions[i] + dir;

                            var tile = map[next.Y, next.X];
                            switch (tile)
                            {
                                case Tile.Shelter:
                                    blocked = false;
                                    nextPositions[i] = next;
                                    break;
                                case Tile.Path:
                                    sheltered = false;
                                    blocked = false;
                                    nextPositions[i] = next;
                                    break;
                                case Tile.Crystal:
                                    // check for sheltered and position shelter to not have a robot accidentally set another to sheltered
                                    sheltered = sheltered && map[lastMove.RobotPositions[i].Y, lastMove.RobotPositions[i].X] == Tile.Shelter;
                                    nextPositions[i] = lastMove.RobotPositions[i];
                                    break;
                            }
                        }

                        if (sheltered)
                        {
                            result.Add(currentDistance);
                            state.Stop();
                            return localCurrentMoves;
                        }
                        if (blocked) continue;

                        var newMove = new Move(nextPositions);
                        if (checkedRobotPositions.Contains(newMove)) continue;
                        localCurrentMoves.Add(newMove);
                    }
                    return localCurrentMoves;
                },
                localFinally: currentMoveLists.Add);

            if (!result.IsEmpty)
            {
                return result.First();
            }

            lastMoves.Capacity = currentMoveLists.Count * 500_000;
            lastMoves.Clear();
            foreach (var list in currentMoveLists)
            {
                var neededCapacity = lastMoves.Count + list.Count;
                if (lastMoves.Capacity < neededCapacity)
                {
                    list.Capacity = neededCapacity;
                }

                foreach (var move in CollectionsMarshal.AsSpan(list))
                {
                    if (checkedRobotPositions.Add(move))
                    {
                        lastMoves.Add(move);
                    }
                }
            }
        }

        return distance;
    }

    private static readonly FrozenSet<Vector> Directions = [
        new (0, -1),
        new (1, 0),
        new (0, 1),
        new (-1, 0)
    ];

    private enum Tile
    {
        Unknown,
        Path,
        Crystal,
        Shelter
    }

    private record struct Move(Vector[] RobotPositions)
    {
        public bool Equals(Move other)
        {
            return RobotPositions.AsSpan().SequenceEqual(other.RobotPositions);
        }

        private int? _hashCode;
        public override int GetHashCode()
        {
            if (_hashCode.HasValue)
            {
                return _hashCode.Value;
            }
            var hash = new HashCode();
            hash.AddBytes(MemoryMarshal.AsBytes(RobotPositions.AsSpan()));
            _hashCode = hash.ToHashCode();
            return _hashCode.Value;
        }
    }

    private record Region(Tile[,] Map, IReadOnlyList<Vector> RobotPositions);

    private const string Input = "#################################\n#@..#...#@#.....#@..#...#@..#...#\n#.###.#.#.###.###.###.#.#.###.#.#\n#.#...#.#...#...#.....#.#.....#.#\n#.#.###.###.###.#.#####.#.#####.#\n#.#.#...#...#...#.#.....#.#...#.#\n#.#.#.###.###.#.#.#######.#.#.#.#\n#...#..S#.....#S#......S#...#.#S#\n#################################\n\n#########################################################################\n#@....#@....#@....#@....#@....#@....#@....#@....#@....#@..#.#@....#@#...#\n#####.#.#####.#.###.###.#####.#.#.###.###.#####.#####.#.#.#.#.###.#.#.#.#\n#...#.#.#...#.#...#...#.#.....#.#...#...#.#...#.#.#...#.#.#.#...#.#.#.#.#\n###.#.#.###.#.###.#.#.###.###.#####.#.#.#.#.###.#.#.#.#.#.#.#.###.#.###.#\n#....S#....S#...#S#.#..S#...#S#....S#.#.#S#....S#...#S#.#..S#.#..S#....S#\n#########################################################################\n\n#########################################\n#@......#@......#@......#@......#@......#\n#.###.#.#.#.#######.#.###.#.#####.#######\n#.#.#.#.#.#.....#.#.#...#.#.....#...#...#\n#.#.#.###.###.#.#.#####.#.#########.###.#\n#.#.#...#.#.#.#.#.....#.#.#.....#.....#.#\n#.#.###.#.#.###.#####.#.#.#.###.#.#####.#\n#.#....S#.#....S#......S#...#..S#......S#\n#########################################\n\n#################################################\n#@..#...#.....#.#@......#.......#@..#.........#.#\n#.###.#.#.###.#.###.###.#######.###.#.#####.###.#\n#.....#.#...#.#.#...#...........#...#...#...#...#\n#.#####.#.###.#.#.#############.#.#####.#.###.###\n#.#...#...#...#.#.#...#.......#.#.#.....#...#...#\n#.#.#######.###.#.#.###.#####.#.#.#.#######.###.#\n#.#.....#...#...#.#...#.#...#.#.#.#.......#.....#\n#.#####.#.#####.#.###.#.#.###.#.#.#######.#######\n#.....#.#.....#.#...#...#.....#.#.......#.#.....#\n#####.#.#######.#.#######.#####.#.#####.#.#.###.#\n#.#...#...#.....#.......#...#...#...#.#.#.#...#.#\n#.#.###.#.#####.#.#.###.###.#.###.#.#.#.#.#####.#\n#.#.#...#.......#.#...#.#...#...#.#.#...#.......#\n#.#.###.#######.#.###.###.#####.#.#.###########.#\n#.......#......S#...#.....#....S#.#............S#\n#################################################\n\n#################################################################################################\n#@..........#...........#...................#...#@#...#.................#.........#.......#.....#\n#########.#.#########.#.#.###########.#######.#.#.#.#.#.#.#############.#.#######.#####.#.#####.#\n#...#.....#.#...#.....#.#.#...#...#.#.........#.#...#...#.....#.......#.#.#.....#.......#.....#.#\n#.#.#.#####.#.#.#.#####.#.#.#.#.#.#.###########.#.###########.#.#####.#.#.###.###############.#.#\n#.#...#...#.#.#...#.#...#.#.#...#...#.....#.#...#.#.........#.#.#...#.#.#...#...#.....#.......#.#\n#.#####.###.#.#####.#.###.#.#######.###.#.#.#.###.#######.#.#.#.#.#.###.#.#.#.#.#.#.#.#.#######.#\n#.#.....#...#.#.#.....#.#...#...........#...#...#...#...#.#.#.#...#.....#.#.#.#...#.#.#...#.....#\n#.#.#####.###.#.#.#####.#.#####################.###.#.#.###.#.###.#########.#.#####.#####.#.###.#\n#.#.....#.....#...#.......#.....#.....#...#.....#...#.#...#.#...#.........#.#.#...#.#.....#...#.#\n#.#####.#######.###########.###.#.###.#.#.#.###.#.###.###.#.###.###.#####.#.#.#.#.#.#.#######.#.#\n#.#...#.....#...#.........#...#.#...#...#...#...#.#...#.#...#.#...#.#...#...#.#.#.#...#.......#.#\n#.#.#.#.###.#.#####.#####.###.#.###.#########.###.###.#.###.#.###.###.#.#####.#.###.###.#######.#\n#...#.#.#...#.....#...#.......#.....#.......#...#.....#.....#...#.....#...#...#...#.#...#.....#.#\n#####.###.#.#####.#.#.#########.#####.#####.###.#######.#####.###########.#######.#.#.###.#.###.#\n#...#.#...#...#.#.#.#.....#.....#...#.....#...#.#...#...#.....#...#.......#.......#...#.#.#.....#\n#.###.#.#####.#.#.#######.#.#####.#.#####.###.#.#.#.#.#######.#.#.#.###.###.###########.#.#####.#\n#...#.#.....#...#.....#...#.#...#.#.#.......#.#.#.#...#.......#.#.#...#.#...#.....#.......#...#.#\n#.#.#.#####.###.#####.#.###.#.#.#.#.#.#######.###.#####.#.###.#.#.###.#.#.###.###.#.#######.#.#.#\n#.#.#.#...#.#...#.....#.#...#.#.#.#.#...#...#...#.#...#.#...#.#.#.#...#.#.#.....#.......#...#.#.#\n###.#.#.#.#.###.#.#####.#####.#.#.#.###.#.#.###.#.###.#.###.###.#.#.#####.#############.#.###.#.#\n#...#...#.#...#.#...#.......#.#...#.....#.#.....#...#.....#.....#.#.....#...#.......#...#.#.#.#.#\n#.#######.###.#####.#.#####.#.###########.#####.###.#######.#####.#####.###.#.#####.#####.#.#.#.#\n#.....#.#...#.#...#.#.....#.#.#.....#.....#.#...#.#.#.....#.....#.....#...#.#.#...#.#.....#...#.#\n#.#.#.#.###.#.#.#.#.#######.#.###.###.#####.#.###.#.#.###.#####.#.#####.###.#.#.###.#.#####.###.#\n#.#.#...#...#.#.#...#.....#.......#...#.......#.#.#...#.#...#...#.....#...#...#...#.#.#...#.#...#\n###.#.###.###.#.#####.###.#.#####.#.#######.###.#.#####.###.#.#######.###.#######.#.#.#.#.#.#####\n#...#.#...#...#...#...#.#.#.#...#.#.......#.....#...#.#.....#...#...#.#.....#.....#...#.#...#...#\n#.#.###.###.#.###.#.###.#.###.#.#########.#####.#.#.#.#.#######.#.#.#.#.###.#.###.#####.#####.#.#\n#.#.#.#.#.#.#.....#.#.........#...........#...#.#.#...#.#.......#.#.#.#.#.....#.....#.#.......#.#\n#.###.#.#.#.#######.#######################.#.#.#.###.#.###.#####.###.#.#.#########.#.#########.#\n#...#.#.#.#.......#.......#.......#.#.......#.#.#.#...#...#.......#...#.#.#.#...#...#.#.......#.#\n#.#.#.#.#.#######.#######.#.#####.#.#.#######.#.#.#######.#########.#.#.#.#.#.#.#.###.#.#.#####.#\n#.#.#...#...#...#.......#.......#.#.#...#...#...#.#.....#...#.......#.#.#...#.#.#.#.....#...#...#\n#.#.#####.#.#.#.#######.#########.#.###.###.#####.#.#.#####.#.#######.#.#####.#.#.#########.#.###\n#.#...#...#...#.......#.#.........#...#...#.....#.#.#.....#.#...#...#.#...#...#.#.#.........#...#\n###.#.#########.###.###.#.#########.#.###.#####.#.#.###.###.#.#.#.#.#.###.#.###.#.#.#####.#####.#\n#...#...#.......#...#...#...#...#...#.#...#...#.#...#...#...#.#.#.#.#...#...#...#...#...#.#.....#\n#.#####.#.#######.###.###.#.#.#.#.#.###.###.#.#.#.###.#.#.#####.#.#.#.#######.#.#####.###.#.#####\n#.....#.#.#.........#.#...#...#.#.#...#.#...#...#.#.#.#.#.#...#...#.#.#.....#.#.#...#.....#...#.#\n#.###.#.#.###########.#########.#.###.#.#.#####.#.#.#.#.#.#.#.#####.###.###.#.#.#.#.#.#######.#.#\n#...#.#...#.........#.....#.....#.#...#.#.#.....#...#.#.#...#.#...#...#...#.#.#.#.#.#...#...#.#.#\n###.#.#####.#######.#####.#.#####.#.#.#.#.#.#######.#.#######.#.#.#.#.###.#.#.###.#.###.#.#.#.#.#\n#.#.#.#.....#.....#...#...#.#...#.#.#.#.#.#.#...#.#.#.......#...#.#.#.....#.#.#...#...#...#.#.#.#\n#.#.#.#.#######.#.#.###.###.###.#.#.#.#.#.#.#.#.#.#.#######.#####.#########.#.#.#####.#######.#.#\n#.#.#.#...#.....#.#.....#.....#...#.#.#.#.#.#.#.#.#...#.....#...#...#.......#.#...#.#.#.....#.#.#\n#.#.#.###.#.#####.###########.#.###.###.#.#.#.#.#.###.#.#####.#.###.#.#####.#.###.#.#.#.###.#.#.#\n#...#.......#.................#...#.......#...#S#.....#.......#.......#.....#.......#.....#....S#\n#################################################################################################";
}