#include <iostream>
#include <fstream>
#include <utility>
#include <map>

#define FAILED pointer = startPointer; return NULL; delete node;
#define SUCCEED return node;
#define IS_MATCH temp != NULL
#define IS_MATCH_NODE node != NULL
#define MATCH_FAILED temp == NULL
#define MATCH_FAILED_NODE node == NULL
#define CURRENT_TOKEN_INC *(pointer++)
#define SKIP_NEW_LINE while (expect(Lexer::NewLine)) ++pointer;
#define POINTER_TYPE std::vector<Lexer::TokenType>::iterator

bool showStackTrace = false;
bool dumpAST = false;
bool dumpTokens = false;
int traceDepth = 0;

bool isNum(char c) { return c >= '0' and c <= '9'; }
bool isAlpha(char c) { return (c >= 'a' and c <= 'z') or (c >= 'A' and c <= 'Z'); }
bool isAlphaNumUnderscoreAphostrophe(char c) { return isNum(c) or isAlpha(c) or c == '_' or c == '\''; }

bool isIdentifierChar(char c) { return isAlphaNumUnderscoreAphostrophe(c); }

std::vector<std::string> readFile(std::string filename) {
    std::ifstream file(filename);
    std::vector<std::string> lines;
    std::string line;
    
    if (file.is_open()) {
        while (std::getline(file, line)) {
            lines.push_back(line);
        }
        file.close();
    } else {
        std::cerr << "Unable to open file" << std::endl;
    }
    
    return lines;
}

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
    Plus,
    Minus,
    Star,
    Slash,
    BSlashBSlash,
    LChevron,
    RChevron,
    LChevronEqual,
    RChevronEqual,
    ExclamationEqual,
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
    EOF_Token
};

struct TokenType {
    Token token;
    std::string value;
    int lineNo;
    int charNo;
};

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
    { "+",                   Plus },
    { "-",                   Minus },
    { "*",                   Star },
    { "/",                   Slash },
    { "\\",                  BSlashBSlash },
    { "<",                   LChevron },
    { ">",                   RChevron },
    { "<=",                  LChevronEqual },
    { ">=",                  RChevronEqual },
    { "!=",                  ExclamationEqual },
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
};

std::map<Token, std::string> tokenToString {
    { If,                    "If" },
    { Then,                  "Then" },
    { Else,                  "Else" },
    { Let,                   "Let" },
    { In,                    "In" },
    { Where,                 "Where" },
    { Case,                  "Case" },
    { Of,                    "Of" },
    { Data,                  "Data" },
    { Type,                  "Type" },
    { Class,                 "Class" },
    { Instance,              "Instance" },
    { Do,                    "Do" },
    { Return,                "Return" },
    { Module,                "Module" },
    { Import,                "Import" },
    { RBracket,              "RBracket" },
    { LBracket,              "LBracket" },
    { LSquareBracket,        "LSquareBracket" },
    { RSquareBracket,        "RSquareBracket" },
    { LBrace,                "LBrace" },
    { RBrace,                "RBrace" },
    { Comma,                 "Comma" },
    { Colon,                 "Colon" },
    { ColonColon,            "ColonColon" },
    { Semicolon,             "Semicolon" },
    { LArrow,                "LArrow" },
    { RArrow,                "RArrow" },
    { Identifier,            "Identifier" },
    { Equal,                 "Equal" },
    { Plus,                  "Plus" },
    { Minus,                 "Minus" },
    { Star,                  "Star" },
    { Slash,                 "Slash" },
    { BSlashBSlash,          "BSlashBSlash" },
    { LChevron,              "LChevron" },
    { RChevron,              "RChevron" },
    { LChevronEqual,         "LChevronEqual" },
    { RChevronEqual,         "RChevronEqual" },
    { ExclamationEqual,      "ExclamationEqual" },
    { EqualEqual,            "EqualEqual" },
    { SlashEqual,            "SlashEqual" },
    { PlusPlus,              "PlusPlus" },
    { AmpersandAmpersand,    "AmpersandAmpersand" },
    { BarBar,                "BarBar" },
    { Dot,                   "Dot" },
    { DotDot,                "DotDot" },
    { RChevronRChevronEqual, "RChevronRChevronEqual" },
    { NumConstant,           "NumConstant" },
    { StringLiteral,         "StringLiteral" },
    { CharLiteral,           "CharLiteral" },
    { String,                "String" },
    { Int,                   "Int" },
    { Integer,               "Integer" },
    { Float,                 "Float" },
    { Double,                "Double" },
    { Char,                  "Char" },
    { Bool,                  "Bool"},
    { Just,                  "Just" },
    { Nothing,               "Nothing" },
    { Wildcard,              "Wildcard" },
    { Unit,                  "Unit" },
    { Maybe,                 "Maybe" },
    { Either,                "Either" },
    { Guard,                 "Guard" },
    { Return,                "Return" },
    { NewLine,               "NewLine" },
    { True,                  "True" },
    { False,                 "False" },
    { Bar,                   "Bar" },
    { Apostrophe,            "Apostrophe" },
    { Dollar,                "$" },
    { Otherwise,             "otherwise" },
    { EOF_Token,             "EOF"}
};

std::vector<std::string> input;
std::vector<TokenType> tokens;
int linePointer = 0;
int pointer = 0;
int longestString = 8;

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
            pointer += i;
            return { stringToToken[substr], substr, linePointer, pointer };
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

};

namespace SyntaxAnalyser {

enum NonTerminal {
    Program,
    Module,
    ModuleName,
    ImportStmt,
    TypeDecl,
    FuncDecl,
    ClassDecl,
    InstanceDecl,
    DataDecl,
    Pattern,
    Expression,
    Type,
    InfixExpr,
    IfExpr,
    LetExpr,
    CaseExpr,
    LambdaExpr,
    FunctionApp,
    Literal,
    TuplePattern,
    ConstructorPattern,
    ListPattern,
    LiteralPattern,
    SimpleType,
    FunctionType,
    TupleType,
    ListType,
    TypeVar,
    ConstructorType,
    LetDecl,
    BindPattern,
    TypeName,
    ClassName,
    Operand,
    TypeSignature,
    Equation,
    UnitPattern,
    DoStmt,
    BindingStmt,
    GuardStmt,
    ActionStmt,
    ReturnStmt,
    FunctionCall,
    Operator,
    List,
    ListConcatPattern,
    Tuple,
    ListRange,
    ListComprehension,
    GuardExpr,
    WhereClause,
    GuardList,
    OtherwiseGuard,
};

std::map<NonTerminal, std::string> nonTerminalToString {
    { Program,            "Program" },
    { Module,             "Module" },
    { ModuleName,         "ModuleName" },
    { ImportStmt,         "ImportStmt" },
    { TypeDecl,           "TypeDecl" },
    { FuncDecl,           "FuncDecl" },
    { ClassDecl,          "ClassDecl" },
    { InstanceDecl,       "InstanceDecl" },
    { DataDecl,           "DataDecl" },
    { Pattern,            "Pattern" },
    { Expression,         "Expression" },
    { Type,               "Type" },
    { InfixExpr,          "InfixExpr" },
    { IfExpr,             "IfExpr" },
    { LetExpr,            "LetExpr" },
    { CaseExpr,           "CaseExpr" },
    { LambdaExpr,         "LambdaExpr" },
    { FunctionApp,        "FunctionApp" },
    { Literal,            "Literal" },
    { ConstructorPattern, "ConstructorPattern"},
    { TuplePattern,       "TuplePattern" },
    { ListPattern,        "ListPattern" },
    { SimpleType,         "SimpleType" },
    { FunctionType,       "FunctionType" },
    { TupleType,          "TupleType" },
    { ListType,           "ListType" },
    { TypeVar,            "TypeVar" },
    { ConstructorType,    "ConstructorType" },
    { LetDecl,            "LetDecl" },
    { BindPattern,        "BindPattern" },
    { TypeName,           "TypeName" },
    { ClassName,          "ClassName" },
    { Operand,            "Operand" },
    { TypeSignature,      "TypeSignature" },
    { Equation,           "Equation" },
    { UnitPattern,        "UnitPattern" },
    { DoStmt,             "DoStmt" },
    { BindingStmt,        "BindingStmt" },
    { GuardStmt,          "GuardStmt" },
    { ActionStmt,         "ActionStmt" },
    { ReturnStmt,         "ReturnStmt" },
    { FunctionCall,       "FunctionCall" },
    { Operator,           "Operator" },
    { List,               "List" },
    { ListConcatPattern,  "ListConcatPattern" },
    { Tuple,              "Tuple" },
    { ListRange,          "ListRange" },
    { ListComprehension,  "ListComprehension" },
    { GuardExpr,          "GuardExpr" },
    { WhereClause,        "WhereClause" },
    { GuardList,          "GuardList" },
    { OtherwiseGuard,     "OtherwiseGuard" },
};

std::vector<Lexer::Token> defaultTypes = {
    Lexer::String,
    Lexer::Int,
    Lexer::Integer,
    Lexer::Float,
    Lexer::Double,
    Lexer::Char,
    Lexer::Bool
};

std::vector<std::string> createdTypes;
std::vector<std::string> createdClasses;

std::map<std::string, int> functionArguementsNo;

std::vector<Lexer::Token> typeConstructors = {
    Lexer::Maybe,
    Lexer::Either,
    Lexer::Just,
    Lexer::Nothing,
};

std::vector<std::string> createdTypeConstructors = { "IO" };

std::vector<Lexer::Token> operatorsPrecedence = {
    Lexer::Star,
    Lexer::Slash,
    Lexer::Plus,
    Lexer::Minus,
    Lexer::PlusPlus,
    Lexer::Colon,
    Lexer::EqualEqual,
    Lexer::ExclamationEqual,
    Lexer::LChevron,
    Lexer::RChevron,
    Lexer::LChevronEqual,
    Lexer::RChevronEqual,
    Lexer::AmpersandAmpersand,
    Lexer::BarBar,
};

int getOperatorPrecedence(Lexer::Token token) {
    return std::find(operatorsPrecedence.begin(), operatorsPrecedence.end(), token) - operatorsPrecedence.begin();
}

// DEBUG FUCNTION

void printNTokens(POINTER_TYPE pointer, int n) {
    for (int i = 0; i < n; ++i) std::cout << (pointer + i)->value << " ";
    std::cout << std::endl;
}

class Node {
public:
    ~Node() {
        for (int i = 0; i < children.size(); ++i) delete children[i];
    }
    
