namespace AdventOfCode.Helper;

public static class StringExtensions
{
    public static int IndexOf(this string s, Predicate<char> predicate, int startIndex = 0)
    {
        for (int i = startIndex; i < s.Length; i++)
        {
            if (predicate(s[i]))
            {
                return i;
            }
        }

        return -1;
    }
}