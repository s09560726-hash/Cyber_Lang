#ifndef CYBERLANG_TOKEN_H
#define CYBERLANG_TOKEN_H

#include <string>

namespace cyberlang {

enum class TokenKind {
    Identifier, Number, String,
    KeywordModule, KeywordUse, KeywordFn, KeywordLet, KeywordVar,
    KeywordIf, KeywordElse, KeywordWhile, KeywordFor, KeywordIn,
    KeywordReturn, KeywordTrue, KeywordFalse,
    LeftParen, RightParen, LeftBrace, RightBrace,
    Colon, Comma, Dot, Semicolon, Arrow,
    Plus, Minus, Star, Slash, Percent,
    Equal, EqualEqual, BangEqual, Less, LessEqual, Greater, GreaterEqual,
    EndOfFile, Invalid
};

struct Token {
    TokenKind kind;
    std::string text;
    unsigned int line;
    unsigned int column;

    Token() : kind(TokenKind::Invalid), line(1), column(1) {}
    Token(TokenKind k, const std::string& t, unsigned int l, unsigned int c)
        : kind(k), text(t), line(l), column(c) {}
};

const char* tokenKindName(TokenKind kind);

} // namespace cyberlang
#endif
