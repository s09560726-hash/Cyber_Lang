"""Safe evaluator for CyberLang syntax trees."""
class RuntimeErrorCyber(Exception):
    pass

class Runtime:
    def __init__(self):
        self.variables = {}

    def evaluate(self, node):
        kind = node[0]
        if kind == "literal":
            return node[1]
        if kind == "variable":
            if node[1] not in self.variables:
                raise RuntimeErrorCyber("Undefined variable: {}".format(node[1]))
            return self.variables[node[1]]
        if kind == "unary":
            value = self.evaluate(node[2])
            if node[1] == "-":
                return -value
            return +value
        if kind == "binary":
            op, left_node, right_node = node[1], node[2], node[3]
            left, right = self.evaluate(left_node), self.evaluate(right_node)
            operations = {
                "+": lambda: left + right, "-": lambda: left - right,
                "*": lambda: left * right, "/": lambda: left / right,
                "%": lambda: left % right, "==": lambda: left == right,
                "!=": lambda: left != right, "<": lambda: left < right,
                ">": lambda: left > right, "<=": lambda: left <= right,
                ">=": lambda: left >= right
            }
            try:
                return operations[op]()
            except ZeroDivisionError:
                raise RuntimeErrorCyber("Division by zero")
            except TypeError as exc:
                raise RuntimeErrorCyber("Invalid operands: {}".format(exc))
        raise RuntimeErrorCyber("Unknown expression node: {}".format(kind))

    def run(self, statements):
        for statement in statements:
            if statement[0] == "let":
                self.variables[statement[1]] = self.evaluate(statement[2])
            elif statement[0] == "print":
                print(self.evaluate(statement[1]))
