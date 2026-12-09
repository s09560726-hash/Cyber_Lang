"""Recursive-descent statement parser and Pratt expression parser."""
class Parser:
    PRECEDENCE = {"==": 1, "!=": 1, "<": 1, ">": 1, "<=": 1, ">=": 1,
                  "+": 2, "-": 2, "*": 3, "/": 3, "%": 3}

    def __init__(self, tokens):
        self.tokens, self.pos = tokens, 0

    def current(self):
        return self.tokens[self.pos]

    def take(self):
        token = self.current()
        self.pos += 1
        return token

    def accept(self, value):
        if self.current().value == value:
            return self.take()
        return None

    def expect(self, value):
        token = self.accept(value)
        if token is None:
            cur = self.current()
            raise SyntaxError("Expected {!r} at line {}".format(value, cur.line))
        return token

    def skip_newlines(self):
        while self.current().kind == "NEWLINE" or self.current().value == ";":
            self.take()

    def parse(self):
        statements = []
        self.skip_newlines()
        while self.current().kind != "EOF":
            statements.append(self.statement())
            if self.current().kind not in ("NEWLINE", "EOF") and self.current().value != ";":
                cur = self.current()
                raise SyntaxError("Unexpected token {!r} at line {}".format(cur.value, cur.line))
            self.skip_newlines()
        return statements

    def statement(self):
        token = self.current()
        if token.kind == "IDENT" and token.value == "let":
            self.take()
            name = self.take()
            if name.kind != "IDENT":
                raise SyntaxError("Expected variable name at line {}".format(name.line))
            self.expect("=")
            return ("let", name.value, self.expression())
        if token.kind == "IDENT" and token.value == "print":
            self.take()
            if self.accept("("):
                expr = self.expression()
                self.expect(")")
            else:
                expr = self.expression()
            return ("print", expr)
        if token.kind == "IDENT" and token.value == "show":
            self.take()
            return ("print", self.expression())
        raise SyntaxError("Unknown statement at line {}. Use let or print.".format(token.line))

    def expression(self, min_prec=0):
        token = self.take()
        if token.kind == "NUMBER":
            left = ("literal", float(token.value) if "." in token.value else int(token.value))
        elif token.kind == "STRING":
            left = ("literal", token.value)
        elif token.kind == "IDENT" and token.value in ("true", "false"):
            left = ("literal", token.value == "true")
        elif token.kind == "IDENT":
            left = ("variable", token.value)
        elif token.value in ("-", "+"):
            left = ("unary", token.value, self.expression(4))
        elif token.value == "(":
            left = self.expression()
            self.expect(")")
        else:
            raise SyntaxError("Expected expression at line {}".format(token.line))

        while True:
            op = self.current().value
            prec = self.PRECEDENCE.get(op, -1)
            if prec < min_prec:
                break
            self.take()
            right = self.expression(prec + 1)
            left = ("binary", op, left, right)
        return left

def parse(tokens):
    return Parser(tokens).parse()