    NonTerminal nonTerminal;
    Lexer::TokenType token;
    std::vector<Node*> children;
    
    void print(int depth) {
        for (int i = 0; i < depth; ++i) std::cout << "  ";
        std::cout << "\e[0;36m" << nonTerminalToString[nonTerminal];
        if (token.value != "") std::cout << "\e[0;33m " << Lexer::tokenToString[token.token] << "\e[0;35m " << token.value;
        std::cout << "\e[0;37m" << std::endl;
        
        for (int i = 0; i < children.size(); ++i) children[i]->print(depth + 1);
    }
};

Node* root;
std::vector<Lexer::TokenType> tokens;
POINTER_TYPE pointer;

bool expect(Lexer::Token token) {
    if (pointer < tokens.end()) return pointer->token == token;
    return false;
}

std::map<POINTER_TYPE, std::map<std::string, char>> checkMap;

int loopMax = 1;

bool debug = false;

bool loopChecker(std::string input) {
    if (debug) std::cout << "Parsing: " << input << std::endl;
        
    if (checkMap.count(pointer) and checkMap[pointer].count(input)) {
        if (checkMap[pointer][input] < loopMax) {
            ++checkMap[pointer][input];
            return false;
        }
        else return true;
    }
    else {
        checkMap[pointer][input] = 1;
        return false;
    }
}

void voidShenanigans(POINTER_TYPE startPointer) {
    for (POINTER_TYPE i = startPointer; i <= pointer; ++i) {
        if (checkMap.count(i)) checkMap.erase(i);
    }
}

Node* retryWithBrackets(Node* (*originalFunction)()) {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ Pattern });
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::LBracket)) { FAILED }
    ++pointer;
        
    node = originalFunction();
    if (MATCH_FAILED_NODE) { FAILED }
    
    if (!expect(Lexer::RBracket)) { FAILED }
    ++pointer;
    
    return node;
}

Node* constructorPatternParse();
Node* functionCallParse();

Node* typeNameParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (std::find(createdTypes.begin(), createdTypes.end(), pointer->value) != createdTypes.end() or std::find(defaultTypes.begin(), defaultTypes.end(), pointer->token) != defaultTypes.end() or std::find(createdClasses.begin(), createdClasses.end(), pointer->value) != createdClasses.end()) {
        std::cout << pointer->value << " has already been defined as a type, type constructor or class or is default" << std::endl;
        FAILED;
    }
    
    createdTypes.push_back(pointer->value);
    node = new Node({ TypeName, CURRENT_TOKEN_INC });
    SUCCEED;
}

Node* classNameParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (std::find(createdTypes.begin(), createdTypes.end(), pointer->value) != createdTypes.end() or std::find(defaultTypes.begin(), defaultTypes.end(), pointer->token) != defaultTypes.end() or std::find(createdClasses.begin(), createdClasses.end(), pointer->value) != createdClasses.end()) {
        std::cout << pointer->value << " has already been defined as a type or class or is default" << std::endl;
        FAILED;
    }
    
    createdTypes.push_back(pointer->value);
    node = new Node({ ClassName, CURRENT_TOKEN_INC });
    SUCCEED;
}

Node* typeParse();

Node* tupleTypeParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ Tuple, *pointer });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::LBracket)) { FAILED }
    ++pointer;
    
    temp = typeParse();
    if (MATCH_FAILED) { FAILED }
    
    while (IS_MATCH) {
        node->children.push_back(temp);
        if (!expect(Lexer::Comma)) break;
        ++pointer;
        temp = typeParse();
        
    }
    
    if (!expect(Lexer::RBracket)) { FAILED }
    ++pointer;
    
    SUCCEED
}

Node* listTypeParse() {

    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ List, *pointer });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::LSquareBracket)) { FAILED }
    ++pointer;
    
    temp = typeParse();
    if (MATCH_FAILED) { FAILED }
    
    node->children.push_back(temp);
    
    if (!expect(Lexer::RSquareBracket)) { FAILED }
    ++pointer;
    
    SUCCEED
}

Node* typeParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    node = tupleTypeParse();
    if (IS_MATCH_NODE) { SUCCEED }
    
    node = listTypeParse();
    if (IS_MATCH_NODE) { SUCCEED }
    
    node = constructorPatternParse();
    if (IS_MATCH_NODE) { SUCCEED }
    
    if (expect(Lexer::Identifier)) {
        if (std::find(createdTypes.begin(), createdTypes.end(), pointer->value) != createdTypes.end()) {
            node = new Node({ Type, CURRENT_TOKEN_INC });
            
            SUCCEED;
        }
        FAILED;
    }
    
    if (std::find(defaultTypes.begin(), defaultTypes.end(), pointer->token) != defaultTypes.end()) {
        node = new Node({ TypeName, CURRENT_TOKEN_INC });
        
        SUCCEED
    }
}

Node* operatorParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (std::find(operatorsPrecedence.begin(), operatorsPrecedence.end(), pointer->token) != operatorsPrecedence.end()) {
        node = new Node({ Operator, CURRENT_TOKEN_INC });
        SUCCEED
    }
    
    FAILED
}

Node* expressionParse();
Node* patternParse();
Node* listPatternParse();

Node* operandParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;
    Node* temp;

    if (loopChecker(__func__)) { FAILED }
    
    temp = functionCallParse();
    if (IS_MATCH) {
        node = new Node({ Operand });
        node->children.push_back(temp);
        
        SUCCEED
    }
    
    // remmeber to check it isnt a type
    if (expect(Lexer::Identifier) or
        expect(Lexer::NumConstant) or
        expect(Lexer::StringLiteral) or
        expect(Lexer::CharLiteral) or
        expect(Lexer::True) or
        expect(Lexer::False) or
        expect(Lexer::Wildcard)) {
        node = new Node({ Operand, CURRENT_TOKEN_INC });
        
        SUCCEED
    }
    
    temp = patternParse();
    if (IS_MATCH) {
        node = new Node({ Operand });
        node->children.push_back(temp);
        
        SUCCEED
    }
    
    //node = retryWithBrackets(patternParse);
    //if (IS_MATCH_NODE) { SUCCEED }
        
    FAILED;
}

Node* constructorPatternParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (std::find(typeConstructors.begin(), typeConstructors.end(), pointer->token) == typeConstructors.end() and std::find(createdTypeConstructors.begin(), createdTypeConstructors.end(), pointer->value) == createdTypeConstructors.end()) { FAILED }
    node = new Node({ ConstructorPattern, CURRENT_TOKEN_INC });
    
    if (node->token.token == Lexer::Nothing) SUCCEED
        
    temp = patternParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);

    SUCCEED
}

Node* tuplePatternParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ TuplePattern, *pointer });
    Node* temp;

    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::LBracket)) { FAILED }
    ++pointer;
    
    temp = patternParse();
    if (MATCH_FAILED) { FAILED }
    
    while (IS_MATCH) {
        node->children.push_back(temp);
        if (!expect(Lexer::Comma)) break;
        ++pointer;
        temp = patternParse();
    }
    
    
    if (node->children.size() < 2) { FAILED }
    
    if (!expect(Lexer::RBracket)) { FAILED }
    ++pointer;
    
    SUCCEED
}

Node* listPatternParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ ListPattern, *pointer });
    Node* temp;

    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::LSquareBracket)) { FAILED }
    ++pointer;
    
    temp = patternParse();
    
    if (IS_MATCH and expect(Lexer::DotDot)) {
        ++pointer;
        
        Node* newNode = new Node({ ListRange });
        node->children.push_back(newNode);
        node = newNode;
        
        node->children.push_back(temp);
        
        temp = patternParse();
        if (MATCH_FAILED) {
            //voidShenanigans(startPointer);
            FAILED;
        }
        node->children.push_back(temp);
        
        if (!expect(Lexer::RSquareBracket)) {
            //voidShenanigans(startPointer);
            FAILED
        }
        ++pointer;
        
        SUCCEED
    }
    
    while (IS_MATCH) {
        node->children.push_back(temp);
        if (!expect(Lexer::Comma)) break;
        ++pointer;
        temp = patternParse();
    }
    
    if (!expect(Lexer::RSquareBracket)) {
        voidShenanigans(startPointer);
        FAILED
    }
    ++pointer;
    
    SUCCEED
}

Node* unitPatternParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::Unit)) { FAILED }
    node = new Node({ UnitPattern, CURRENT_TOKEN_INC });
    
    SUCCEED
}

Node* infixExprParse();
Node* listComprehensionParse();

Node* patternParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;

    if (loopChecker(__func__)) { FAILED }
    
    node = infixExprParse();
    if (IS_MATCH_NODE) { SUCCEED }
    
    node = constructorPatternParse();
    if (IS_MATCH_NODE) { SUCCEED }
   
    node = tuplePatternParse();
    if (IS_MATCH_NODE) { SUCCEED }
   
    node = listPatternParse();
    if (IS_MATCH_NODE) { SUCCEED }
    
    node = listComprehensionParse();
    if (IS_MATCH_NODE) { SUCCEED }
    
    node = unitPatternParse();
    if (IS_MATCH_NODE) { SUCCEED }
    
    //node = operandParse();
    //if (IS_MATCH_NODE) { SUCCEED }
    
    //node = retryWithBrackets(patternParse);
    //if (IS_MATCH_NODE) { SUCCEED }
    
    FAILED
}

Node* declerationParse();

Node* ifExprParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ IfExpr });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::If)) { FAILED }
    ++pointer;
    
    temp = expressionParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    if (!expect(Lexer::Then)) { FAILED }
    ++pointer;
    
    temp = expressionParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    if (!expect(Lexer::Else)) { FAILED }
    ++pointer;
    
    temp = expressionParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    SUCCEED;
}

Node* letExprParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ LetExpr });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::Let)) { FAILED }
    ++pointer;
    temp = declerationParse();
    
    if (MATCH_FAILED) { FAILED }
    while (IS_MATCH) {
        node->children.push_back(temp);
        temp = declerationParse();
    }
    
    if (!expect(Lexer::In)) { FAILED }
    ++pointer;
    
    temp = expressionParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    SUCCEED
}

