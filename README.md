# Basic Luau Declaration Parser
Not a very impressive project/script. This is just a basic CLI tool that allows taking a Luau declaration file and outputting it into JSON. The JSON comes from the Luau Analysis of AST and all of it is built in with Luau.

## Building
Create the VS project within the project directory (Windows):
```
cmake -S . -B build-vs -G "Visual Studio 18 2026" -A x64
```

## Running
Build the `luau-type-def-parser` project. With the binary file output, you can run it in a CLI like:
```
./luau-type-def-parser input.d.luau output.json
```