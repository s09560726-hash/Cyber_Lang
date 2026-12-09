#ifndef CYBERLANG_PARSER_H
#define CYBERLANG_PARSER_H
#include "lexer.h"
#include <string>
#include <vector>
namespace cyberlang {
class Parser {
public:
    explicit Parser(const std::vector<Token>& tokens);
    bool parse();
    const std::vector<Diagnostic>& diagnostics() const;
private:
    const std::vector<Token>& tokens_;
    std::size_t current_;
    std::vector<Diagnostic> diagnostics_;
    const Token& peek() const;
    const Token& previous() const;
    bool atEnd() const;
    const Token& advance();
    bool check(TokenKind kind) const;
    bool match(TokenKind kind);
    bool expect(TokenKind kind, const std::string& message);
    void synchronize();
    void declaration();
    void functionDecl();
    void block();
    void statement();
    void variableDecl();
    void ifStatement();
    void whileStatement();
    void expression();
    void assignment();
    void equality();
    void comparison();
    void term();
    void factor();
    void unary();
    void primary();
    void error(const Token& token, const std::string& message);
};
}
#endif
