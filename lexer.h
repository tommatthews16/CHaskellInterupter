#ifndef LEXER
#define LEXER

#include <iostream>
#include <fstream>
#include <utility>
#include <algorithm>
#include <map>

bool isNum(char c);
bool isAlpha(char c);
bool isAlphaNumUnderscoreAphostrophe(char c);
bool isIdentifierChar(char c);

namespace Lexer {

enum Token {
    If,
    Then,
    Else,
    Let,
    In,
    Where,
    Case,
    Of,
    Data,
    Type,
    Class,
    Instance,
    Do,
    Return,
    Module,
    Import,
    RBracket,
    LBracket,
    LSquareBracket,
    RSquareBracket,
    LBrace,
    RBrace,
    Comma,
    Colon,
    ColonColon,
    Semicolon,
    LArrow,
    RArrow,
    Identifier,
    Equal,
    Circumflex,
    Plus,
    Minus,
    Star,
    Slash,
    BSlash,
    BSlashBSlash,
    LChevron,
    RChevron,
    LChevronEqual,
    RChevronEqual,
    EqualEqual,
    SlashEqual,
    PlusPlus,
    AmpersandAmpersand,
    BarBar,
    Dot,
    DotDot,
    RChevronRChevronEqual,
    NumConstant,
    StringLiteral,
    CharLiteral,
    String,
    Int,
    Integer,
    Float,
    Double,
    Char,
    Bool,
    Just,
    Nothing,
    Wildcard,
    Unit,
    Maybe,
    Either,
    Guard,
    NewLine,
    True,
    False,
    Bar,
    Apostrophe,
    Dollar,
    Otherwise,
    ExclamationExclamation,
    EOF_Token
};

struct TokenType {
    Token token;
    std::string value;
    int lineNo;
    int charNo;
};

extern std::map<std::string, Token> stringToToken;
extern std::map<Token, std::string> tokenToString;
extern std::map<Token, std::string> literalTokenToString;

extern std::vector<std::string> input;
extern std::vector<Lexer::TokenType> tokens;
extern int linePointer;
extern int pointer;
extern int longestString;

TokenType nextToken();

void getAllTokens(std::vector<std::string> inputIn);

std::vector<TokenType> getTokens();

};

#endif
