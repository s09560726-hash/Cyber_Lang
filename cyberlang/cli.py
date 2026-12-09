"""Command-line runner for .cyl files."""
import argparse
import sys
from .lexer import tokenize
from .parser import parse
from .runtime import Runtime

def run_file(path):
    try:
        with open(path, "r", encoding="utf-8") as source_file:
            source = source_file.read()
        program = parse(tokenize(source))
        Runtime().run(program)
    except (SyntaxError, OSError, UnicodeError) as exc:
        print("CyberLang error: {}".format(exc), file=sys.stderr)
        return 1
    except Exception as exc:
        print("CyberLang runtime error: {}".format(exc), file=sys.stderr)
        return 1
    return 0

def main():
    parser = argparse.ArgumentParser(prog="cyberlang", description="CyberLang 0.1 interpreter")
    parser.add_argument("file", help="Path to a .cyl program")
    args = parser.parse_args()
    return run_file(args.file)

if __name__ == "__main__":
    sys.exit(main())
