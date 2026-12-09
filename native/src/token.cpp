#include "cyberlang/token.h"

namespace cyberlang {
const char* tokenKindName(TokenKind kind) {
    switch (kind) {
    case TokenKind::Identifier: return "IDENTIFIER";
    case TokenKind::Number: return "NUMBER";
    case TokenKind::String: return "STRING";
    case TokenKind::KeywordModule: return "module";
    case TokenKind::KeywordUse: return "use";
    case TokenKind::KeywordFn: return "fn";
    case TokenKind::KeywordLet: return "let";
    case TokenKind::KeywordVar: return "var";
    case TokenKind::KeywordIf: return "if";
    case TokenKind::KeywordElse: return "else";
    case TokenKind::KeywordWhile: return "while";
    case TokenKind::KeywordFor: return "for";
    case TokenKind::KeywordIn: return "in";
    case TokenKind::KeywordReturn: return "return";
    case TokenKind::KeywordTrue: return "true";
    case TokenKind::KeywordFalse: return "false";
    case TokenKind::LeftParen: return "(";
    case TokenKind::RightParen: return ")";
    case TokenKind::LeftBrace: return "{";
    case TokenKind::RightBrace: return "}";
    case TokenKind::Colon: return ":";
    case TokenKind::Comma: return ",";
    case TokenKind::Dot: return ".";
    case TokenKind::Semicolon: return ";";
    case TokenKind::Arrow: return "->";
    case TokenKind::Plus: return "+";
    case TokenKind::Minus: return "-";
    case TokenKind::Star: return "*";
    case TokenKind::Slash: return "/";
    case TokenKind::Percent: return "%";
    case TokenKind::Equal: return "=";
    case TokenKind::EqualEqual: return "==";
    case TokenKind::BangEqual: return "!=";
    case TokenKind::Less: return "<";
    case TokenKind::LessEqual: return "<=";
    case TokenKind::Greater: return ">";
    case TokenKind::GreaterEqual: return ">=";
    case TokenKind::EndOfFile: return "EOF";
    default: return "INVALID";
    }
}
}
