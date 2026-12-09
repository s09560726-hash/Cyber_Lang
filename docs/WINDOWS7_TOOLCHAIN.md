# Windows 7 Toolchain Policy

CyberLang's first desktop target includes Windows 7 SP1. This is a compatibility constraint, not a promise that every current development tool runs on Windows 7.

## Principles

- The compiler/runtime must be native and must not require Python.
- Keep the runtime dependency footprint small.
- Pin compiler versions instead of relying on whichever compiler happens to be installed.
- Build x86 and x64 separately and label them clearly.
- Prefer static runtime linkage when licensing and toolchain behavior permit it.
- Do not require a recent VS Code release on Windows 7. The extension must use APIs supported by the last VS Code generation compatible with Windows 7, and its minimum version will be documented after testing.

## Toolchain selection

The project will evaluate a conservative MinGW-w64/GCC toolchain and a compatible MSVC toolset. A toolchain is accepted only after producing and running a small native test executable on Windows 7 SP1. Compiler version, target architecture, runtime DLL requirements and download source must be recorded.

## User-facing install experience

The intended installer will:
1. detect Windows version and architecture;
2. install or verify the CyberLang compiler/runtime;
3. install the VS Code extension when a compatible VS Code installation is found;
4. add the toolchain to PATH only with user consent;
5. run `cyc --version` and a bundled smoke test.

No installer or setup script should silently change system security settings.
