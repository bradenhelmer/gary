#include "frontend/lexer.h"
#include <cctype>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

Lexer::Lexer(std::string_view source) : start(source.data()), curr(start) {}

void Lexer::eatWhitespace() {
    while (*curr == ' ' || *curr == '\t' || *curr == '\r') {
        curr++;
        curr_col++;
    }
}

Token Lexer::lexIdOrKeyword() {
    // Here we assume curr is at the second position of the identifier.
    const char *start = curr - 1;
    auto isIdChar = [&](char c) { return isdigit(c) || isalpha(c) || c == '_'; };
    while (isIdChar(*curr)) {
        curr++;
        curr_col++;
    }
    std::string_view lexeme(start, curr - start);
    auto it = keywordMap.find(lexeme);
    if (it != keywordMap.end()) {
        return Token(it->second, lexeme);
    }
    return Token(TokenKind::id, lexeme);
}

Token Lexer::lexIntOrFloatLiteral() {
    const char *start = curr - 1;
    bool dot_seen = false;
    Token ret(TokenKind::int_literal);
    while (isdigit(*curr) || (*curr == '.' && !dot_seen)) {
        if (*curr == '.') {
            dot_seen = true;
            ret.kind = TokenKind::float_literal;
        }
        curr++;
        curr_col++;
    }
    ret.str_value = std::string_view(start, curr - start);
    return ret;
}

Token Lexer::lexComment() {
    // Here we assume curr is at the first character after the '//'
    while (*curr != '\n') {
        curr++;
        curr_col++;
    }
    return Token(TokenKind::comment);
}

Token Lexer::lexToken() {
    eatWhitespace();

    const char peek = *(curr + 1);
    curr_col++;
    switch (*(curr++)) {
    // Punctuator/start of punctuator cases.
    case '[':
        return Token(TokenKind::l_square);
    case ']':
        return Token(TokenKind::r_square);
    case '(':
        return Token(TokenKind::l_paren);
    case ')':
        return Token(TokenKind::r_paren);
    case '{':
        return Token(TokenKind::l_brace);
    case '}':
        return Token(TokenKind::r_brace);
    case '*':
        return Token(TokenKind::star);
    case '+':
        return Token(TokenKind::plus);
    case '-':
        if (*curr == '>') {
            curr++;
            curr_col++;
            return Token(TokenKind::arrow);
        }
        return Token(TokenKind::minus);
    case '/':
        if (*curr == '/') {
            curr++;
            curr_col++;
            return lexComment();
        }
        return Token(TokenKind::slash);
    case '%':
        return Token(TokenKind::percent);
    case '<':
        if (*curr == '=') {
            curr++;
            curr_col++;
            return Token(TokenKind::lessequal);
        }
        return Token(TokenKind::less);
    case '>':
        if (*curr == '=') {
            curr++;
            curr_col++;
            return Token(TokenKind::greaterequal);
        }
        return Token(TokenKind::greater);
    case '!':
        if (*curr == '=') {
            curr++;
            curr_col++;
            return Token(TokenKind::exclaimequal);
        }
        throwLexError();
    case '=':
        if (*curr == '=') {
            curr++;
            curr_col++;
            return Token(TokenKind::equalequal);
        }
        throwLexError();
    case ':':
        return Token(TokenKind::colon);
    case ';':
        return Token(TokenKind::semi);
    case ',':
        return Token(TokenKind::comma);
    case '.':
        if (*curr == '.') {
            curr++;
            curr_col++;
            return Token(TokenKind::dotdot);
        }
        throwLexError();
    // Newline
    case '\n':
        curr_line++;
        curr_col = 1;
        return Token(TokenKind::newline);
    case '0': {

        if (*curr == '.' && isdigit(*(curr + 1))) {
            const char *start = curr - 1;
            curr++;
            curr_col++;
            while (isdigit(*curr)) {
                curr++;
                curr_col++;
            }
            return Token(TokenKind::float_literal, std::string_view(start, curr - start));
        }
        return Token(TokenKind::int_literal, std::string_view{curr - 1, 1});
    }

    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':
        return lexIntOrFloatLiteral();
    // Identifiers/Keywords
    // clang-format off
    case 'A': case 'B': case 'C': case 'D': case 'E':
    case 'F': case 'G': case 'H': case 'I': case 'J':
    case 'K': case 'L': case 'M': case 'N': case 'O':
    case 'P': case 'Q': case 'R': case 'S': case 'T':
    case 'U': case 'V': case 'W': case 'X': case 'Y':
    case 'Z':
    case 'a': case 'b': case 'c': case 'd': case 'e':
    case 'f': case 'g': case 'h': case 'i': case 'j':
    case 'k': case 'l': case 'm': case 'n': case 'o':
    case 'p': case 'q': case 'r': case 's': case 't':
    case 'u': case 'v': case 'w': case 'x': case 'y':
    case 'z':
    case '_':  
        return lexIdOrKeyword();
        // clang-format on
    }
    return Token(TokenKind::unknown);
}