Node* lambdaExprParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::BSlashBSlash)) { FAILED }
    
    temp = patternParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    if (!expect(Lexer::RArrow)) { FAILED }
    
    temp = expressionParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    SUCCEED
}

Node* caseExprParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;
    Node* temp;
    Node* temp2 = new Node();
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::Case)) { FAILED }
    
    temp = expressionParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    if (!expect(Lexer::Of)) { FAILED }
    
    
    temp = patternParse();
    if (MATCH_FAILED) { FAILED }
    temp2->children.push_back(temp);
    
    if (!expect(Lexer::RArrow)) { FAILED }
    
    temp = expressionParse();
    if (MATCH_FAILED) { FAILED }
    temp2->children.push_back(temp);
    
    while (MATCH_FAILED) {
        node->children.push_back(temp2);
        temp = patternParse();
        if (MATCH_FAILED) { FAILED }
        temp2->children.push_back(temp);
        
        if (!expect(Lexer::RArrow)) { FAILED }
        
        temp = expressionParse();
        if (MATCH_FAILED) { FAILED }
        temp2->children.push_back(temp);
    }
        
    SUCCEED
}

Node* infixExprParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;
    Node* temp;
    
    // in case the first operand is also an infix but this could go badly, oh no
    //if (loopChecker(__func__)) { FAILED }
    
    std::vector<Node*> tokens = {};
    
    int bracketCount = 0;
    
    temp = operandParse();
    while (expect(Lexer::LBracket) and MATCH_FAILED) {
        ++bracketCount;
        tokens.push_back(new Node({ Operator, CURRENT_TOKEN_INC }));
        temp = operandParse();
    }
    
    if (MATCH_FAILED) { FAILED }
    
    tokens.push_back(temp);
    while (IS_MATCH) {
        temp = operatorParse();
        
        while (expect(Lexer::LBracket) and MATCH_FAILED) {
            ++bracketCount;
            tokens.push_back(new Node({ Operator, CURRENT_TOKEN_INC }));
            temp = operatorParse();
        }
        
        if (MATCH_FAILED) break;
        
        tokens.push_back(temp);
        temp = operandParse();
        tokens.push_back(temp);
        
        while (bracketCount > 0 and expect(Lexer::RBracket) and MATCH_FAILED) {
            --bracketCount;
            tokens.push_back(new Node({ Operator, CURRENT_TOKEN_INC }));
            temp = operatorParse();
        }
    }
    
    // Just incase dont think that it needs it, might actually be wrong think
    while (bracketCount > 0 and expect(Lexer::RBracket)) {
        --bracketCount;
        tokens.push_back(new Node({ Operator, CURRENT_TOKEN_INC }));
    }
    
    if (tokens.size() == 1) return tokens[0];
    
    std::vector<Node*> stack;
    std::vector<Node*> postfix;
    
    for (int i = 0; i < tokens.size(); ++i) {
        switch (tokens[i]->nonTerminal) {
            case Operator:
                if (tokens[i]->token.token == Lexer::LBracket) stack.push_back(tokens[i]);
                else if (tokens[i]->token.token == Lexer::RBracket) {
                    while (stack.size() > 0 and stack.back()->token.token != Lexer::LBracket and stack.back()->nonTerminal == Operator) {
                        stack.back()->children.push_back(postfix[postfix.size() - 2]);
                        stack.back()->children.push_back(postfix.back());
                        postfix.pop_back();
                        postfix.pop_back();
                        postfix.push_back(stack.back());
                        stack.pop_back();
                    }
                    if (stack.size() > 0) stack.pop_back();
                }
                else {
                    while (stack.size() > 0 and stack.back()->nonTerminal == Operator and getOperatorPrecedence(stack.back()->token.token) < getOperatorPrecedence(tokens[i]->token.token)) {
                        stack.back()->children.push_back(postfix[postfix.size() - 2]);
                        stack.back()->children.push_back(postfix.back());
                        postfix.pop_back();
                        postfix.pop_back();
                        postfix.push_back(stack.back());
                        stack.pop_back();
                    }
                    stack.push_back(tokens[i]);
                }
                break;
                
            case Operand:
                postfix.push_back(tokens[i]);
                break;
        }
    }

    while (stack.size() > 0) {
        if (stack.back()->nonTerminal == Operator) {
            if (stack.back()->token.token == Lexer::LBracket or stack.back()->token.token == Lexer::RBracket) {
                voidShenanigans(startPointer);
                FAILED
            }
            stack.back()->children.push_back(postfix[postfix.size() - 2]);
            stack.back()->children.push_back(postfix.back());
            postfix.pop_back();
            postfix.pop_back();
            postfix.push_back(stack.back());
            stack.pop_back();
        }
        else throw std::runtime_error("Invalid infix expr (operand in stack)");
    }
    
    if (postfix.size() != 1) std::runtime_error("Invalid infix expr (postfix size is not 0)");
    
    node = postfix[0];
    
    SUCCEED
}

Node *bindingParse();

Node *qualifierParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;
    
    node = bindingParse();
    if (IS_MATCH_NODE) {
        SUCCEED
    }
    
    node = infixExprParse();
    if (IS_MATCH_NODE) {
        SUCCEED
    }
    
    FAILED
}

Node* listComprehensionParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ ListComprehension });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::LSquareBracket)) { FAILED }
    ++pointer;
    
    // Parse output expression
    temp = patternParse();
    
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);

    if (!expect(Lexer::Bar)) { FAILED }
    ++pointer;
    
    temp = qualifierParse();
    if (MATCH_FAILED) { FAILED }
    while (IS_MATCH) {
        node->children.push_back(temp);
        
        if (!expect(Lexer::Comma)) break;
        ++pointer;
        
        temp = qualifierParse();
    }
    
    if (!expect(Lexer::RSquareBracket)) { FAILED }
    ++pointer;
    
    SUCCEED
}

Node* expressionParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ Expression });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    temp = ifExprParse();
    if (IS_MATCH) {
        node->children.push_back(temp);

        SUCCEED
    }
    
    temp = letExprParse();
    if (IS_MATCH) {
        node->children.push_back(temp);

        SUCCEED
    }
    
    temp = lambdaExprParse();
    if (IS_MATCH) {
        node->children.push_back(temp);

        SUCCEED
    }
    
    temp = caseExprParse();
    if (IS_MATCH) {
        node->children.push_back(temp);

        SUCCEED
    }
    
    temp = infixExprParse();
    if (IS_MATCH) {
        node->children.push_back(temp);
            
        SUCCEED
    }
    
    /*temp = listComprehensionParse();
    if (IS_MATCH) {
        node->children.push_back(temp);
        
        SUCCEED
    }*/
    
    node = retryWithBrackets(patternParse);
    if (IS_MATCH_NODE) { SUCCEED }
    
    FAILED
}

Node* typeSignatureParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ TypeSignature });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }

    if (!expect(Lexer::ColonColon)) { FAILED }
    CURRENT_TOKEN_INC;
    
    temp = typeParse();
    while (IS_MATCH) {
        node->children.push_back(temp);
        if (!expect(Lexer::RArrow)) break;
        CURRENT_TOKEN_INC;
        temp = typeParse();
    }
    SUCCEED
}

Node* functionCallParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;
    
    if (expect(Lexer::Identifier)) {
        
        if (loopChecker(__func__)) { FAILED }

        if (!functionArguementsNo.count(pointer->value)) { FAILED }
        
        int totalArguements = functionArguementsNo[pointer->value];
        
        node = new Node({ FunctionCall, CURRENT_TOKEN_INC });
        Node* temp;
        int argNo = 0;
        while (IS_MATCH and argNo < totalArguements) {
            ++argNo;
            temp = operandParse();
            if (IS_MATCH) node->children.push_back(temp);
        }
        
        if (totalArguements != argNo) { FAILED }
    }
    else {
        node = new Node({ FunctionCall });
        Node* temp = operandParse();
        if (MATCH_FAILED) { FAILED }
        node->children.push_back(temp);
        
        if (!expect(Lexer::Apostrophe)) { FAILED }
        ++pointer;
        if (!expect(Lexer::Identifier)) { FAILED }
        
        node->token = CURRENT_TOKEN_INC;
        node->token.value = node->token.value.substr(0, node->token.value.size() - 1);
        std::string identifier = node->token.value;
        
        if (!functionArguementsNo.count(identifier)) { FAILED }
        int totalArguements = functionArguementsNo[identifier];
        
        if (totalArguements != 2) { FAILED }
        
        temp = operandParse();
        if (MATCH_FAILED) { FAILED }
        
        node->children.push_back(temp);
    }
    
    SUCCEED
}

Node* letExprDoParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ LetExpr });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::Let)) { FAILED }
    CURRENT_TOKEN_INC;
    
    temp = patternParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    if (!expect(Lexer::Equal)) { FAILED }
    CURRENT_TOKEN_INC;
    
    temp = expressionParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    SUCCEED
}

Node* bindingParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ BindingStmt });
    Node* temp;

    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::Identifier)) { FAILED }
    node->children.push_back(new Node({ Operand, CURRENT_TOKEN_INC }));
    
    if (!expect(Lexer::LArrow)) { FAILED }
    CURRENT_TOKEN_INC;
    
    temp = patternParse();
    if (MATCH_FAILED) { FAILED }
        
    node->children.push_back(temp);
    
    //if (!expect(Lexer::Identifier)) { FAILED }
    //node->children.push_back(new Node({ Operand, (pointer++)->token }));
    
    SUCCEED
}

Node* guardParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ GuardStmt });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::Guard)) { FAILED }
    
    temp = expressionParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    SUCCEED
}

Node* actionParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ ActionStmt });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    temp = functionCallParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    SUCCEED
}

Node* returnParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ ReturnStmt });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::Return)) { FAILED }
    CURRENT_TOKEN_INC;
    
    temp = patternParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    SUCCEED
}

Node* monadParse() {
    SKIP_NEW_LINE
    
    POINTER_TYPE startPointer = pointer;
    Node* node;
    
    if (loopChecker(__func__)) { FAILED }
    
    node = letExprDoParse();
    if (IS_MATCH_NODE) { SUCCEED }
    
    node = bindingParse();
    if (IS_MATCH_NODE) { SUCCEED }
    
    node = guardParse();
    if (IS_MATCH_NODE) { SUCCEED }
    
    node = actionParse();
    if (IS_MATCH_NODE) { SUCCEED }
    
    SUCCEED
}

