#include "cyberlang/lexer.h"
#include "cyberlang/parser.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

static void usage() {
    std::cout << "CyberLang native toolchain (early development)\n"
              << "Usage:\n"
              << "  cyc --version\n"
              << "  cyc lex <file.cyl>\n"
              << "  cyc check <file.cyl>\n";
}
int main(int argc, char** argv) {
    if (argc == 2 && std::string(argv[1]) == "--version") {
        std::cout << "CyberLang native 0.2.0-dev\n";
        return 0;
    }
    if (argc != 3 || (std::string(argv[1]) != "lex" && std::string(argv[1]) != "check")) {
        usage();
        return 2;
    }
    std::ifstream input(argv[2], std::ios::in | std::ios::binary);
    if (!input) {
        std::cerr << "cyc: cannot open source file: " << argv[2] << "\n";
        return 1;
    }
    std::ostringstream buffer;
    buffer << input.rdbuf();
    cyberlang::Lexer lexer(buffer.str());
    const std::vector<cyberlang::Token> tokens = lexer.scan();
    const std::vector<cyberlang::Diagnostic>& errors = lexer.diagnostics();
    for (std::size_t i = 0; i < tokens.size(); ++i) {
        const cyberlang::Token& t = tokens[i];
        std::cout << t.line << ":" << t.column << "  "
                  << cyberlang::tokenKindName(t.kind);
        if (!t.text.empty()) std::cout << "  " << t.text;
        std::cout << "\n";
    }
    if (std::string(argv[1]) == "check" && errors.empty()) {
        cyberlang::Parser parser(tokens);
        parser.parse();
        const std::vector<cyberlang::Diagnostic>& parseErrors = parser.diagnostics();
        for (std::size_t i = 0; i < parseErrors.size(); ++i) {
            std::cerr << argv[2] << ":" << parseErrors[i].line << ":"
                      << parseErrors[i].column << ": error: "
                      << parseErrors[i].message << "\\n";
        }
        if (parseErrors.empty()) {
            std::cout << "Syntax OK. (Parsing only; execution is not implemented yet.)\\n";
            return 0;
        }
        return 1;
    }
    for (std::size_t i = 0; i < errors.size(); ++i) {
        std::cerr << argv[2] << ":" << errors[i].line << ":"
                  << errors[i].column << ": error: "
                  << errors[i].message << "\n";
    }
    return errors.empty() ? 0 : 1;
}
