# CyberLang Architecture

Status: initial engineering architecture for the native toolchain.

## Repository layout target

```text
Cyber_Lang/
  compiler/          C++ compiler front end and bytecode emitter
  runtime/           CyberVM and standard runtime
  tools/
    cyc/             compiler command-line program
    cypm/            package manager
    cyfmt/           formatter
    cyls/            language server
    cydbg/            debugger
  std/
    core/             core types and utilities
    io/               console and file I/O
    net/              explicitly authorized networking
    archive/          archive metadata and integrity helpers
  sdk/
    ps5/              optional, documented development helpers
  vscode/
    cyberlang/        VS Code extension (grammar, snippets, LSP client)
  examples/
  tests/
  docs/
```

The existing `cyberlang/` Python package is a historical prototype. It is not the implementation target for the native language and will be retired or moved to `legacy/` after the native track is established.

## Compiler pipeline

1. Source manager: UTF-8 input, file identities and source spans.
2. Lexer: tokens with exact line/column ranges and useful lexical diagnostics.
3. Parser: recursive-descent declarations/statements plus Pratt expression parsing.
4. AST: typed node model with no runtime behavior embedded in parser nodes.
5. Name resolution: scopes, imports, visibility and duplicate-name diagnostics.
6. Type checker: static type inference, conversions, generics and trait constraints.
7. Lowering: typed AST to a compact intermediate representation.
8. Bytecode emitter: versioned, validated bytecode.
9. CyberVM: bounded stack, call frames, runtime checks and deterministic errors.

## Toolchain contracts

- `cyc check file.cyl`: parse and type-check without running.
- `cyc build file.cyl`: produce a bytecode artifact.
- `cyc run file.cyl`: compile and execute.
- `cyc test`: discover and run project tests.
- `cypm add package`: add a dependency and update the lockfile.
- `cyfmt`: format source files.
- `cyls`: Language Server Protocol process used by the editor.
- `cydbg`: debugger front end for breakpoints, stepping and variable inspection.

## Windows 7 constraints

The baseline implementation uses portable C++ and a conservative compiler/runtime combination. Avoid requiring Windows APIs newer than Windows 7. Build scripts must clearly distinguish x86 and x64. The exact compiler distribution and runtime linkage will be pinned and tested before publishing binary installers.

## AI architecture

The editor extension talks to a local language server. AI is a separate optional service behind a provider interface. The local provider and remote provider share a request/response contract, but neither participates in compilation. Secrets are read from local configuration/environment variables and are excluded from project files.

## Quality gates

Every compiler milestone must include:
- unit tests for lexer/parser/type checker/runtime behavior;
- positive and negative source fixtures;
- a Windows 7 build test where possible;
- a modern Windows build test;
- a documented command-line example;
- no claim of support for a feature until its test passes.