Node* doParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ DoStmt });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::Do)) { FAILED }
    CURRENT_TOKEN_INC;
    
    temp = monadParse();
    while (IS_MATCH) {
        node->children.push_back(temp);
        temp = monadParse();
    }
    
    SUCCEED
}

Node* whereClauseParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ WhereClause });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::Where)) { FAILED }
    ++pointer;
    
    temp = declerationParse();
    while (IS_MATCH) {
        node->children.push_back(temp);
        temp = declerationParse();
    }
    
    SUCCEED
}

Node* guardExprParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ GuardExpr });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::Bar)) { FAILED }
    ++pointer;
    
    temp = expressionParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);

    if (!expect(Lexer::Equal)) { FAILED }
    ++pointer;
    
    temp = expressionParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    SUCCEED
}

Node* guardListParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ GuardList });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }

    temp = guardExprParse();
    if (MATCH_FAILED) { FAILED }
    while (IS_MATCH) {
        node->children.push_back(temp);
        temp = guardExprParse();
    }
    
    if (expect(Lexer::Bar)) {
        ++pointer;
        if (!expect(Lexer::Otherwise)) { FAILED }
        ++pointer;
        
        if (!expect(Lexer::Equal)) { FAILED }
        ++pointer;
        
        temp = expressionParse();
        if (MATCH_FAILED) { FAILED }
        
        Node* otherwiseNode = new Node({ OtherwiseGuard });
        otherwiseNode->children.push_back(temp);
        node->children.push_back(otherwiseNode);
    }
    
    temp = whereClauseParse();
    if (IS_MATCH) {
        node->children.push_back(temp);
    }
    
    SUCCEED
}

Node* equationParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ Equation });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }

    temp = operandParse();
    if (MATCH_FAILED) temp = patternParse();
    while (IS_MATCH) {
        node->children.push_back(temp);
        temp = operandParse();
        if (MATCH_FAILED) temp = patternParse();
    }
    
    temp = guardListParse();
    if (IS_MATCH) {
        node->children.push_back(temp);
        SUCCEED
    }
    
    if (!expect(Lexer::Equal)) { FAILED }
    CURRENT_TOKEN_INC;
    
    temp = expressionParse();
    if (MATCH_FAILED) temp = doParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    SUCCEED
}

Node* functionDeclParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ FuncDecl });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::Identifier)) { FAILED }
    node->token = CURRENT_TOKEN_INC;
    
    temp = typeSignatureParse();
    if (IS_MATCH) {
        functionArguementsNo[node->token.value] = temp->children.size() - 1;
        node->children.push_back(temp);
        SUCCEED
    }
    
    temp = equationParse();
    if (IS_MATCH) {
        node->children.push_back(temp);
        SUCCEED
    }
    
    FAILED
}

Node* dataDeclParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ DataDecl });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::Data)) { FAILED }
    
    temp = constructorPatternParse();
    if (MATCH_FAILED) temp = typeNameParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    if (!expect(Lexer::Identifier)) { FAILED }
    node->children.push_back(new Node({ TypeVar, CURRENT_TOKEN_INC }));
    
    if (!expect(Lexer::Equal)) { FAILED }
    
    temp = expressionParse();
    node->children.push_back(temp);
    if (MATCH_FAILED) { FAILED }
    
    SUCCEED;
}

Node* typeDeclParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ TypeDecl });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::Type)) { FAILED }
    temp = typeNameParse();
    node->children.push_back(temp);
    if (MATCH_FAILED) { FAILED }
    if (!expect(Lexer::Equal)) { FAILED }
    temp = typeParse();
    node->children.push_back(temp);
    if (MATCH_FAILED) { FAILED }
    
    SUCCEED;
}

Node* classDeclParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ ClassDecl });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::Class)) { FAILED }
    
    temp = classNameParse();
    node->children.push_back(temp);
    if (MATCH_FAILED) { FAILED }
    
    if (!expect(Lexer::Identifier)) { FAILED }
    node->children.push_back(new Node({ TypeVar, CURRENT_TOKEN_INC }));
    
    if (!expect(Lexer::Where)) { FAILED }
    temp = functionDeclParse();
    while (IS_MATCH) {
        node->children.push_back(temp);
        temp = functionDeclParse();
    }
    
    SUCCEED;
}

Node* instanceDeclParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ ClassDecl });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::Instance)) { FAILED }
    
    temp = classNameParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    if (!expect(Lexer::Identifier)) { FAILED }
    node->children.push_back(new Node({ TypeVar, CURRENT_TOKEN_INC }));
    
    if (!expect(Lexer::Where)) { FAILED }
    temp = functionDeclParse();
    while (IS_MATCH) {
        node->children.push_back(temp);
        temp = functionDeclParse();
    }
    
    SUCCEED;
}

Node* importParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ ImportStmt });
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::Import)) { FAILED }
    CURRENT_TOKEN_INC;
    if (!expect(Lexer::Identifier)) { FAILED }
    node->token = *pointer;
    CURRENT_TOKEN_INC;
}

Node* declerationParse() {
    SKIP_NEW_LINE
    
    POINTER_TYPE startPointer = pointer;
    Node* node;
    
    if (loopChecker(__func__)) { FAILED }
    
    node = dataDeclParse();
    if (IS_MATCH_NODE) { SUCCEED }
    
    node = typeDeclParse();
    if (IS_MATCH_NODE) { SUCCEED }
    
    node = classDeclParse();
    if (IS_MATCH_NODE) { SUCCEED }
    
    node = instanceDeclParse();
    if (IS_MATCH_NODE) { SUCCEED }
    
    node = functionDeclParse();
    if (IS_MATCH_NODE) { SUCCEED }
        
    FAILED;
}

Node* moduleParse() {
    Node* node = new Node { Module };
    POINTER_TYPE startPointer = pointer;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (expect(Lexer::Module)) {
        CURRENT_TOKEN_INC;
        if (!expect(Lexer::Identifier)) { FAILED }
        node->children.push_back(new Node { ModuleName, *pointer });
        CURRENT_TOKEN_INC;
        if (!expect(Lexer::Where)) { FAILED }
        CURRENT_TOKEN_INC;
    }
    
    Node* temp = importParse();
    if (MATCH_FAILED) temp = declerationParse();
    while (IS_MATCH) {
        node->children.push_back(temp);
        temp = importParse();
        if (MATCH_FAILED) temp = declerationParse();
    }
    
    if (node->children.size() == 0) { FAILED }
    
    SUCCEED;
}

Node* programParse() {
    Node* node = new Node{ Program };
    
    Node* temp = moduleParse();
    while (IS_MATCH) {
        node->children.push_back(temp);
        temp = moduleParse();
    };
    
    SUCCEED
}

void printAST() { root->print(0); }

void parse(std::vector<Lexer::TokenType> input) {
    tokens = input;
    pointer = tokens.begin();
    root = programParse();
}

Node* getAST() { return root; }

}

namespace Executer {

enum Type {
    List,
    SmartList,
    Bool,
    Int,
    Integer,
    Float,
    Double,
    Char,
    Tuple,
    Void,
    Empty
};

std::map<Type, std::string> typeToString = {
    { List,      "List" },
    { SmartList, "SmartList"},
    { Bool,      "Bool" },
    { Int,       "Int" },
    { Integer,   "Integer" },
    { Float,     "Float" },
    { Double,    "Double" },
    { Char,      "Char" },
    { Tuple,     "Tuple" },
    { Void,      "Void" },
    { Empty,     "Empty" }
};

class HsklType {
public:
    ~HsklType() = default;
    
    Type type = Empty;
    
    virtual std::string toString() = 0;
    
    virtual std::shared_ptr<HsklType> operator==(HsklType& other) = 0;
    virtual std::shared_ptr<HsklType> operator>(HsklType& other) = 0;
    virtual std::shared_ptr<HsklType> operator<(HsklType& other) = 0;
    virtual std::shared_ptr<HsklType> operator>=(HsklType& other) = 0;
    virtual std::shared_ptr<HsklType> operator<=(HsklType& other) = 0;
    virtual std::shared_ptr<HsklType> operator!=(HsklType& other) = 0;
    virtual std::shared_ptr<HsklType> operator*(HsklType& other) = 0;
    virtual std::shared_ptr<HsklType> operator/(HsklType& other) = 0;
    virtual std::shared_ptr<HsklType> operator+(HsklType& other) = 0;
    virtual std::shared_ptr<HsklType> operator-(HsklType& other) = 0;
    virtual std::shared_ptr<HsklType> listConcat(HsklType& other) = 0;
    virtual std::shared_ptr<HsklType> singleListConcat(HsklType& other) = 0;
};

class HsklList : public HsklType {
public:
    std::vector<std::shared_ptr<HsklType>> value;
    
    HsklList(std::vector<std::shared_ptr<HsklType>> valueIn);
    
    std::string toString() override;

    std::shared_ptr<HsklType> operator==(HsklType& other) override;
    
    std::shared_ptr<HsklType> operator>(HsklType& other) override;
    
    std::shared_ptr<HsklType> operator<(HsklType& other) override;
    
    std::shared_ptr<HsklType> operator>=(HsklType& other) override;
    
    std::shared_ptr<HsklType> operator<=(HsklType& other) override;
    
    std::shared_ptr<HsklType> operator!=(HsklType& other) override;

    std::shared_ptr<HsklType> operator*(HsklType& other) override;

    std::shared_ptr<HsklType> operator/(HsklType& other) override;

    std::shared_ptr<HsklType> operator+(HsklType& other) override;

    std::shared_ptr<HsklType> operator-(HsklType& other) override;

    std::shared_ptr<HsklType> listConcat(HsklType& other) override;
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) override;
};

class HsklBool : public HsklType {
public:
    bool value;
    
    HsklBool(bool valueIn) {
        type = Bool;
        value = valueIn;
    }
    
    std::string toString() override {
        if (value) return "True";
        else return "False";
    }
    
