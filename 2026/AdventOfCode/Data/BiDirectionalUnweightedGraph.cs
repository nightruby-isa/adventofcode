using AdventOfCode.Helper;

namespace AdventOfCode.Data;

public class BiDirectionalUnweightedGraph<T> where T : IEquatable<T>
{
    private IDictionary<T, Node<T>> _nodeByValue = new Dictionary<T, Node<T>>();
    private ISet<Node<T>> _nodes = new HashSet<Node<T>>();
    private ISet<Edge<T>> _edges = new HashSet<Edge<T>>();

    public int Degree { get; private set; } = 0;
    
    public Dictionary<T, (int x, int y)> EmbedGraph()
    {
        if (Degree > 4) throw new InvalidOperationException($"Graph with degree {Degree} cannot be embedded.");

        var coordinatesByValue = new Dictionary<T, (int x, int y)>();

        var startCorner = _nodes.First(n => n.Degree == 2);
        coordinatesByValue.Add(startCorner.Value, (0,0));
        var startSides = startCorner.Edges.ToList();
        coordinatesByValue.Add(startSides[0].Value, (0,1));
        coordinatesByValue.Add(startSides[1].Value, (1,0));
        var queue = new Queue<Node<T>>(startSides);

        while (queue.Any())
        {
            var node = queue.Dequeue();
            var coords = coordinatesByValue[node.Value];

            foreach (var neighbor in node.Edges)
            {
                if (coordinatesByValue.ContainsKey(neighbor.Value)) continue;
                
                var next = neighbor.Edges
                    .Where(e => coordinatesByValue.ContainsKey(e.Value))
                    .Select(e => coordinatesByValue[e.Value])
                    .ToList();

                if (next.Any(n => n.y > coords.y))
                {
                    coordinatesByValue.Add(neighbor.Value, (coords.x, coords.y + 1));
                }
                else
                {
                    if (coords.x == 0 && next.Count == 1 && next[0].y == coords.y)
                    {
                        coordinatesByValue.Add(neighbor.Value, (coords.x, coords.y + 1));
                    }
                    else
                    {
                        coordinatesByValue.Add(neighbor.Value, (coords.x + 1, coords.y));
                    }
                }

                queue.Enqueue(neighbor);
            }
        }

        return coordinatesByValue;
    }

    public void AddEdge(T from, T to)
    {
        var fromNode = GetOrCreate(from);
        var toNode = GetOrCreate(to);

        _edges.Add(new Edge<T>(fromNode, toNode));
        fromNode.AddEdge(toNode);
        if (fromNode.Degree > Degree) Degree = fromNode.Degree;
        toNode.AddEdge(fromNode);
        if (toNode.Degree > Degree) Degree = toNode.Degree;
    }

    public T FirstCenterFloydWarshall()
    {
        var wfiMins = FloydWarshallMatrix();

        return _nodes
            .Select(from => (
                Node: from,
                MaxDist: _nodes.Select(to => wfiMins[from.Id, to.Id]).Max()))
            .MinBy(t => t.MaxDist)
            .Node.Value;
    }

    private long[,] FloydWarshallMatrix()
    {
        var row = Enumerable.Repeat(long.MaxValue, _nodes.Count).ToArray();
        var dist = Enumerable.Repeat(row, _nodes.Count).ToMatrix();

        foreach (var edge in _edges)
        {
            dist[edge.From.Id, edge.To.Id] = 1;
            dist[edge.To.Id, edge.From.Id] = 1; //create both since we are bidirectional
        }

        foreach (var node in _nodes)
        {
            dist[node.Id, node.Id] = 0;
        }

        for (var k = 0; k < _nodes.Count; k++)
        {
            for (var i = 0; i < _nodes.Count; i++)
            {
                // sum i,j and j,i to save on loops since both are the same in an unweighted bidirectional graph
                for (var j = 0; j < i; j++)
                {
                    if (dist[i, k] == long.MaxValue || dist[k, j] == long.MaxValue)
                        continue;

                    if (dist[i, j] > dist[i, k] + dist[k, j])
                    {
                        dist[i, j] = dist[i, k] + dist[k, j];
                        dist[j, i] = dist[i, j];
                    }
                }
            }
        }
        
        return dist;
    }

    private Node<T> GetOrCreate(T value)
    {
        if (_nodeByValue.TryGetValue(value, out var node) is false)
        {
            node = new Node<T>(value, _nodes.Count);
            _nodeByValue.Add(value, node);
            _nodes.Add(node);
        }

        return node;
    }

    public class Edge<T>(Node<T> from, Node<T> to)
        : IEquatable<Edge<T>>
        where T : IEquatable<T>
    {
        public Node<T> From { get; } = from;
        public Node<T> To { get; } = to;
        
        private bool HasNode(Node<T> node) => From.Equals(node) || To.Equals(node);

        public bool Equals(Edge<T>? other)
        {
            if (other is null) return false;
            if (ReferenceEquals(this, other)) return true;
            return other.HasNode(From) && other.HasNode(To);
        }

        public override bool Equals(object? obj)
        {
            if (obj is null) return false;
            if (ReferenceEquals(this, obj)) return true;
            if (obj.GetType() != GetType()) return false;
            return Equals((Edge<T>)obj);
        }

        public override int GetHashCode() => HashCode.Combine(From, To);
    }
    
    public class Node<T>(T value, long id)
        : IEquatable<T>, IEquatable<Node<T>>
        where T : IEquatable<T>
    {
        public long Id { get; } = id;
        public T Value { get; } = value;

        public int Degree => _edges.Count;
        
        private ISet<Node<T>> _edges = new HashSet<Node<T>>();
        public IReadOnlySet<Node<T>> Edges => _edges.AsReadOnly();

        public void AddEdge(Node<T> to)
        {
            _edges.Add(to);
        }

        public bool Equals(Node<T>? other)
        {
            if (other is null) return false;
            if (ReferenceEquals(this, other)) return true;
            return other.Equals(Value);
        }

        public bool Equals(T? other) => Value.Equals(other);

        public override bool Equals(object? obj)
        {
            if (obj is null) return false;
            if (ReferenceEquals(this, obj)) return true;
            if (obj.GetType() != GetType()) return false;
            return Equals((Node<T>)obj);
        }

        public override int GetHashCode() => Value.GetHashCode();
    }
}