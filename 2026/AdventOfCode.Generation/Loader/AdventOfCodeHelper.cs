namespace AdventOfCode.Loader;

public static class AdventOfCodeHelper
{
    public const string Namespace = "AdventOfCode.Loader";

    public const string ChallengeTypeName = "ChallengeType";
    public const string ChallengeType =
        $$"""
        namespace {{Namespace}};
        
        public enum {{ChallengeTypeName}}
        {
            First,
            Second
        }
        """;

    public const string AttributeName = "AdventOfCodeTaskAttribute";
    public const string AttributeNameFullyQualified = $"{Namespace}.{AttributeName}";
    public const string Attribute =
        $$"""
        namespace {{Namespace}};
        
        [AttributeUsage(AttributeTargets.Method, AllowMultiple = false)]
        public sealed class {{AttributeName}}(int day, {{ChallengeTypeName}} challengeType) : System.Attribute
        {
            public int Day { get; } = day;
            public {{ChallengeTypeName}} ChallengeType { get; } = challengeType;
        }
        """;
    
    public const string TaskLoaderName = "AdventOfCodeTaskLoader";
    public static string TaskLoaderClass(IEnumerable<string> taskMethodEntries) =>
        $$"""
        using System;
        using System.Collections.Generic;

        namespace {{Namespace}};

        public static class {{TaskLoaderName}} {
            private static readonly IDictionary<(int, {{ChallengeTypeName}}), Func<Task>> TaskMethods = new Dictionary<(int, ChallengeType), Func<Task>>() {
                {{string.Join(",\n        ", taskMethodEntries)}}
            };
            
            public static async Task ExecuteAsync(int day, {{ChallengeTypeName}} challengeType) {
                if (!TaskMethods.TryGetValue((day, challengeType), out var taskMethod)) {
                    throw new InvalidOperationException($"Given Day {day} with ChallengeType {challengeType} is not registered with {{AttributeName}}.");
                }
                
                await taskMethod();
            }
        }
        """;

    public static string TaskMethodEntry(string dayCode, string challengeTypeCode, string fullyQualifiedClassName, string methodName) =>
        $$"""
        {({{dayCode}}, {{challengeTypeCode}}), () => {{{fullyQualifiedClassName}}.{{methodName}}(); return Task.CompletedTask;} }
        """;

    public static string TaskMethodAsyncEntry(string dayCode, string challengeTypeCode, string fullyQualifiedClassName, string methodName) =>
        $$"""
          {({{dayCode}}, {{challengeTypeCode}}), {{fullyQualifiedClassName}}.{{methodName}}}
          """;
}