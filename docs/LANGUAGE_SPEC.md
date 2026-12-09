# CyberLang Language Specification (Draft 0.2)

Status: design baseline. This document defines the intended language; it is not a claim that every feature is implemented yet.

## Identity

- Language: CyberLang
- Source extension: `.cyl`
- Native compiler: `cyc`
- Package manager: `cypm`
- Formatter: `cyfmt`
- Language server: `cyls`
- Debugger: `cydbg`

CyberLang is a general-purpose, statically typed, compiled language. Console-development functionality belongs in optional libraries and SDK packages, not in the language grammar.

## Design principles

1. Native toolchain: the compiler and runtime are implemented in C++ and do not require Python to build or run CyberLang programs.
2. Windows 7 baseline: keep the first toolchain compatible with Windows 7 SP1 and avoid mandatory modern OS APIs.
3. Static types with inference: declarations may infer a type, while public APIs can declare types explicitly.
4. Predictable memory: ownership and borrowing rules are explicit; no hidden garbage collector is required in the first runtime.
5. Portable projects: deterministic builds, lockfiles, clear diagnostics, and no mandatory network access.
6. Safe-by-default libraries: filesystem and network APIs expose explicit permissions and bounded operations.

## Draft syntax

```cyl
module hello

use std.io

fn main() -> Int {
    let product = "CyberLang"
    var build: Int = 2

    print("Hello from " + product)
    build = build + 1

    if build >= 3 {
        print("Native toolchain track")
    }

    return 0
}
```

## Core language surface

The planned language includes:

- Values: Int, Float, Bool, String, Byte, arrays, tuples, structs, enums and optional values.
- Bindings: immutable `let` and mutable `var`.
- Functions: typed parameters, return types, default arguments and overload rules.
- Control flow: if/else, while, for/in, break, continue and match.
- Types: structs, enums, interfaces/traits and generic types.
- Modules: explicit imports, visibility and package boundaries.
- Errors: typed results and structured error propagation; exceptions are not implicit control flow.
- Tooling: formatter, diagnostics, documentation generation, test runner and debugger.

## Build and execution model

The first production path is:

`source (.cyl) -> lexer -> parser -> typed AST -> bytecode -> CyberVM`

A stable bytecode format allows the runtime to remain small and portable. A native machine-code backend can be added later without changing the source language. The compiler itself is a native executable; Python is not part of the toolchain.

## AI assistance

Two optional providers are planned:

- Local provider: connects to a locally installed model service when available. It must remain optional because local model performance depends on hardware and model size.
- Remote provider: connects to a user-configured compatible AI endpoint. API keys are stored locally and must never be committed to source control.

AI suggestions are advisory. The compiler remains the authority for parsing, types, diagnostics and builds. No provider is required to compile code.

## PS5 development SDK boundary

Optional packages may provide documented file-format inspection, project scaffolding, local-network transfer, checksums, logs and authorized development workflows. Packages must not bypass console security, licensing, access controls or platform protections. The core language remains independent of any console SDK.

## Compatibility policy

The first supported desktop target is Windows 7 SP1 x86/x64 where the selected compiler toolchain permits it. Modern Windows support is also required. Linux and macOS are future targets, not a promise for the first release.

## Versioning

The language specification and compiler are versioned separately. Syntax changes before 1.0 may be breaking and must be documented. After 1.0, compatibility rules apply.
