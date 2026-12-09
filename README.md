# CyberLang

**CyberLang 0.1.0** is the first working interpreter for a small, extensible programming language. The project targets **Python 3.8+**, including Windows 7 systems that have a compatible Python installation.

## Run on Windows

1. Install Python 3.8.7 and make sure `python` works in Command Prompt.
2. Download or clone this repository.
3. Open Command Prompt in the repository folder.
4. Run:

```bat
python -m cyberlang examples\hello.cyl
```

No third-party Python packages are required. You can also run `install.bat` to check the setup.

## First program

Create a file named `hello.cyl`:

```text
let name = "CyberLang"
let count = (4 + 6) * 2
print("Hello " + name)
print(count)
```

Run it with:

```bat
python -m cyberlang hello.cyl
```

## Version 0.1 features

- Variables with `let`
- Numbers, strings and boolean literals
- Arithmetic: `+`, `-`, `*`, `/`, `%`
- Comparisons: `==`, `!=`, `<`, `>`, `<=`, `>=`
- Parentheses and unary plus/minus
- Output with `print(...)` or `show ...`
- Comments beginning with `#`

## Project direction

CyberLang is intended to be a general-purpose language with optional modules for file operations, archive inspection, local networking, transfer verification and developer tooling. Console-related modules will focus on legitimate file management, diagnostics and authorized local transfers; the language will not be designed to bypass console security.

## Architecture

- `cyberlang/lexer.py` — tokenizer
- `cyberlang/parser.py` — parser and expression tree builder
- `cyberlang/runtime.py` — interpreter
- `cyberlang/cli.py` — command-line interface
- `examples/` — sample programs

## Roadmap

1. Variables, expressions and output (0.1.0)
2. Conditions, loops and functions
3. Standard library and modules
4. File, archive and local-network modules
5. Tests, packaging and editor support

## License

No license has been selected yet. All rights remain with the repository owner until a license is added.