    std::shared_ptr<HsklType> operator==(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value == otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator>(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value > otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator<(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value < otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator>=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value >= otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator<=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value <= otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator!=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value != otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator*(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value * otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator/(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value / otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator+(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value + otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator-(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value - otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on bool");
    }
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
            std::vector<std::shared_ptr<HsklType>> list = { std::make_shared<HsklBool>(value) };
            for (int i = 0; i < otherInt->value.size(); ++i) list.push_back(otherInt->value[i]);
            return std::make_shared<HsklList>(list);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
};

class HsklInt : public HsklType {
public:
    int value;
    
    HsklInt(int valueIn) {
        type = Int;
        value = valueIn;
    }
    
    std::string toString() override {
        return std::to_string(value);
    }
    
    std::shared_ptr<HsklType> operator==(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklBool>(value == otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator>(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklBool>(value > otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator<(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklBool>(value < otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator>=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklBool>(value >= otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator<=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklBool>(value < otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator!=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklBool>(value != otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator*(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklInt>(value * otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator/(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklInt>(value / otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator+(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklInt>(value + otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator-(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklInt>(value - otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on int");
    }
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
            std::vector<std::shared_ptr<HsklType>> list = { std::make_shared<HsklInt>(value) };
            for (int i = 0; i < otherInt->value.size(); ++i) list.push_back(otherInt->value[i]);
            return std::make_shared<HsklList>(list);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
};

class HsklInteger : public HsklType {
public:
    // should be infinite precision
    long value;
    
    HsklInteger(int valueIn) {
        type = Integer;
        value = valueIn;
    }
    
    std::string toString() override {
        return std::to_string(value);
    }
    
    std::shared_ptr<HsklType> operator==(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklBool>(value == otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator>(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklBool>(value > otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator<(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklBool>(value < otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator>=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklBool>(value >= otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator<=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklBool>(value <= otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator!=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklBool>(value != otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator*(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklInteger>(value * otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator/(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklInteger>(value / otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator+(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklInteger>(value + otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator-(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklInteger>(value - otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on integer");
    }
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
            std::vector<std::shared_ptr<HsklType>> list = {
                std::make_shared<HsklInteger>(value) };
            for (int i = 0; i < otherInt->value.size(); ++i) list.push_back(otherInt->value[i]);
            return std::make_shared<HsklList>(list);
        }
        std::cout << typeid(this).name() << std::endl;
        std::cout << toString() << std::endl;
        std::cout << typeid(other).name() << std::endl;
        std::cout << other.toString() << std::endl;
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
};

class HsklFloat : public HsklType {
public:
    float value;
    
    HsklFloat(float valueIn) {
        type = Float;
        value = valueIn;
    }
    
    std::string toString() override {
        return std::to_string(value);
    }
    
    std::shared_ptr<HsklType> operator==(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklBool>(value == otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator>(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklBool>(value > otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator<(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklBool>(value < otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator>=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklBool>(value >= otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator<=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklBool>(value <= otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator!=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklBool>(value != otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator*(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklFloat>(value * otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator/(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklFloat>(value / otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator+(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklFloat>(value + otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator-(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklFloat>(value - otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on float");
    }
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
            std::vector<std::shared_ptr<HsklType>> list = { std::make_shared<HsklFloat>(value) };
            for (int i = 0; i < otherInt->value.size(); ++i) list.push_back(otherInt->value[i]);
            return std::make_shared<HsklList>(list);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
};

class HsklDouble : public HsklType {
public:
    double value;
    
    HsklDouble(double valueIn) {
        type = Double;
        value = valueIn;
    }
    
    std::string toString() override {
        return std::to_string(value);
    }
    
    std::shared_ptr<HsklType> operator==(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklBool>(value == otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator>(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklBool>(value > otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator<(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklBool>(value < otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator>=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklBool>(value >= otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator<=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklBool>(value <= otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator!=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklBool>(value != otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator*(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklDouble>(value * otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator/(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklDouble>(value / otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator+(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklDouble>(value + otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator-(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklDouble>(value - otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on double");
    }
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
            std::vector<std::shared_ptr<HsklType>> list = { std::make_shared<HsklDouble>(value) };
            for (int i = 0; i < otherInt->value.size(); ++i) list.push_back(otherInt->value[i]);
            return std::make_shared<HsklList>(list);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
};

class HsklChar : public HsklType {
public:
    char value;
    
    HsklChar(char valueIn) {
        type = Char;
        value = valueIn;
    }
    
    std::string toString() override {
        std::string s(1, value);
        return s;
    }
    
    std::shared_ptr<HsklType> operator==(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklBool>(value == otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator>(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklBool>(value > otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator<(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklBool>(value < otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator>=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklBool>(value >= otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator<=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklBool>(value <= otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator!=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklBool>(value != otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator*(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklChar>(value * otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator/(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklChar>(value / otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator+(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklChar>(value + otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator-(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklChar>(value - otherInt->value);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on char");
    }
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
            std::vector<std::shared_ptr<HsklType>> list = { std::make_shared<HsklChar>(value) };
            for (int i = 0; i < otherInt->value.size(); ++i) list.push_back(otherInt->value[i]);
            return std::make_shared<HsklList>(list);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
};

class HsklTuple : public HsklType {
public:
    std::vector<std::shared_ptr<HsklType>> value;
    
    HsklTuple(std::vector<std::shared_ptr<HsklType>> valueIn) {
        type = Tuple;
        value = valueIn;
    }
    
    std::string toString() {
        std::string output = "(";
        
        if (value.size() > 0) output += value[0]->toString();
        for (int i = 1; i < value.size(); ++i) output += ", " + value[i]->toString();
        output += ")";
        
        return output;
    }
    
    std::shared_ptr<HsklType> operator==(HsklType& other){
        if (auto* otherInt = dynamic_cast<HsklTuple*>(&other)){
            if (value.size() != otherInt->value.size()) return std::make_shared<HsklBool>(false);
            std::vector<std::shared_ptr<HsklType>> list = value;
            for (int i = 0; i < value.size(); ++i) {
                auto condition = (*otherInt->value[i] != *value[i]);
                if (auto temp = std::dynamic_pointer_cast<HsklBool>(condition)) {
                    if (temp->value) return std::make_shared<HsklBool>(false);
                }
                else throw std::runtime_error("Something has gone weird with boolean expressions");
            }
            return std::make_shared<HsklBool>(true);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator>(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on tuple");
    }
    
    std::shared_ptr<HsklType> operator<(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on tuple");
    }
    
    std::shared_ptr<HsklType> operator>=(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on tuple");
    }
    
    std::shared_ptr<HsklType> operator<=(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on tuple");
    }
    
    std::shared_ptr<HsklType> operator!=(HsklType& other){
        if (auto* otherInt = dynamic_cast<HsklTuple*>(&other)){
            if (value.size() != otherInt->value.size()) return std::make_shared<HsklBool>(false);
            std::vector<std::shared_ptr<HsklType>> list = value;
            for (int i = 0; i < value.size(); ++i) {
                auto condition = (*otherInt->value[i] != *value[i]);
                if (auto temp = std::dynamic_pointer_cast<HsklBool>(condition)) {
                    if (temp->value) return std::make_shared<HsklBool>(true);
                }
                else throw std::runtime_error("Something has gone weird with boolean expressions");
            }
            return std::make_shared<HsklBool>(false);
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> operator*(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on tuple");
    }
    
    std::shared_ptr<HsklType> operator/(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on tuple");
    }
    
    std::shared_ptr<HsklType> operator+(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on tuple");
    }
    
    std::shared_ptr<HsklType> operator-(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on tuple");
    }
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on tuple");
    }
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) {
        throw std::runtime_error("Cannot perform operations on tuple");
    }
};

class HsklSmartList : public HsklType {
public:
    std::vector<std::pair<std::string, std::shared_ptr<HsklList>>> value;
    std::vector<SyntaxAnalyser::Node*> conditions;
    
    int frontPointer = 0;
    
    HsklSmartList(std::vector<std::pair<std::string, std::shared_ptr<HsklList>>> valueIn, std::vector<SyntaxAnalyser::Node*> conditionsIn) {
        type = SmartList;
        value = valueIn;
        conditions = conditionsIn;
    }
    
    std::shared_ptr<HsklType> operator[](int index){
        for (int i = 0; i < value.size(); ++i) {
            
        }
    }
    
    std::shared_ptr<HsklType> head() {
        // not sure which i prefer
        //return (*this)[frontPointer];
        return operator[](frontPointer);
    }
    
    std::shared_ptr<HsklSmartList> tail() {
        std::shared_ptr<HsklSmartList> temp = std::make_shared<HsklSmartList>(value, conditions);
        ++temp->frontPointer;
        return temp;
    }
    
    std::shared_ptr<HsklList> toList() {
        std::vector<std::shared_ptr<HsklType>> values;
        
        return std::make_shared<HsklList>(values);
    }
    
    std::string toString() {
        return toList()->toString();
    }
    
    std::shared_ptr<HsklType> operator==(HsklType& other){
        throw std::runtime_error("Cannot perform operations on smart list");
    }
    
    std::shared_ptr<HsklType> operator>(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on smart list");
    }
    
    std::shared_ptr<HsklType> operator<(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on smart list");
    }
    
    std::shared_ptr<HsklType> operator>=(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on smart list");
    }
    
    std::shared_ptr<HsklType> operator<=(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on smart list");
    }
    
    std::shared_ptr<HsklType> operator!=(HsklType& other){
        throw std::runtime_error("Cannot perform operations on smart list");
    }
    
    std::shared_ptr<HsklType> operator*(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on smart list");
    }
    
    std::shared_ptr<HsklType> operator/(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on smart list");
    }
    
    std::shared_ptr<HsklType> operator+(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on smart list");
    }
    
    std::shared_ptr<HsklType> operator-(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on smart list");
    }
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on smart list");
    }
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) {
        throw std::runtime_error("Cannot perform operations on smart list");
    }
};

HsklList::HsklList(std::vector<std::shared_ptr<HsklType>> valueIn) {
    type = List;
    value = valueIn;
}

std::string HsklList::toString() {
    std::string output;
    
    // If it is a list of chars then it treats it as a string not a normal list
    bool isChar = false;
    if (value.size() > 0) {
        //if (value[0]->type == Char) isChar = true;
        if (auto temp = std::dynamic_pointer_cast<HsklChar>(value[0])) isChar = true;
    }
    
    if (isChar) {
        output = "\"";
        for (int i = 0; i < value.size(); ++i) output += value[i]->toString();
        output += "\"";
    }
    else {
        output = "[";
        if (value.size() > 0) output += value[0]->toString();
        for (int i = 1; i < value.size(); ++i) output += ", " + value[i]->toString();
        output += "]";
    }
    
    return output;
}

std::shared_ptr<HsklType> HsklList::operator==(HsklType& other){
    if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
        if (value.size() != otherInt->value.size()) return std::make_shared<HsklBool>(false);
        std::vector<std::shared_ptr<HsklType>> list = value;
        for (int i = 0; i < value.size(); ++i) {
            auto condition = (*otherInt->value[i] != *value[i]);
            if (auto temp = std::dynamic_pointer_cast<HsklBool>(condition)) {
                if (temp->value) return std::make_shared<HsklBool>(false);
            }
            else throw std::runtime_error("Something has gone weird with boolean expressions");
        }
        return std::make_shared<HsklBool>(true);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklList::operator>(HsklType& other){
    throw std::runtime_error("Cannot perform operations on list");
}

std::shared_ptr<HsklType> HsklList::operator<(HsklType& other){
    throw std::runtime_error("Cannot perform operations on list");
}

std::shared_ptr<HsklType> HsklList::operator>=(HsklType& other){
    throw std::runtime_error("Cannot perform operations on list");
}

std::shared_ptr<HsklType> HsklList::operator<=(HsklType& other){
    throw std::runtime_error("Cannot perform operations on list");
}

std::shared_ptr<HsklType> HsklList::operator!=(HsklType& other){
    if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
        if (value.size() != otherInt->value.size()) return std::make_shared<HsklBool>(false);
        std::vector<std::shared_ptr<HsklType>> list = value;
        for (int i = 0; i < value.size(); ++i) {
            auto condition = (*otherInt->value[i] != *value[i]);
            if (auto temp = std::dynamic_pointer_cast<HsklBool>(condition)) {
                if (temp->value) return std::make_shared<HsklBool>(true);
            }
            else throw std::runtime_error("Something has gone weird with boolean expressions");
        }
        return std::make_shared<HsklBool>(false);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklList::operator*(HsklType& other){
    throw std::runtime_error("Cannot perform operations on list");
}

std::shared_ptr<HsklType> HsklList::operator/(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on list");
}

std::shared_ptr<HsklType> HsklList::operator+(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on list");
}

std::shared_ptr<HsklType> HsklList::operator-(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on list");
}

std::shared_ptr<HsklType> HsklList::listConcat(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
        std::vector<std::shared_ptr<HsklType>> list = value;
        for (int i = 0; i < otherInt->value.size(); ++i) list.push_back(otherInt->value[i]);
        return std::make_shared<HsklList>(list);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklList::singleListConcat(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
        std::vector<std::shared_ptr<HsklType>> list = value;
        for (int i = 0; i < otherInt->value.size(); ++i) list.push_back(otherInt->value[i]);
        return std::make_shared<HsklList>(list);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

class HsklVoid : public HsklType {
public:
    HsklVoid() { }
    
    Type type = Void;
    
    std::string toString() override {
        return "";
    }
    
    std::shared_ptr<HsklType> operator==(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on void");
    }
    
    std::shared_ptr<HsklType> operator>(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on void");
    }
    
    std::shared_ptr<HsklType> operator<(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on void");
    }
    
    std::shared_ptr<HsklType> operator>=(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on void");
    }
    
    std::shared_ptr<HsklType> operator<=(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on void");
    }
    
    std::shared_ptr<HsklType> operator!=(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on void");
    }
    
    std::shared_ptr<HsklType> operator*(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on void");
    }
    
    std::shared_ptr<HsklType> operator/(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on void");
    }
    
    std::shared_ptr<HsklType> operator+(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on void");
    }
    
    std::shared_ptr<HsklType> operator-(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on void");
    }
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on void");
    }
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on void");
    }
};

std::shared_ptr<HsklType> getTypeFromString(Lexer::Token token, std::string input) {
    if (token == Lexer::Integer or token == Lexer::Int or token == Lexer::NumConstant) {
        return std::make_shared<HsklInteger>(std::stoi(input));
    }
    if (token == Lexer::String or token == Lexer::StringLiteral) {
        std::vector<std::shared_ptr<HsklType>> strList;
        for (int i = 1; i < input.size() - 1; ++i) strList.push_back(std::make_shared<HsklChar>(input[i]));
        return std::make_shared<HsklList>(strList);
    }
    if (token == Lexer::CharLiteral) {
        return std::make_shared<HsklChar>(input[0]);
    }
    if (token == Lexer::True) return std::make_shared<HsklBool>(true);
    if (token == Lexer::False) return std::make_shared<HsklBool>(false);
    if (token == Lexer::LSquareBracket) {
        
    }
    if (token == Lexer::LBracket) {
        //std::vector<std::shared_ptr<HsklType>>
    }
    else throw std::runtime_error("failed to get type from string");
}

std::shared_ptr<HsklType> execute(SyntaxAnalyser::Node* node);

class HsklSymbol {
public:
    ~HsklSymbol() = default;
    
    std::string identifier;
    std::shared_ptr<HsklType> value;
    std::vector<SyntaxAnalyser::Node*> typeSignature;
    std::vector<SyntaxAnalyser::Node*> declarations;
    
    virtual std::shared_ptr<HsklType> getValue(std::vector<std::shared_ptr<HsklType>> arguements) = 0;
};

std::map<std::string, std::shared_ptr<HsklSymbol>> symbol_table;

std::vector<std::map<std::string, std::shared_ptr<HsklSymbol>>> scoped_symbol_table;

void enterScope() {
    std::map<std::string, std::shared_ptr<HsklSymbol>> temp;
    scoped_symbol_table.push_back(temp);
}

void exitScope() {
    scoped_symbol_table.pop_back();
}

class HsklVar : public HsklSymbol {
public:
    std::shared_ptr<HsklType> getValue(std::vector<std::shared_ptr<HsklType>> arguements) override {
        return value;
    }
};

std::shared_ptr<HsklVar> addSymbolVar(std::string identifier);

bool colonArguementParse(SyntaxAnalyser::Node* node, std::vector<std::shared_ptr<HsklType>> list) {
    std::shared_ptr<HsklVar> sym = addSymbolVar(node->children[0]->token.value);
    if (list.size() == 0) return false;
    sym->value = list[0];
    list.erase(list.begin());
    
    if (node->children[1]->token.token == Lexer::Identifier) {
        std::shared_ptr<HsklVar> sym = addSymbolVar(node->children[1]->token.value);
        sym->value = std::make_shared<HsklList>(list);
    }
    
    else if (node->children[1]->token.token == Lexer::Colon) {
        colonArguementParse(node->children[1], list);
    }
    
    return true;
}

std::shared_ptr<HsklType> copyType(std::shared_ptr<HsklType> type) {
    switch (type->type) {
        case List: {
            if (auto temp = std::dynamic_pointer_cast<HsklList>(type)) {
                return std::make_shared<HsklList>(temp->value);
            }
            else std::runtime_error("Wrong type");
        }
            
        case Bool: {
            if (auto temp = std::dynamic_pointer_cast<HsklBool>(type)) {
                return std::make_shared<HsklBool>(temp->value);
            }
            else std::runtime_error("Wrong type");
        }
            
        case Int: {
            if (auto temp = std::dynamic_pointer_cast<HsklInt>(type)) {
                return std::make_shared<HsklInt>(temp->value);
            }
            else std::runtime_error("Wrong type");
        }
            
        case Integer: {
            if (auto temp = std::dynamic_pointer_cast<HsklInteger>(type)) {
                return std::make_shared<HsklInteger>(temp->value);
            }
            else std::runtime_error("Wrong type");
        }
            
        case Float: {
            if (auto temp = std::dynamic_pointer_cast<HsklFloat>(type)) {
                return std::make_shared<HsklFloat>(temp->value);
            }
            else std::runtime_error("Wrong type");
        }
            
        case Double: {
            if (auto temp = std::dynamic_pointer_cast<HsklDouble>(type)) {
                return std::make_shared<HsklDouble>(temp->value);
            }
            else std::runtime_error("Wrong type");
        }
            
        case Char: {
            if (auto temp = std::dynamic_pointer_cast<HsklChar>(type)) {
                return std::make_shared<HsklChar>(temp->value);
            }
            else std::runtime_error("Wrong type");
        }
            
        case Tuple: {
            if (auto temp = std::dynamic_pointer_cast<HsklTuple>(type)) {
                return std::make_shared<HsklTuple>(temp->value);
            }
            else std::runtime_error("Wrong type");
        }
            
        case Void: {
            std::runtime_error("Wrong type");
        }
            
        case Empty: {
            std::runtime_error("Wrong type");
        }
    }
}

bool patternMatch(SyntaxAnalyser::Node* typeSignature, SyntaxAnalyser::Node* testArg, std::shared_ptr<HsklType> arg) {
    
    // TODO add another switch to make sure for proper type checking even though type checking is already alright probably
    
    switch (testArg->token.token) {
        case Lexer::Wildcard: {
            return true;
        }
            
        case Lexer::Identifier: {
            //std::shared_ptr<HsklVar> sym = addSymbolVar(testArg->token.value);
            std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
            sym->value = copyType(arg);
            scoped_symbol_table.back()[testArg->token.value] = sym;
            return true;
        }
            
        case Lexer::LSquareBracket: {
            if (auto argList = std::dynamic_pointer_cast<HsklList>(arg)) {
                if (argList->value.size() != testArg->children.size()) return false;
                
                for (int i = 0; i < testArg->children.size(); ++i) {
                    if (!patternMatch(typeSignature->children[0], testArg->children[i], copyType(argList->value[i]))) return false;
                }
                
                return true;
            }
            else throw std::runtime_error("Arguements provided is not a list");
        }
            
        case Lexer::LBracket: {
            if (auto argTuple = std::dynamic_pointer_cast<HsklTuple>(arg)) {
                if (argTuple->value.size() != testArg->children.size()) return false;
                
                for (int i = 0; i < testArg->children.size(); ++i) {
                    if (!patternMatch(typeSignature->children[0], testArg->children[i], copyType(argTuple->value[i]))) return false;
                }
                
                return true;
            }
            else throw std::runtime_error("Arguements provided is not a tuple");

        }
            
        case Lexer::Colon: {
            if (auto argList = std::dynamic_pointer_cast<HsklList>(arg)) {
                if (argList->value.size() == 0) return false;
                
                if (!patternMatch(typeSignature->children[0], testArg->children[0], copyType(argList->value[0]))) return false;
                
                argList->value.erase(argList->value.begin());
                
                if (patternMatch(typeSignature, testArg->children[1], copyType(argList))) return true;
            }
            else throw std::runtime_error("Arguements provided is not a list");
        }
            
        case Lexer::NumConstant:
        case Lexer::StringLiteral:
        case Lexer::CharLiteral:
        case Lexer::True:
        case Lexer::False: {
            std::shared_ptr<HsklType> compVar = getTypeFromString(typeSignature->token.token, testArg->token.value);
            std::shared_ptr<HsklType> condition = (*arg == *compVar);
            if (auto temp = std::dynamic_pointer_cast<HsklBool>(condition)) {
                if (temp->value) return true;
                else return false;
            }
            else throw std::runtime_error("Something has gone weird with boolean expressions");
        }
            
        default: {
            return patternMatch(typeSignature, testArg->children[0], copyType(arg));
        }
    }

    throw std::runtime_error("Pattern match error");
}

class HsklFunc : public HsklSymbol {
public:
    std::shared_ptr<HsklType> getValue(std::vector<std::shared_ptr<HsklType>> arguements) override {
        
        if (showStackTrace) {
            for (int i = 0; i < traceDepth; ++i) std::cout << "  ";
            ++traceDepth;
            std::cout << "\e[0;36m" << "Calling " << "\e[0;33m" << identifier << "\e[0;35m ";
            for (int i = 0; i < arguements.size(); ++i) {
                std::cout << arguements[i]->toString() << " ";
            }
            std::cout << "\e[0;37m" << std::endl;
        }
        
        if (declarations.size() == 0) throw std::runtime_error(identifier + " is not defined");
        if (arguements.size() != typeSignature.size() - 1) throw std::runtime_error(identifier + " expects " + std::to_string(typeSignature.size() - 1) + " arguements but got " + std::to_string(arguements.size()));
        
        int selectedDeclaration = 0;
        
        for (int i = 0; i < declarations.size(); ++i) {
            int count = 0;
            for (int j = 0; j < arguements.size(); ++j) {
                if (patternMatch(typeSignature[j], declarations[i]->children[j], arguements[j])) ++count;
                else break;
            }
            if (count == arguements.size()) {
                selectedDeclaration = i;
                break;
            }
        }
        
        if (identifier == "show") {
            return getTypeFromString(Lexer::String, "\"" + arguements[0]->toString() + "\"");
        }
        
        else if (identifier == "putStrLn") {
            if (auto str = std::dynamic_pointer_cast<HsklList>(arguements[0])) {
                for (int i = 0; i < str->value.size(); ++i) {
                    std::cout << str->value[i]->toString();
                }
                std::cout << std::endl;
            }
            else throw std::runtime_error("putStrLn expects a String input");
            return std::shared_ptr<HsklVoid>();
        
        }
        
        else if (identifier == "print") {
            std::cout << arguements[0]->toString() << std::endl;
            return std::shared_ptr<HsklVoid>();
        }
                
        else return execute(declarations[selectedDeclaration]->children.back());
    }
};

bool isSymbolDefined(std::string identifier) {
    for (int i = scoped_symbol_table.size() - 1; i >= 0; --i) {
        if (scoped_symbol_table[i].count(identifier)) return true;
    }
    return false;
}

bool isSymbolDefinedInScope(std::string identifier) {
    if (scoped_symbol_table.back().count(identifier)) return true;
    return false;
}

std::shared_ptr<HsklSymbol> getSymbol(std::string identifier) {
    for (int i = scoped_symbol_table.size() - 1; i >= 0; --i) {
        if (scoped_symbol_table[i].count(identifier)) return scoped_symbol_table[i][identifier];
    }
    throw std::runtime_error(identifier + " is not defined");
}

std::shared_ptr<HsklVar> addSymbolVar(std::string identifier) {
    if (isSymbolDefinedInScope(identifier)) throw std::runtime_error(identifier + " is already declared");
    std::shared_ptr<HsklVar> symbol = std::make_shared<HsklVar>();
    scoped_symbol_table.back()[identifier] = symbol;
    return symbol;
}

std::shared_ptr<HsklFunc> addSymbolFunc(std::string identifier) {
    if (isSymbolDefinedInScope(identifier)) throw std::runtime_error(identifier + " is already declared");
    std::shared_ptr<HsklFunc> symbol = std::make_shared<HsklFunc>();
    scoped_symbol_table.back()[identifier] = symbol;
    return symbol;
}

std::shared_ptr<HsklType> getHsklType(Lexer::Token token) {
    switch(token) {
        case Lexer::String: {
            std::shared_ptr<HsklList> type;
            return type;
        }
        case Lexer::Int: {
            std::shared_ptr<HsklInt> type;
            return type;
        }
        case Lexer::Integer: {
            std::shared_ptr<HsklInt> type;
            return type;
        }
        case Lexer::Float: {
            std::shared_ptr<HsklInt> type;
            return type;
        }
        case Lexer::Double: {
            std::shared_ptr<HsklInt> type;
            return type;
        }
        case Lexer::Char: {
            std::shared_ptr<HsklInt> type;
            return type;
        }
        case Lexer::Bool: {
            std::shared_ptr<HsklInt> type;
            return type;
        }
        case Lexer::LSquareBracket: {
            std::shared_ptr<HsklList> type;
            return type;
        }
        default: {
            std::cout << Lexer::tokenToString[token] << " is not a valid type" << std::endl;
        }
    }
}

std::vector<std::pair<std::string, std::vector<std::shared_ptr<HsklVar>>>> getAllListCombinations(std::vector<std::pair<std::string, std::shared_ptr<HsklList>>> lists) {
    std::vector<std::pair<std::string, std::vector<std::shared_ptr<HsklVar>>>> ret;
    
    if (lists.size() > 1) {
        std::vector<std::pair<std::string, std::shared_ptr<HsklList>>> listsCopy = lists;
        listsCopy.pop_back();
        
        std::vector<std::pair<std::string, std::vector<std::shared_ptr<HsklVar>>>> listsVars = getAllListCombinations(listsCopy);
        
        for (int i = 0; i < lists.size(); ++i) {
            std::vector<std::shared_ptr<HsklVar>> temp;
            ret.push_back(std::make_pair(lists[i].first, temp));
        }
        
        for (int i = 0; i < lists.back().second->value.size(); ++i) {
            std::shared_ptr<HsklVar> var = std::make_shared<HsklVar>();
            var->identifier = lists.back().first;
            var->value = lists.back().second->value[i];

            for (int j = 0; j < listsVars.size(); ++j) {
                ret[j].second.insert(ret[j].second.end(), listsVars[j].second.begin(), listsVars[j].second.end());
                
                for (int k = 0; k < listsVars[j].second.size(); ++k) {
                    ret.back().second.push_back(var);
                }
            }
        }
    }
    else {
        std::vector<std::shared_ptr<HsklVar>> coms;
        for (int i = 0; i < lists[0].second->value.size(); ++i) {
            std::shared_ptr<HsklVar> var = std::make_shared<HsklVar>();
            var->identifier = lists[0].first;
            var->value = lists[0].second->value[i];
            coms.push_back(var);
        }
        ret.push_back(std::make_pair(lists[0].first, coms));
    }
    
    return ret;
}

std::shared_ptr<HsklType> execute(SyntaxAnalyser::Node* node) {
    //std::cout << SyntaxAnalyser::nonTerminalToString[node->nonTerminal] << " " << node->token.value << std::endl;
    
    switch(node->nonTerminal) {
        case SyntaxAnalyser::Program: {
            for (int i = 0; i < node->children.size(); ++i) execute(node->children[i]);
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::Module: {
            for (int i = 0; i < node->children.size(); ++i) execute(node->children[i]);
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::ModuleName: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::ImportStmt: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::TypeDecl: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::FuncDecl: {
            if (node->children[0]->nonTerminal == SyntaxAnalyser::TypeSignature) {
                std::string symbolName = node->token.value;
                
                std::shared_ptr<HsklType> type;
                if (node->children[0]->children.size() > 1) {
                    if (node->children[0]->children.back()->nonTerminal == SyntaxAnalyser::TypeName) {
                        Lexer::Token symbolType = node->children[0]->children.back()->token.token;
                        type = getHsklType(symbolType);
                    }
                    else if (node->children[0]->children.back()->nonTerminal == SyntaxAnalyser::List) {
                        Lexer::Token symbolType = node->children[0]->children.back()->token.token;
                        type = getHsklType(symbolType);
                    }
                    else std::cout << "Function output type incorrect" << std::endl;
                }
                else { type = std::make_shared<HsklVoid>(); }
                
                std::shared_ptr<HsklFunc> symbol = addSymbolFunc(symbolName);
                
                symbol->value = type;
                symbol->typeSignature = node->children[0]->children;
                symbol->identifier = symbolName;
                
                symbol_table[node->token.value] = symbol;
                return std::shared_ptr<HsklVoid>();
            }
            else if (node->children[0]->nonTerminal == SyntaxAnalyser::Equation) {
                std::string symbolName = node->token.value;
                
                getSymbol(symbolName)->declarations.push_back(node->children[0]);
                return std::shared_ptr<HsklVoid>();
            }
            else {
                std::cout << SyntaxAnalyser::nonTerminalToString[node->children[0]->nonTerminal] << std::endl;
                std::cout << "Undefined AST" << std::endl;
            }
            break;
        }
            
        case SyntaxAnalyser::ClassDecl: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::InstanceDecl: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::DataDecl: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::Pattern: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::Expression: {
            return execute(node->children[0]);
        }
            
        case SyntaxAnalyser::Type: {
            return execute(node->children[0]);
        }
            
        case SyntaxAnalyser::InfixExpr: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::IfExpr: {
            std::shared_ptr<HsklType> condition = execute(node->children[0]);
            if (auto condConvt = std::dynamic_pointer_cast<HsklBool>(condition)) {
                if (condConvt->value) {
                    return execute(node->children[1]);
                }
                else return execute(node->children[2]);
            }
            else throw std::runtime_error("If condition does not evaluate to 0");
        }
            
        case SyntaxAnalyser::LetExpr: {
            std::string name = node->children[0]->token.value;
            
            std::shared_ptr<HsklVar> sym = addSymbolVar(name);
            sym->value = execute(node->children[1]);
            symbol_table[name] = sym;
            
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::CaseExpr: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::LambdaExpr: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::FunctionApp: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::Literal: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::TuplePattern: {
            std::vector<std::shared_ptr<HsklType>> list;
            for (int i = 0; i < node->children.size(); ++i) {
                list.push_back(execute(node->children[i]));
            }
            return std::make_shared<HsklTuple>(list);
        }
            
        case SyntaxAnalyser::ConstructorPattern: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::ListPattern: {
            // TODO dont like this change it at a later date
            if (node->children.size() == 1 and node->children[0]->nonTerminal == SyntaxAnalyser::ListRange) {
                return execute(node->children[0]);
            }
            
            std::vector<std::shared_ptr<HsklType>> list;
            for (int i = 0; i < node->children.size(); ++i) {
                list.push_back(execute(node->children[i]));
            }
            return std::make_shared<HsklList>(list);
        }
            
        case SyntaxAnalyser::LiteralPattern: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::SimpleType: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::FunctionType: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::TupleType: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::ListType: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::TypeVar: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::ConstructorType: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::LetDecl: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::BindPattern: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::TypeName: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::ClassName: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::Operand: {
            if (node->token.value.size() == 0) {
                return execute(node->children[0]);
            }
            if (node->token.token == Lexer::LSquareBracket) {
                std::vector<std::shared_ptr<HsklType>> list;
                for (int i = 0; i < node->children.size(); ++i) {
                    list.push_back(execute(node->children[i]));
                }
                return std::make_shared<HsklList>(list);
            }
            if (node->token.token == Lexer::Identifier) {
                std::vector<std::shared_ptr<HsklType>> arguements;
                
                for (int i = 0; i < node->children.size(); ++i) {
                    arguements.push_back(execute(node->children[i]));
                }

                return getSymbol(node->token.value)->getValue(arguements);
            }
            else {
                return getTypeFromString(node->token.token, node->token.value);
            }
        }
            
        case SyntaxAnalyser::TypeSignature: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::Equation: {
            return execute(node->children[0]);
        }
            
        case SyntaxAnalyser::UnitPattern: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::DoStmt: {
            for (int i = 0; i < node->children.size(); ++i) execute(node->children[i]);
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::BindingStmt: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::GuardStmt: {
            return std::shared_ptr<HsklVoid>();
        }
        
        case SyntaxAnalyser::ActionStmt: {
            return execute(node->children[0]);
        }
            
        case SyntaxAnalyser::ReturnStmt: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::FunctionCall: {
            enterScope();
            
            std::vector<std::shared_ptr<HsklType>> arguements;
            
            for (int i = 0; i < node->children.size(); ++i) {
                arguements.push_back(execute(node->children[i]));
            }
            
            std::shared_ptr<HsklType> rtrnVal = getSymbol(node->token.value)->getValue(arguements);
            
            if (showStackTrace) {
                --traceDepth;
                for (int i = 0; i < traceDepth; ++i) std::cout << "  ";
                if (rtrnVal) {
                    std::cout << "\e[0;36m" << "Return  " << "\e[0;33m" << getSymbol(node->token.value)->identifier << "\e[0;34m " << rtrnVal->toString() << "\e[0;37m" << std::endl;
                }
                else {
                    std::cout << "\e[0;36m" << "Return  " << "\e[0;33m" << getSymbol(node->token.value)->identifier << "\e[0;37m" << std::endl;
                }
            }
            
            exitScope();
            
            return rtrnVal;
        }
        
        case SyntaxAnalyser::Operator: {
            std::shared_ptr<HsklType> left = execute(node->children[0]);
            std::shared_ptr<HsklType> right = execute(node->children[1]);
            
            switch (node->token.token) {
                case Lexer::Star: {
                    return *left * *right;
                }
                    
                case Lexer::Slash: {
                    return *left / *right;
                }
                    
                case Lexer::Plus: {
                    return *left + *right;
                }
                    
                case Lexer::Minus: {
                    return *left - *right;
                }
                    
                case Lexer::LChevron: {
                    return *left < *right;
                }
                    
                case Lexer::RChevron: {
                    return *left > *right;
                }
                    
                case Lexer::LChevronEqual: {
                    return *left <= *right;
                }
                    
                case Lexer::RChevronEqual: {
                    return *left >= *right;
                }
                    
                case Lexer::ExclamationEqual: {
                    return *left != *right;
                }
                    
                case Lexer::EqualEqual: {
                    return *left == *right;
                }
                    
                case Lexer::PlusPlus: {
                    return left->listConcat(*right);
                }
                    
                case Lexer::Colon: {
                    return left->singleListConcat(*right);
                }
                    
                default: {
                    throw std::runtime_error("Invalid Operator");
                }
            }
        }
            
        case SyntaxAnalyser::List: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::Tuple: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::ListRange: {
            std::vector<std::shared_ptr<HsklType>> list;
            
            std::shared_ptr<HsklType> left = execute(node->children[0]);
            std::shared_ptr<HsklType> right = execute(node->children[1]);
            
            std::shared_ptr<HsklBool> cond = std::dynamic_pointer_cast<HsklBool>(*left < *right);
            
            for (std::shared_ptr<HsklType> i = left; cond->value; i = *i + *std::make_shared<HsklInteger>(1)) {
                list.push_back(i);
                cond = std::dynamic_pointer_cast<HsklBool>(*i < *right);
            }
            
            return std::make_shared<HsklList>(list);
        }
            
        case SyntaxAnalyser::ListComprehension: {
            std::vector<std::pair<std::string, std::shared_ptr<HsklList>>> lists;
            
            std::vector<SyntaxAnalyser::Node*> nodeQualifiers;
            
            for (int i = 1; i < node->children.size(); ++i) {
                switch (node->children[i]->nonTerminal) {
                    case SyntaxAnalyser::BindingStmt: {
                        std::string name = node->children[i]->children[0]->token.value;
                        
                        std::shared_ptr<HsklType> value = execute(node->children[i]->children[1]);
                        
                        if (auto valueList = std::dynamic_pointer_cast<HsklList>(value)) {
                            lists.push_back(std::make_pair(name, valueList));
                        }
                        else throw std::runtime_error("Should be list");
                        break;
                    }
                    case SyntaxAnalyser::Operand:
                    case SyntaxAnalyser::Operator: {
                        nodeQualifiers.push_back(node->children[i]);
                        break;
                    }
                }
            }
            
            //return std::make_shared<HsklSmartList>(lists, nodeQualifiers);
            
            std::vector<std::pair<std::string, std::vector<std::shared_ptr<HsklVar>>>> vars = getAllListCombinations(lists);
            
            std::vector<std::shared_ptr<HsklType>> retList;
            
            if (vars.size() > 0) {
                for (int i = 0; i < vars[0].second.size(); ++i) {
                    for (int j = 0; j < vars.size(); ++j) {
                        scoped_symbol_table.back()[vars[j].first] = vars[j].second[i];
                    }
                    
                    bool isAdd = true;
                    
                    for (int j = 0; j < nodeQualifiers.size(); ++j) {
                        std::shared_ptr<HsklType> cond = execute(nodeQualifiers[j]);
                        
                        if (auto condBool = std::dynamic_pointer_cast<HsklBool>(cond)) {
                            if (!condBool->value) {
                                isAdd = false;
                                break;
                            }
                        }
                        else throw std::runtime_error("List comprehension qualifier expression not returning bool");
                    }
                    
                    if (isAdd) retList.push_back(execute(node->children[0]));
                }
            }
            
            return std::make_shared<HsklList>(retList);
        }
    }
}

void run(SyntaxAnalyser::Node* node) {
    SyntaxAnalyser::checkMap.clear();
    execute(node);
}

void addStdFunctions() {
    enterScope();
    
    std::vector<std::string> lines = readFile("standard_functions.hs");
    Lexer::getAllTokens(lines);
    SyntaxAnalyser::parse(Lexer::getTokens());

    //SyntaxAnalyser::getAST()->print(0);
    
    Executer::run(SyntaxAnalyser::getAST());
}

void runWithStdFuncs(SyntaxAnalyser::Node* node) {
    execute(node);
    
    if (!symbol_table.count("main")) throw std::runtime_error("Main function not defined");
    
    symbol_table["main"]->getValue({});
}

}

int main(int argc, char* argv[]) {
    std::string filename;
    
    if (argc != 2) {
        for (int i = 1; i < argc; ++i) {
            if (argv[i][0] == '-') {
                std::string arg = std::string(argv[i]);
                
                if (arg == "-trace") {
                    showStackTrace = true;
                }
                else if (arg == "-ast") {
                    dumpAST = true;
                }
                else if (arg == "-tokens") {
                    dumpTokens = true;
                }
            }
            else {
                filename = argv[i];
            }
        }
        //std::cout << "Shouldnt be more than one arguement being the filename";
        //return 1;
    }
    else {
        filename = argv[1];
    }
    
    Executer::addStdFunctions();
    
    std::vector<std::string> lines = readFile(filename);
    Lexer::getAllTokens(lines);
    
    if (dumpTokens) {
        for (int i = 0; i < Lexer::getTokens().size(); ++i) std::cout << "\e[0;33m" << Lexer::tokenToString[Lexer::getTokens()[i].token] << " \e[0;35m" << Lexer::getTokens()[i].value << "\e[0;37m" << std::endl;
    }
    
    SyntaxAnalyser::parse(Lexer::getTokens());
    
    if (dumpAST) SyntaxAnalyser::printAST();
    
    std::cout << std::endl << "Output: " << std::endl;
    Executer::runWithStdFuncs(SyntaxAnalyser::getAST());
}
