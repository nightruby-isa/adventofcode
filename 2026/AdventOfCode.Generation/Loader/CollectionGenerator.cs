using System.Collections.Immutable;
using System.Text;
using Microsoft.CodeAnalysis;
using Microsoft.CodeAnalysis.CSharp;
using Microsoft.CodeAnalysis.CSharp.Syntax;
using Microsoft.CodeAnalysis.Text;

namespace AdventOfCode.Loader;

[Generator(LanguageNames.CSharp)]
public class CollectionGenerator : IIncrementalGenerator
{
    public void Initialize(IncrementalGeneratorInitializationContext context)
    {
        context.RegisterPostInitializationOutput(ctx =>
        {
            ctx.AddSource(
                $"{AdventOfCodeHelper.ChallengeTypeName}.g.cs",
                SourceText.From(AdventOfCodeHelper.ChallengeType, Encoding.UTF8));

            ctx.AddSource(
                $"{AdventOfCodeHelper.AttributeName}.g.cs",
                SourceText.From(AdventOfCodeHelper.Attribute, Encoding.UTF8));
        });

        IncrementalValueProvider<ImmutableArray<GenerationData?>> entryMethodsToGenerate = context.SyntaxProvider.ForAttributeWithMetadataName(
                fullyQualifiedMetadataName: AdventOfCodeHelper.AttributeNameFullyQualified,
                predicate: IsSyntaxTargetForGeneration,
                transform: GetSemanticTargetForGeneration)
            .Where(static m => m is not null)
            .Collect();
        
        context.RegisterSourceOutput(entryMethodsToGenerate, ExecuteEntryMethods);
    }

    private static void ExecuteEntryMethods(SourceProductionContext spc, ImmutableArray<GenerationData?> generationDatas)
    {
        var source = AdventOfCodeHelper.TaskLoaderClass(
            taskMethodEntries: generationDatas.Select(gd => gd.IsAsync
                ? AdventOfCodeHelper.TaskMethodAsyncEntry(
                    dayCode: gd.AttributeData.ConstructorArguments[0].ToCSharpString(),
                    challengeTypeCode: gd.AttributeData.ConstructorArguments[1].ToCSharpString(),
                    fullyQualifiedClassName: gd.FullyQualifiedTypeName,
                    methodName: gd.MethodName)
                : AdventOfCodeHelper.TaskMethodEntry(
                    dayCode: gd.AttributeData.ConstructorArguments[0].ToCSharpString(),
                    challengeTypeCode: gd.AttributeData.ConstructorArguments[1].ToCSharpString(),
                    fullyQualifiedClassName: gd.FullyQualifiedTypeName,
                    methodName: gd.MethodName)));
        
        spc.AddSource($"{AdventOfCodeHelper.TaskLoaderName}.g.cs", SourceText.From(source, Encoding.UTF8));
    }

    private static bool IsSyntaxTargetForGeneration(SyntaxNode node, CancellationToken ct) =>
        node is MethodDeclarationSyntax { AttributeLists.Count: > 0 };

    private GenerationData? GetSemanticTargetForGeneration(GeneratorAttributeSyntaxContext ctx, CancellationToken ct)
    {
        if (ctx.TargetSymbol is not IMethodSymbol methodSymbol)
        {
            return null;
        }

        return new GenerationData(
            FullyQualifiedTypeName: methodSymbol.ContainingType.ToDisplayString(SymbolDisplayFormat.FullyQualifiedFormat),
            MethodName: methodSymbol.Name,
            IsAsync: !methodSymbol.ReturnsVoid,
            AttributeData: ctx.Attributes.First());
    }

    private record GenerationData(
        string FullyQualifiedTypeName,
        string MethodName,
        bool IsAsync,
        AttributeData AttributeData);
}