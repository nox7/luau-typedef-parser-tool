#include <Luau/Ast.h>
#include <Luau/AstJsonEncoder.h>
#include <Luau/Parser.h>
#include <Luau/ParseOptions.h>

#include <iostream>
#include <fstream>

int main(int argc, char* argv[])
{
  if (argc != 3)
  {
    std::cerr << "Usage: luau-type-def-parser <input.d.luau> <output.json>\n";
    return 1;
  }

  const char* inputPath = argv[1];
  const char* outputPath = argv[2];

  std::ifstream inputFile(inputPath, std::ios::binary);
  if (!inputFile)
  {
    std::cerr << "Input file not found: " << inputPath << '\n';
    return 1;
  }

  const std::string sourceCode{
    std::istreambuf_iterator<char>{inputFile},
    std::istreambuf_iterator<char>{},
  };

  Luau::Allocator allocator;
  Luau::AstNameTable names{ allocator };
  Luau::ParseOptions options;

  options.allowDeclarationSyntax = true;
  options.captureComments = true; // maybe?

  const Luau::ParseResult parseResult = Luau::Parser::parse(sourceCode.data(), sourceCode.size(), names, allocator, options);

  // Any parsing errors?
  if (!parseResult.errors.empty())
  {
    for (const Luau::ParseError& parsingError : parseResult.errors)
    {
      const Luau::Position errorBeginningPosition = parsingError.getLocation().begin;
      std::cerr << inputPath << ": Line " << errorBeginningPosition.line + 1 << " : Column " << errorBeginningPosition.column + 1 << ": " << parsingError.getMessage() << '\n';
    }

    return 1;
  }

  std::ofstream outputFile(outputPath, std::ios::binary);
  if (!outputFile)
  {
    std::cerr << "Could not open output file location: " << outputPath << '\n';
    return 1;
  }

  outputFile << Luau::toJson(parseResult.root, parseResult.commentLocations) << '\n';
  outputFile.close();

  if (!outputFile)
  {
    std::cerr << "Could not write to: " << outputPath << '\n';
    return 1;
  }

  return 0;
}