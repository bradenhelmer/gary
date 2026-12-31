#pragma once

#include <functional>
#include <iostream>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>

enum TokenKind {
#define GARY_TOKEN(X) X,
#include "frontend/token_defs.h"
};

constexpr std::string tokenNames[] = {
#define GARY_TOKEN(X) #X,
#include "frontend/token_defs.h"
};

// Mark Hash and KeyEquals types as transparent to allow lookup of strings with string_views.
struct StringHash {
    using is_transparent = void;
    std::size_t operator()(std::string_view sv) const { return std::hash<std::string_view>{}(sv); }
};

struct StringEquals {
    using is_transparent = void;
    bool operator()(std::string_view a, std::string_view b) const { return a == b; }
};

const std::unordered_map<std::string, TokenKind, StringHash, StringEquals> keywordMap = {
#define GARY_KEYWORD(NAME) {#NAME, kw_##NAME},
#include "frontend/token_defs.h"
};

struct Token {
    TokenKind kind;
    std::optional<std::string_view> str_value;

    void describe() const {
        switch (kind) {
        case TokenKind::id:
        case TokenKind::int_literal:
        case TokenKind::float_literal:
            std::cout << std::format("Tok<{}, value={}>\n", tokenNames[kind], str_value.value());
            return;
        default:
            std::cout << std::format("Tok<{}>\n", tokenNames[kind]);
            return;
        }
    }
};

enum PrecLevel {
    LOWEST = -1,
    EQUALITY = 1,
    RELATIONAL = 2,
    ADDITIVE = 3,
    MULTIPLICATIVE = 4,
};

inline PrecLevel getPrecedence(TokenKind kind) {
    switch (kind) {
    case TokenKind::equalequal:
    case TokenKind::exclaimequal:
        return EQUALITY;
    case TokenKind::less:
    case TokenKind::lessequal:
    case TokenKind::greater:
    case TokenKind::greaterequal:
        return RELATIONAL;
    case TokenKind::plus:
    case TokenKind::minus:
        return ADDITIVE;
    case TokenKind::star:
    case TokenKind::slash:
    case TokenKind::percent:
        return MULTIPLICATIVE;
    default:
        return LOWEST;
    }
}

inline bool isBinOp(TokenKind kind) {
    switch (kind) {
    case TokenKind::equalequal:
    case TokenKind::exclaimequal:
    case TokenKind::less:
    case TokenKind::lessequal:
    case TokenKind::greater:
    case TokenKind::greaterequal:
    case TokenKind::plus:
    case TokenKind::minus:
    case TokenKind::star:
    case TokenKind::slash:
    case TokenKind::percent:
        return true;
    default:
        return false;
    }
}
