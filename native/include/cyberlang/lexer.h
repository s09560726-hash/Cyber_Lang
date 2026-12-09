#ifndef CYBERLANG_LEXER_H
#define CYBERLANG_LEXER_H

#include "token.h"
#include <string>
#include <vector>

namespace cyberlang {

struct Diagnostic {
    unsigned int line;
    unsigned int column;
    std::string message;
};

class Lexer {
public:
    explicit Lexer(const std::string& source);
    std::vector<Token> scan();
    const std::vector<Diagnostic>& diagnostics() const;

private:
    const std::string source_;
    std::vector<Token> tokens_;
    std::vector<Diagnostic> diagnostics_;
    std::size_t position_;
    unsigned int line_;
    unsigned int column_;

    bool atEnd() const;
    char peek() const;
    char peekNext() const;
    char advance();
    bool match(char expected);
    void add(TokenKind kind, std::size_t start, unsigned int line, unsigned int column);
    void scanToken();
    void scanIdentifier(std::size_t start, unsigned int line, unsigned int column);
    void scanNumber(std::size_t start, unsigned int line, unsigned int column);
    void scanString(unsigned int line, unsigned int column);
};

} // namespace cyberlang
#endif
