#include "cyberlang/parser.h"
namespace cyberlang {
Parser::Parser(const std::vector<Token>& tokens) : tokens_(tokens), current_(0) {}
const std::vector<Diagnostic>& Parser::diagnostics() const { return diagnostics_; }
const Token& Parser::peek() const { return tokens_[current_]; }
const Token& Parser::previous() const { return tokens_[current_ - 1]; }
bool Parser::atEnd() const { return peek().kind == TokenKind::EndOfFile; }
const Token& Parser::advance() { if (!atEnd()) ++current_; return previous(); }
bool Parser::check(TokenKind k) const { return !atEnd() && peek().kind == k; }
bool Parser::match(TokenKind k) { if (!check(k)) return false; advance(); return true; }
bool Parser::expect(TokenKind k, const std::string& m) { if (match(k)) return true; error(peek(), m); return false; }
void Parser::error(const Token& t, const std::string& m) { diagnostics_.push_back(Diagnostic{t.line,t.column,m}); }
void Parser::synchronize() {
    if (!atEnd()) advance();
    while (!atEnd()) {
        if (previous().kind == TokenKind::Semicolon || previous().kind == TokenKind::RightBrace) return;
        if (check(TokenKind::KeywordFn) || check(TokenKind::KeywordLet) || check(TokenKind::KeywordVar) ||
            check(TokenKind::KeywordIf) || check(TokenKind::KeywordWhile) || check(TokenKind::KeywordReturn)) return;
        advance();
    }
}
bool Parser::parse() {
    while (!atEnd()) {
        std::size_t before = current_;
        try { declaration(); }
        catch (...) { synchronize(); }
        if (current_ == before && !atEnd()) advance();
    }
    return diagnostics_.empty();
}
void Parser::declaration() {
    if (match(TokenKind::KeywordModule)) {
        expect(TokenKind::Identifier, "Expected module name.");
        match(TokenKind::Semicolon);
    } else if (match(TokenKind::KeywordUse)) {
        expect(TokenKind::Identifier, "Expected module path after 'use'.");
        while (match(TokenKind::Dot)) expect(TokenKind::Identifier, "Expected name after '.'.");
        match(TokenKind::Semicolon);
    } else if (match(TokenKind::KeywordFn)) {
        functionDecl();
    } else {
        statement();
    }
}
void Parser::functionDecl() {
    expect(TokenKind::Identifier, "Expected function name.");
    expect(TokenKind::LeftParen, "Expected '(' after function name.");
    if (!check(TokenKind::RightParen)) {
        do {
            expect(TokenKind::Identifier, "Expected parameter name.");
            if (match(TokenKind::Colon)) expect(TokenKind::Identifier, "Expected parameter type.");
        } while (match(TokenKind::Comma));
    }
    expect(TokenKind::RightParen, "Expected ')' after parameters.");
    if (match(TokenKind::Arrow)) expect(TokenKind::Identifier, "Expected return type after '->'.");
    block();
}
void Parser::block() {
    if (!expect(TokenKind::LeftBrace, "Expected '{' to begin block.")) return;
    while (!check(TokenKind::RightBrace) && !atEnd()) {
        std::size_t before = current_;
        declaration();
        if (current_ == before) advance();
    }
    expect(TokenKind::RightBrace, "Expected '}' after block.");
}
void Parser::statement() {
    if (match(TokenKind::KeywordLet) || match(TokenKind::KeywordVar)) { --current_; variableDecl(); }
    else if (match(TokenKind::KeywordIf)) ifStatement();
    else if (match(TokenKind::KeywordWhile)) whileStatement();
    else if (match(TokenKind::KeywordReturn)) { if (!check(TokenKind::RightBrace) && !atEnd()) expression(); match(TokenKind::Semicolon); }
    else if (check(TokenKind::LeftBrace)) block();
    else { expression(); match(TokenKind::Semicolon); }
}
void Parser::variableDecl() {
    advance();
    expect(TokenKind::Identifier, "Expected variable name.");
    if (match(TokenKind::Colon)) expect(TokenKind::Identifier, "Expected variable type.");
    expect(TokenKind::Equal, "Expected '=' in variable declaration.");
    expression();
    match(TokenKind::Semicolon);
}
void Parser::ifStatement() {
    expect(TokenKind::LeftParen, "Expected '(' after if.");
    expression();
    expect(TokenKind::RightParen, "Expected ')' after condition.");
    block();
    if (match(TokenKind::KeywordElse)) { if (match(TokenKind::KeywordIf)) ifStatement(); else block(); }
}
void Parser::whileStatement() {
    expect(TokenKind::LeftParen, "Expected '(' after while.");
    expression();
    expect(TokenKind::RightParen, "Expected ')' after condition.");
    block();
}
void Parser::expression() { assignment(); }
void Parser::assignment() {
    equality();
    if (match(TokenKind::Equal)) { assignment(); }
}
void Parser::equality() {
    comparison();
    while (match(TokenKind::EqualEqual) || match(TokenKind::BangEqual)) comparison();
}
void Parser::comparison() {
    term();
    while (match(TokenKind::Less) || match(TokenKind::LessEqual) || match(TokenKind::Greater) || match(TokenKind::GreaterEqual)) term();
}
void Parser::term() {
    factor();
    while (match(TokenKind::Plus) || match(TokenKind::Minus)) factor();
}
void Parser::factor() {
    unary();
    while (match(TokenKind::Star) || match(TokenKind::Slash) || match(TokenKind::Percent)) unary();
}
void Parser::unary() {
    if (match(TokenKind::Minus) || match(TokenKind::Plus)) unary();
    else primary();
}
void Parser::primary() {
    if (match(TokenKind::Number) || match(TokenKind::String) || match(TokenKind::KeywordTrue) ||
        match(TokenKind::KeywordFalse) || match(TokenKind::Identifier)) {
        while (match(TokenKind::Dot)) expect(TokenKind::Identifier, "Expected member name after '.'.");
        if (match(TokenKind::LeftParen)) {
            if (!check(TokenKind::RightParen)) { do { expression(); } while (match(TokenKind::Comma)); }
            expect(TokenKind::RightParen, "Expected ')' after arguments.");
        }
        return;
    }
    if (match(TokenKind::LeftParen)) { expression(); expect(TokenKind::RightParen, "Expected ')' after expression."); return; }
    error(peek(), "Expected an expression.");
    if (!atEnd()) advance();
}
}
