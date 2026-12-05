using System.Collections.Immutable;
using System.Text;
using System.Text.RegularExpressions;
using Microsoft.CodeAnalysis;
using Microsoft.CodeAnalysis.CSharp;
using Microsoft.CodeAnalysis.CSharp.Syntax;
using Microsoft.CodeAnalysis.Text;

namespace AdventOfCode.Command;


[Generator(LanguageNames.CSharp)]
public class CommandGenerator : IIncrementalGenerator
{
    public void Initialize(IncrementalGeneratorInitializationContext context)
    {
        context.RegisterPostInitializationOutput(ctx =>
        {
            ctx.AddSource(
                $"{CommandHelper.ContainingAttributeName}.g.cs",
                SourceText.From(CommandHelper.ContainingAttribute, Encoding.UTF8));

            ctx.AddSource(
                $"{CommandHelper.CommandAttributeName}.g.cs",
                SourceText.From(CommandHelper.CommandAttribute, Encoding.UTF8));
        });

        IncrementalValuesProvider<GenerationData?> classesToProcess = context.SyntaxProvider.ForAttributeWithMetadataName(
                fullyQualifiedMetadataName: CommandHelper.ContainingAttributeNameFullyQualified,
                predicate: IsSyntaxTargetForGeneration,
                transform: GetSemanticTargetForGeneration)
            .Where(static m => m is not null);
        
        context.RegisterSourceOutput(classesToProcess, ExecuteContainingClass);
    }
    
    private static void ExecuteContainingClass(SourceProductionContext spc, GenerationData? generationData)
    {
        var source = CommandHelper.ClassExtension(
            className: generationData!.ClassName,
            @namespace: generationData.Namespace,
            type: generationData.ProcessingType,
            commandFunctions: generationData.CommandInfos
                .SelectMany(ci => ci.Regex.Matches(generationData.Input).Select(m =>
                    CommandHelper.ClassExtensionCommandFunction(
                        functionName: ci.MethodName,
                        parameters: m.Groups.Values.Skip(1).Select(g => g.Value)))));

        spc.AddSource($"CommandExtension.{generationData.ClassName}.g.cs", SourceText.From(source, Encoding.UTF8));
    }

    private static bool IsSyntaxTargetForGeneration(SyntaxNode node, CancellationToken ct) =>
        node is ClassDeclarationSyntax { AttributeLists.Count: > 0 } @class
        && @class.Modifiers.Any(m => m.IsKind(SyntaxKind.StaticKeyword))
        && @class.Modifiers.Any(m => m.IsKind(SyntaxKind.PartialKeyword));

    private GenerationData? GetSemanticTargetForGeneration(GeneratorAttributeSyntaxContext ctx, CancellationToken ct)
    {
        if (ctx.TargetSymbol is not ITypeSymbol typeSymbol
            || ctx.TargetNode is not ClassDeclarationSyntax classDeclaration)
        {
            return null;
        }
        
        return new GenerationData(
            ClassName: typeSymbol.Name,
            Namespace: typeSymbol.ContainingNamespace.ToDisplayString(),
            ProcessingType: ctx.Attributes.First().ConstructorArguments[0].Value.ToString(),
            CommandInfos: GetCommandInfos(ctx.SemanticModel, classDeclaration),
            Input: GetFieldValueLiteral(classDeclaration, ctx.Attributes.First().ConstructorArguments[1].Value.ToString()));
    }

    private string GetFieldValueLiteral(ClassDeclarationSyntax classDeclarationSyntax, string fieldName)
    {
        var literalExpression = classDeclarationSyntax.Members
            .OfType<FieldDeclarationSyntax>()
            .SelectMany(fd => fd.Declaration.Variables)
            .FirstOrDefault(v => v.Identifier.ValueText == fieldName)
            ?.Initializer
            ?.Value as LiteralExpressionSyntax;

        return literalExpression?.Token.ValueText ?? "";
    }

    private IEnumerable<CommandInfo> GetCommandInfos(SemanticModel sm, ClassDeclarationSyntax classDeclarationSyntax)
    {
        return classDeclarationSyntax.Members
            .OfType<MethodDeclarationSyntax>()
            .SelectMany(md => md.AttributeLists.SelectMany(al => al.Attributes).Select(a => (Method: md, Attr: a)))
            .Where(c => $"{c.Attr.Name}Attribute" == CommandHelper.CommandAttributeName)
            .Select(c => new CommandInfo(
                MethodName: c.Method.Identifier.ValueText,
                Regex: new Regex((c.Attr.ArgumentList!.Arguments[0].Expression as LiteralExpressionSyntax).Token.ValueText, RegexOptions.Compiled)));
    }

    private record GenerationData(
        string ClassName,
        string Namespace,
        string ProcessingType,
        IEnumerable<CommandInfo> CommandInfos,
        string Input);

    private record CommandInfo(
        string MethodName,
        Regex Regex);
}