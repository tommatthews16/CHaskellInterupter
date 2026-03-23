#include "lexer.h"

bool isNum(char c) { return c >= '0' and c <= '9'; }
bool isAlpha(char c) { return (c >= 'a' and c <= 'z') or (c >= 'A' and c <= 'Z'); }
bool isAlphaNumUnderscoreAphostrophe(char c) { return isNum(c) or isAlpha(c) or c == '_' or c == '\''; }

bool isIdentifierChar(char c) { return isAlphaNumUnderscoreAphostrophe(c); }

namespace Lexer {

std::vector<std::string> input;
std::vector<TokenType> tokens;
int linePointer = 0;
int pointer = 0;
int longestString = 9;

std::map<std::string, Token> stringToToken = {
    { "if",                  If },
    { "then",                Then },
    { "else",                Else },
    { "let",                 Let },
    { "in",                  In },
    { "where",               Where },
    { "case",                Case },
    { "of",                  Of },
    { "data",                Data },
    { "type",                Type },
    { "class",               Class },
    { "instance",            Instance },
    { "do",                  Do },
    { "return",              Return },
    { "module",              Module },
    { "import",              Import },
    { "(",                   LBracket },
    { ")",                   RBracket },
    { "[",                   LSquareBracket },
    { "]",                   RSquareBracket },
    { "{",                   LBrace },
    { "}",                   RBrace },
    { ",",                   Comma },
    { ":",                   Colon },
    { "::",                  ColonColon },
    { ";",                   Semicolon },
    { "<-",                  LArrow },
    { "->",                  RArrow },
    { "=",                   Equal },
    { "^",                   Circumflex },
    { "+",                   Plus },
    { "-",                   Minus },
    { "*",                   Star },
    { "/",                   Slash },
    { "\\",                  BSlash },
    { "\\\\",                  BSlashBSlash },
    { "<",                   LChevron },
    { ">",                   RChevron },
    { "<=",                  LChevronEqual },
    { ">=",                  RChevronEqual },
    { "==",                  EqualEqual },
    { "/=",                  SlashEqual },
    { "++",                  PlusPlus },
    { "&&",                  AmpersandAmpersand },
    { "||",                  BarBar },
    { ".",                   Dot },
    { "..",                  DotDot },
    { ">>=",                 RChevronRChevronEqual },
    { "String",              String },
    { "Int",                 Int },
    { "Integer",             Integer },
    { "Float",               Float },
    { "Double",              Double },
    { "Char",                Char },
    { "Bool",                Bool },
    { "do",                  Do },
    { "Just",                Just },
    { "Nothing",             Nothing },
    { "()",                  Unit },
    { "Maybe",               Maybe },
    { "Either",              Either },
    { "_",                   Wildcard },
    { "True",                True },
    { "False",               False },
    { "guard",               Guard },
    { "|",                   Bar },
    { "$",                   Dollar },
    { "`",                   Apostrophe },
    { "otherwise",           Otherwise },
    { "!!",                  ExclamationExclamation },
};

std::map<Token, std::string> tokenToString = {
    { If,                     "If" },
    { Then,                   "Then" },
    { Else,                   "Else" },
    { Let,                    "Let" },
    { In,                     "In" },
    { Where,                  "Where" },
    { Case,                   "Case" },
    { Of,                     "Of" },
    { Data,                   "Data" },
    { Type,                   "Type" },
    { Class,                  "Class" },
    { Instance,               "Instance" },
    { Do,                     "Do" },
    { Return,                 "Return" },
    { Module,                 "Module" },
    { Import,                 "Import" },
    { RBracket,               "RBracket" },
    { LBracket,               "LBracket" },
    { LSquareBracket,         "LSquareBracket" },
    { RSquareBracket,         "RSquareBracket" },
    { LBrace,                 "LBrace" },
    { RBrace,                 "RBrace" },
    { Comma,                  "Comma" },
    { Colon,                  "Colon" },
    { ColonColon,             "ColonColon" },
    { Semicolon,              "Semicolon" },
    { LArrow,                 "LArrow" },
    { RArrow,                 "RArrow" },
    { Identifier,             "Identifier" },
    { Equal,                  "Equal" },
    { Circumflex,             "Circumflex" },
    { Plus,                   "Plus" },
    { Minus,                  "Minus" },
    { Star,                   "Star" },
    { Slash,                  "Slash" },
    { BSlash,                 "BSlash" },
    { BSlashBSlash,           "BSlashBSlash" },
    { LChevron,               "LChevron" },
    { RChevron,               "RChevron" },
    { LChevronEqual,          "LChevronEqual" },
    { RChevronEqual,          "RChevronEqual" },
    { EqualEqual,             "EqualEqual" },
    { SlashEqual,             "SlashEqual" },
    { PlusPlus,               "PlusPlus" },
    { AmpersandAmpersand,     "AmpersandAmpersand" },
    { BarBar,                 "BarBar" },
    { Dot,                    "Dot" },
    { DotDot,                 "DotDot" },
    { RChevronRChevronEqual,  "RChevronRChevronEqual" },
    { NumConstant,            "NumConstant" },
    { StringLiteral,          "StringLiteral" },
    { CharLiteral,            "CharLiteral" },
    { String,                 "String" },
    { Int,                    "Int" },
    { Integer,                "Integer" },
    { Float,                  "Float" },
    { Double,                 "Double" },
    { Char,                   "Char" },
    { Bool,                   "Bool"},
    { Just,                   "Just" },
    { Nothing,                "Nothing" },
    { Wildcard,               "Wildcard" },
    { Unit,                   "Unit" },
    { Maybe,                  "Maybe" },
    { Either,                 "Either" },
    { Guard,                  "Guard" },
    { Return,                 "Return" },
    { NewLine,                "NewLine" },
    { True,                   "True" },
    { False,                  "False" },
    { Bar,                    "Bar" },
    { Apostrophe,             "Apostrophe" },
    { Dollar,                 "$" },
    { Otherwise,              "otherwise" },
    { ExclamationExclamation, "ExclamationExclamation" },
    { EOF_Token,              "EOF"}
};

std::map<Token, std::string> literalTokenToString = {
    { If,                     "If" },
    { Then,                   "Then" },
    { Else,                   "Else" },
    { Let,                    "Let" },
    { In,                     "In" },
    { Where,                  "Where" },
    { Case,                   "Case" },
    { Of,                     "Of" },
    { Data,                   "Data" },
    { Type,                   "Type" },
    { Class,                  "Class" },
    { Instance,               "Instance" },
    { Do,                     "Do" },
    { Return,                 "Return" },
    { Module,                 "Module" },
    { Import,                 "Import" },
    { RBracket,               ")" },
    { LBracket,               "(" },
    { LSquareBracket,         "[" },
    { RSquareBracket,         "]" },
    { LBrace,                 "{" },
    { RBrace,                 "}" },
    { Comma,                  "," },
    { Colon,                  ":" },
    { ColonColon,             "::" },
    { Semicolon,              ";" },
    { LArrow,                 "<-" },
    { RArrow,                 "->" },
    { Identifier,             "IDENTIFIER" },
    { Equal,                  "=" },
    { Circumflex,             "^" },
    { Plus,                   "+" },
    { Minus,                  "-" },
    { Star,                   "*" },
    { Slash,                  "/" },
    { BSlash,                 "\\" },
    { BSlashBSlash,           "\\\\" },
    { LChevron,               "<" },
    { RChevron,               ">" },
    { LChevronEqual,          "<=" },
    { RChevronEqual,          ">=" },
    { EqualEqual,             "==" },
    { SlashEqual,             "/=" },
    { PlusPlus,               "++" },
    { AmpersandAmpersand,     "&&" },
    { BarBar,                 "||" },
    { Dot,                    "." },
    { DotDot,                 ".." },
    { RChevronRChevronEqual,  ">>=" },
    { NumConstant,            "NUMBER" },
    { StringLiteral,          "\"STRING\"" },
    { CharLiteral,            "'CHAR'" },
    { String,                 "String" },
    { Int,                    "Int" },
    { Integer,                "Integer" },
    { Float,                  "Float" },
    { Double,                 "Double" },
    { Char,                   "Char" },
    { Bool,                   "Bool"},
    { Just,                   "Just" },
    { Nothing,                "Nothing" },
    { Wildcard,               "Wildcard" },
    { Unit,                   "()" },
    { Maybe,                  "Maybe" },
    { Either,                 "Either" },
    { Guard,                  "Guard" },
    { Return,                 "Return" },
    { NewLine,                "\n" },
    { True,                   "True" },
    { False,                  "False" },
    { Bar,                    "|" },
    { Apostrophe,             "`" },
    { Dollar,                 "$" },
    { Otherwise,              "otherwise" },
    { ExclamationExclamation, "!!" },
    { EOF_Token,              "EOF"}
};

TokenType nextToken() {
    while (linePointer < input.size() and input[linePointer][pointer] == ' ') { // not sure about this icl
        while (pointer < input[linePointer].size() and input[linePointer][pointer] == ' ') ++pointer;
    }
    if (linePointer < input.size() and pointer == input[linePointer].size()) {
        ++linePointer;
        pointer = 0;
        return nextToken();
    }
    if (linePointer == input.size()) return { EOF_Token };
    
    while (input[linePointer][pointer] == ' ') ++pointer;
    if (linePointer < input.size() and pointer + 1 < input[linePointer].size() and input[linePointer].substr(pointer, 2) == "--") {
        ++linePointer;
        pointer = 0;
        return nextToken();
    }
    if (linePointer == input.size()) return { EOF_Token };
    
    int length = longestString;
    if (pointer + length > input[linePointer].size()) {
        length = input[linePointer].size() - pointer;
    }
    
    if (input[linePointer][pointer] == '\'') {
        int startPointer = pointer;
        ++pointer;
        
        std::string charVal = input[linePointer].substr(pointer, 1);
        ++pointer;
        
        if (input[linePointer][pointer] == '\'') {
            ++pointer;
            return { CharLiteral, charVal, linePointer, pointer };
        }
        pointer = startPointer;
    }
    
    for (int i = length; i > 0; --i) {
        std::string substr = input[linePointer].substr(pointer, i);
        if (stringToToken.count(substr)) {
            // TODO The stupid in fix this is horrible change this
            if (stringToToken[substr] != In or pointer + i >= input[linePointer].size() or !isAlphaNumUnderscoreAphostrophe(input[linePointer][pointer + i])) {
                pointer += i;
                return { stringToToken[substr], substr, linePointer, pointer };
            }
        }
    }
    
    if (input[linePointer][pointer] == '"') {
        int startPointer = pointer;
        ++pointer;
        while (pointer < input[linePointer].size() and input[linePointer][pointer] != '"') ++pointer;
        ++pointer;
        return { StringLiteral, input[linePointer].substr(startPointer, pointer - startPointer), linePointer, pointer };
    }
    
    if (isNum(input[linePointer][pointer])) {
        int startPointer = pointer;
        while (pointer < input[linePointer].size() and isNum(input[linePointer][pointer])) ++pointer;
        if (input[linePointer][pointer] == '.' and pointer < input[linePointer].size() and isNum(input[linePointer][pointer + 1])) {
            ++pointer;
            while (pointer < input[linePointer].size() and isNum(input[linePointer][pointer])) ++pointer;
        }
        return { NumConstant, input[linePointer].substr(startPointer, pointer - startPointer), linePointer, pointer };
    }
    
    if (isAlpha(input[linePointer][pointer])) {
        int startPointer = pointer;
        while (pointer < input[linePointer].size() and isAlphaNumUnderscoreAphostrophe(input[linePointer][pointer])) ++pointer;
        return { Identifier, input[linePointer].substr(startPointer, pointer - startPointer), linePointer, pointer };
    }
}

void getAllTokens(std::vector<std::string> inputIn) {
    tokens.clear();
    linePointer = 0;
    pointer = 0;
    
    input = inputIn;
    TokenType currentToken = nextToken();
    tokens.push_back(currentToken);
    while (currentToken.token != EOF_Token) {
        currentToken = nextToken();
        tokens.push_back(currentToken);
    }
}

std::vector<TokenType> getTokens() { return tokens; }

}
