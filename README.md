# CyberLang

**CyberLang** is a general-purpose programming language project targeting a native toolchain, Windows 7 SP1 compatibility, and modern Windows.

> Current status: the repository contains a historical Python 0.1 prototype and the initial native 0.2 design/tooling foundation. The native compiler is not yet a complete programming language implementation.

## Project direction

- Native C++ compiler and runtime; Python is not required to run CyberLang programs.
- Statically typed language with type inference, modules, functions, structs, enums and explicit error handling.
- Bytecode-first execution through a portable CyberVM.
- VS Code language support, formatter, package manager, debugger and language server.
- Optional AI assistance through local and remote providers. AI is not required to compile.
- Optional, separate SDK packages for legitimate PS5 development workflows, file inspection and authorized local transfers.

## Repository

- `docs/LANGUAGE_SPEC.md`: language design baseline.
- `docs/ARCHITECTURE.md`: compiler/runtime/tooling architecture.
- `docs/WINDOWS7_TOOLCHAIN.md`: Windows 7 compatibility policy.
- `native/`: first native C++ lexer/CLI foundation.
- `vscode/cyberlang/`: syntax highlighting and snippets for `.cyl` files.
- `cyberlang/`: historical Python 0.1 prototype; not the native compiler.

## Native lexer preview

The first native milestone can tokenize source code. It does not yet parse or execute the full language.

With a compatible MinGW-w64 C++ compiler installed:

```bat
cd native
build_mingw.bat
cyc.exe --version
cyc.exe lex ..\examples\native_direction.cyl
```

This build script requires `g++` on PATH. The chosen compiler distribution must be tested on Windows 7 SP1 before it can be called officially supported.

## VS Code extension

The initial extension contributes `.cyl` syntax highlighting, bracket handling and snippets. It does not yet include IntelliSense or diagnostics; those will be supplied by the future `cyls` language server.

## Safety and scope

The language is general-purpose. Console-related libraries are limited to documented development, diagnostics, file handling and authorized local networking. CyberLang will not provide functionality to bypass platform security or access controls.

## License

No license has been selected yet. All rights remain with the repository owner until a license is added.
