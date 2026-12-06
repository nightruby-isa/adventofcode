namespace AdventOfCode.Helper;

public static class MatrixExtensions
{
    public static T[,] ToMatrix<T>(this IEnumerable<T[]> data)
    {
        var intData = data.ToArray();
        var matrix = new T[intData.Length, intData[0].Length];

        for(var x = 0; x < intData.Length; x++)
        {
            for (var y = 0; y < intData[0].Length; y++)
            {
                matrix[x, y] = intData[x][y];
            }
        }

        return matrix;
    }
    
    public static T[,] ToMatrix<T,V>(this IEnumerable<V[]> data, Func<V, T> converter)
    {
        var intData = data.ToArray();
        var matrix = new T[intData.Length, intData[0].Length];

        for(var x = 0; x < intData.Length; x++)
        {
            for (var y = 0; y < intData[0].Length; y++)
            {
                matrix[x, y] = converter(intData[x][y]);
            }
        }

        return matrix;
    }
    
    public static IEnumerable<(int Row, int Col, T Value)> WithIndices<T>(this T[,] array)
    {
        for (int r = 0; r < array.GetLength(0); r++)
        {
            for (int c = 0; c < array.GetLength(1); c++)
            {
                yield return (r, c, array[r, c]);
            }
        }
    }
}