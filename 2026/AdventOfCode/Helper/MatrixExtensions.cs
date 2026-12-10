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
    
    public static char[,] ToMatrix(this IEnumerable<string> data)
    {
        var intData = data.ToArray();
        var matrix = new char[intData.Length, intData[0].Length];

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
    
    public static T[,] ToMatrix<T,V>(this IEnumerable<V[]> data, Func<V, int, int, T> converter)
    {
        var intData = data.ToArray();
        var matrix = new T[intData.Length, intData[0].Length];

        for(var r = 0; r < intData.Length; r++)
        {
            for (var c = 0; c < intData[0].Length; c++)
            {
                matrix[r, c] = converter(intData[r][c], r, c);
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

    extension<TMatix>(TMatix[,] matrix)
    {
        public IEnumerable<TMatix> Row(int i)
        {
            for (var c = 0; c < matrix.GetLength(1); c++)
            {
                yield return matrix[i, c];
            }
        }
        
        public IEnumerable<TRes> Flaten<TRes>(Func<IEnumerable<TMatix>, TRes> selector)
        {
            for (var r = 0; r < matrix.GetLength(0); r++)
            {
                yield return selector(matrix.Row(r));
            }
        }
    }
}