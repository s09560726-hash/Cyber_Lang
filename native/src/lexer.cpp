#include "cyberlang/lexer.h"
#include <cctype>

namespace cyberlang {

Lexer::Lexer(const std::string& source)
    : source_(source), position_(0), line_(1), column_(1) {}

bool Lexer::atEnd() const { return position_ >= source_.size(); }
char Lexer::peek() const { return atEnd() ? '\0' : source_[position_]; }
char Lexer::peekNext() const {
    return position_ + 1 >= source_.size() ? '\0' : source_[position_ + 1];
}
char Lexer::advance() {
    if (atEnd()) return '\0';
    char c = source_[position_++];
    if (c == '\n') { ++line_; column_ = 1; }
    else { ++column_; }
    return c;
}
bool Lexer::match(char expected) {
    if (atEnd() || source_[position_] != expected) return false;
    advance();
    return true;
}
void Lexer::add(TokenKind kind, std::size_t start, unsigned int line, unsigned int column) {
    tokens_.push_back(Token(kind, source_.substr(start, position_ - start), line, column));
}
const std::vector<Diagnostic>& Lexer::diagnostics() const { return diagnostics_; }

void Lexer::scanIdentifier(std::size_t start, unsigned int line, unsigned int column) {
    while (std::isalnum(static_cast<unsigned char>(peek())) || peek() == '_') advance();
    const std::string word = source_.substr(start, position_ - start);
    TokenKind kind = TokenKind::Identifier;
    if (word == "module") kind = TokenKind::KeywordModule;
    else if (word == "use") kind = TokenKind::KeywordUse;
    else if (word == "fn") kind = TokenKind::KeywordFn;
    else if (word == "let") kind = TokenKind::KeywordLet;
    else if (word == "var") kind = TokenKind::KeywordVar;
    else if (word == "if") kind = TokenKind::KeywordIf;
    else if (word == "else") kind = TokenKind::KeywordElse;
    else if (word == "while") kind = TokenKind::KeywordWhile;
    else if (word == "for") kind = TokenKind::KeywordFor;
    else if (word == "in") kind = TokenKind::KeywordIn;
    else if (word == "return") kind = TokenKind::KeywordReturn;
    else if (word == "true") kind = TokenKind::KeywordTrue;
    else if (word == "false") kind = TokenKind::KeywordFalse;
    add(kind, start, line, column);
}
void Lexer::scanNumber(std::size_t start, unsigned int line, unsigned int column) {
    while (std::isdigit(static_cast<unsigned char>(peek()))) advance();
    if (peek() == '.' && std::isdigit(static_cast<unsigned char>(peekNext()))) {
        advance();
        while (std::isdigit(static_cast<unsigned char>(peek()))) advance();
    }
    add(TokenKind::Number, start, line, column);
}
void Lexer::scanString(unsigned int line, unsigned int column) {
    const std::size_t start = position_ - 1;
    bool closed = false;
    while (!atEnd()) {
        char c = advance();
        if (c == '"') { closed = true; break; }
        if (c == '\\' && !atEnd()) advance();
        else if (c == '\n') break;
    }
    if (!closed) {
        diagnostics_.push_back(Diagnostic{line, column, "Unterminated string literal."});
        return;
    }
    add(TokenKind::String, start, line, column);
}
void Lexer::scanToken() {
    const std::size_t start = position_;
    const unsigned int line = line_, column = column_;
    const char c = advance();
    if (c == ' ' || c == '\r' || c == '\t' || c == '\n') return;
    if (c == '/' && peek() == '/') {
        while (!atEnd() && peek() != '\n') advance();
        return;
    }
    if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
        scanIdentifier(start, line, column); return;
    }
    if (std::isdigit(static_cast<unsigned char>(c))) {
        scanNumber(start, line, column); return;
    }
    if (c == '"') { scanString(line, column); return; }

    switch (c) {
    case '(': add(TokenKind::LeftParen, start, line, column); break;
    case ')': add(TokenKind::RightParen, start, line, column); break;
    case '{': add(TokenKind::LeftBrace, start, line, column); break;
    case '}': add(TokenKind::RightBrace, start, line, column); break;
    case ':': add(TokenKind::Colon, start, line, column); break;
    case ',': add(TokenKind::Comma, start, line, column); break;
    case '.': add(TokenKind::Dot, start, line, column); break;
    case ';': add(TokenKind::Semicolon, start, line, column); break;
    case '+': add(TokenKind::Plus, start, line, column); break;
    case '*': add(TokenKind::Star, start, line, column); break;
    case '%': add(TokenKind::Percent, start, line, column); break;
    case '-': add(match('>') ? TokenKind::Arrow : TokenKind::Minus, start, line, column); break;
    case '=': add(match('=') ? TokenKind::EqualEqual : TokenKind::Equal, start, line, column); break;
    case '!':
        if (match('=')) add(TokenKind::BangEqual, start, line, column);
        else diagnostics_.push_back(Diagnostic{line, column, "Unexpected '!'; did you mean '!='?"});
        break;
    case '<': add(match('=') ? TokenKind::LessEqual : TokenKind::Less, start, line, column); break;
    case '>': add(match('=') ? TokenKind::GreaterEqual : TokenKind::Greater, start, line, column); break;
    case '/': add(TokenKind::Slash, start, line, column); break;
    default: diagnostics_.push_back(Diagnostic{line, column, std::string("Unexpected character '") + c + "'."}); break;
    }
}
std::vector<Token> Lexer::scan() {
    while (!atEnd()) scanToken();
    tokens_.push_back(Token(TokenKind::EndOfFile, "", line_, column_));
    return tokens_;
}
}
