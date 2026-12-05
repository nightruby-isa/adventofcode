namespace AdventOfCode.Command;

internal static class CommandHelper
{
    internal const string Namespace = "AdventOfCode.Command";

    internal const string ContainingAttributeName = "CommandContainingAttribute";
    internal const string ContainingAttributeNameFullyQualified = $"{Namespace}.{ContainingAttributeName}";
    internal const string ContainingAttribute =
        $$"""
          namespace {{Namespace}};

          [AttributeUsage(AttributeTargets.Class, AllowMultiple = false)]
          public sealed class {{ContainingAttributeName}}(Type processType, string commandField) : System.Attribute
          {
              public Type ProcessType { get; } = processType;
              public string CommandField { get; } = commandField;
          }
          """;
    
    internal const string CommandAttributeName = "CommandAttribute";
    internal const string CommandAttributeNameFullyQualified = $"{Namespace}.{CommandAttributeName}";
    internal const string CommandAttribute =
        $$"""
          using System.Diagnostics.CodeAnalysis;

          namespace {{Namespace}};

          [AttributeUsage(AttributeTargets.Method, AllowMultiple = false)]
          public sealed class {{CommandAttributeName}}([StringSyntax(StringSyntaxAttribute.Regex)]string command) : System.Attribute
          {
              public string CommandRegex { get; } = command;
          }
          """;

    internal static string ClassExtension(
        string className,
        string @namespace,
        string type,
        IEnumerable<string> commandFunctions) =>
        $$"""
          namespace {{@namespace}};

          public static partial class {{className}} {
              private static IList<Func<{{type}}, {{type}}>> Commands = [
                  {{string.Join(",\n        ", commandFunctions)}}
              ];
          }
          """;

    internal static string ClassExtensionCommandFunction(string functionName, IEnumerable<string> parameters) =>
        $$"""
          (i) => {{functionName}}({{string.Join(", ", parameters.Prepend("i"))}})
          """;
}