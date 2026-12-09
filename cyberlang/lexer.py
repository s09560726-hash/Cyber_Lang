"""Tokenizer for CyberLang 0.1."""
import re

_TOKEN = re.compile(
    r'(?P<SPACE>[ \t]+)|(?P<NUMBER>\d+(?:\.\d+)?)|'
    r'(?P<STRING>"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\')|'
    r'(?P<IDENT>[A-Za-z_][A-Za-z0-9_]*)|'
    r'(?P<OP>==|!=|<=|>=|[+\-*/%()=<>;,])|(?P<COMMENT>\#.*)|(?P<BAD>.)'
)

class Token:
    def __init__(self, kind, value, line, column):
        self.kind, self.value = kind, value
        self.line, self.column = line, column

    def __repr__(self):
        return "Token({!r}, {!r})".format(self.kind, self.value)

def tokenize(source):
    tokens = []
    for line_no, line in enumerate(source.splitlines(), 1):
        pos = 0
        while pos < len(line):
            match = _TOKEN.match(line, pos)
            if not match:
                raise SyntaxError("Invalid token at line {}".format(line_no))
            kind, value = match.lastgroup, match.group()
            if kind == "BAD":
                raise SyntaxError("Unexpected character {!r} at line {}".format(value, line_no))
            if kind not in ("SPACE", "COMMENT"):
                if kind == "STRING":
                    quote = value[0]
                    body = value[1:-1]
                    value = bytes(body, "utf-8").decode("unicode_escape")
                tokens.append(Token(kind, value, line_no, pos + 1))
            pos = match.end()
        tokens.append(Token("NEWLINE", "\n", line_no, len(line) + 1))
    tokens.append(Token("EOF", "", len(source.splitlines()) + 1, 1))
    return tokens
