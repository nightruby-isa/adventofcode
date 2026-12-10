namespace AdventOfCode.Data;

public readonly record struct Vector(int X, int Y)
{
    public bool Equals(Vector other)
    {
        return X == other.X && Y == other.Y;
    }

    public override int GetHashCode()
    {
        return HashCode.Combine(X, Y);
    }

    public override string ToString()
    {
        return $"{X},{Y}";
    }

    public static Vector operator -(Vector a) => new (-a.X, -a.Y);
    public static Vector operator -(Vector a, Vector b) => new(a.X - b.X, a.Y - b.Y);
    public static Vector operator +(Vector a, Vector b) => new(a.X + b.X, a.Y + b.Y);
    public static Vector operator *(Vector a, int scalar) => new(a.X * scalar, a.Y * scalar);
}