namespace AdventOfCode.Loader;

public static class CodeHelperExtensions
{
    public static string ToUsingBlock(this IEnumerable<string> namespaces)
    {
        return string.Join("\n", namespaces.Select(ns => $"using {ns};"));
    }
}