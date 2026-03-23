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
    RChevronRChevronEqual,
    NumConstant,
    StringLiteral,
    String,
    Int,
    Integer,
    Float,
    Double,
    Char,
    Bool,
    Just,
    Nothing,
    Underscore,
    Unit,
    Maybe,
    Either,
    Guard,
    NewLine,
    True,
    False,
    EOF_Token
};

struct TokenType {
    Token token;
    std::string value;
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
    { "<",                   LChevronEqual },
    { ">",                   RChevronEqual },
    { "<=",                  LChevronEqual },
    { ">=",                  RChevronEqual },
    { "!=",                  ExclamationEqual },
    { "==",                  EqualEqual },
    { "/=",                  SlashEqual },
    { "++",                  PlusPlus },
    { "&&",                  AmpersandAmpersand },
    { "||",                  BarBar },
    { ".",                   Dot },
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
    { "_",                   Underscore },
    { "True",                True },
    { "False",               False },
    { "guard",               Guard },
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
    { RChevronRChevronEqual, "RChevronRChevronEqual" },
    { NumConstant,           "NumConstant" },
    { StringLiteral,         "StringLiteral" },
    { String,                "String" },
    { Int,                   "Int" },
    { Integer,               "Integer" },
    { Float,                 "Float" },
    { Double,                "Double" },
    { Char,                  "Char" },
    { Bool,                  "Bool"},
    { Just,                  "Just" },
    { Nothing,               "Nothing" },
    { Underscore,            "Underscore" },
    { Unit,                  "Unit" },
    { Maybe,                 "Maybe" },
    { Either,                "Either" },
    { Guard,                 "Guard" },
    { Return,                "Return" },
    { NewLine,               "NewLine" },
    { True,                  "True" },
    { False,                 "False" },
    { EOF_Token,             "EOF"}
};

std::vector<std::string> input;
std::vector<TokenType> tokens;
int linePointer = 0;
int pointer = 0;
int longestString = 8;

TokenType nextToken() {
    if (linePointer < input.size() and pointer == input[linePointer].size()) {
        ++linePointer;
        pointer = 0;
        return { NewLine };
    }
    if (linePointer == input.size()) return { EOF_Token };
    
    while (input[linePointer][pointer] == ' ') ++pointer;
    if (linePointer < input.size() and pointer + 1 < input[linePointer].size() and input[linePointer].substr(pointer, 2) == "--") {
        ++linePointer;
        pointer = 0;
        return { NewLine };
    }
    if (linePointer == input.size()) return { EOF_Token };
    
    int length = longestString;
    if (pointer + length > input[linePointer].size()) {
        length = input[linePointer].size() - pointer;
    }
    
    for (int i = length; i > 0; --i) {
        std::string substr = input[linePointer].substr(pointer, i);
        if (stringToToken.count(substr)) {
            pointer += i;
            return { stringToToken[substr], substr };
        }
    }
    
    if (input[linePointer][pointer] == '"') {
        int startPointer = pointer;
        ++pointer;
        while (pointer < input[linePointer].size() and input[linePointer][pointer] != '"') ++pointer;
        ++pointer;
        return { StringLiteral, input[linePointer].substr(startPointer, pointer - startPointer) };
    }
    
    if (isNum(input[linePointer][pointer])) {
        int startPointer = pointer;
        while (pointer < input[linePointer].size() and isNum(input[linePointer][pointer])) ++pointer;
        return { NumConstant, input[linePointer].substr(startPointer, pointer - startPointer) };
    }
    
    if (isAlpha(input[linePointer][pointer])) {
        int startPointer = pointer;
        while (pointer < input[linePointer].size() and isAlphaNumUnderscoreAphostrophe(input[linePointer][pointer])) ++pointer;
        return { Identifier, input[linePointer].substr(startPointer, pointer - startPointer) };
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
    ListConcatPattern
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
    { ListConcatPattern,  "ListConcatPattern" }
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
};

int getOperatorPrecedence(Lexer::Token token) {
    return std::find(operatorsPrecedence.begin(), operatorsPrecedence.end(), token) - operatorsPrecedence.begin();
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
        std::cout << nonTerminalToString[nonTerminal];
        if (token.value != "") std::cout << " " << Lexer::tokenToString[token.token] << " " << token.value;
        std::cout << std::endl;
        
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

std::map<POINTER_TYPE, std::map<std::string, bool>> checkMap;

bool loopChecker(std::string input) {
    bool ret = checkMap.count(pointer) and checkMap[pointer].count(input);
    checkMap[pointer][input] = true;
    return ret;
}

Node* constructorPatternParse();
Node* functionCallParse();

Node* typeNameParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;
    
    if (loopChecker("typeNameParse")) { FAILED }
    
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
    
    if (loopChecker("classNameParse")) { FAILED }
    
    if (std::find(createdTypes.begin(), createdTypes.end(), pointer->value) != createdTypes.end() or std::find(defaultTypes.begin(), defaultTypes.end(), pointer->token) != defaultTypes.end() or std::find(createdClasses.begin(), createdClasses.end(), pointer->value) != createdClasses.end()) {
        std::cout << pointer->value << " has already been defined as a type or class or is default" << std::endl;
        FAILED;
    }
    
    createdTypes.push_back(pointer->value);
    node = new Node({ ClassName, CURRENT_TOKEN_INC });
    SUCCEED;
}

Node* typeParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;
    
    if (loopChecker("typeParse")) { FAILED }
    
    bool isList = expect(Lexer::LSquareBracket);
    if (isList) ++pointer;
        
    Node* temp = constructorPatternParse();
    if (IS_MATCH) {
        node = new Node({ Type, pointer->token });
        node->children.push_back(temp);
        
        if (isList) {
            Node* temp = node;
            node = new Node({ List, { Lexer::LSquareBracket, "[" } });
            node->children.push_back(temp);
            
            if (expect(Lexer::RSquareBracket)) CURRENT_TOKEN_INC;
            else { FAILED }
        }
        
        SUCCEED
    }
    
    if (expect(Lexer::Identifier)) {
        if (std::find(createdTypes.begin(), createdTypes.end(), pointer->value) != createdTypes.end()) {
            node = new Node({ Type, CURRENT_TOKEN_INC });
            
            if (isList) {
                Node* temp = node;
                node = new Node({ List, { Lexer::LSquareBracket, "[" } });
                node->children.push_back(temp);
                
                if (expect(Lexer::RSquareBracket)) CURRENT_TOKEN_INC;
                else { FAILED }
            }
            
            SUCCEED;
        }
        FAILED;
    }
    
    if (std::find(defaultTypes.begin(), defaultTypes.end(), pointer->token) != defaultTypes.end()) {
        node = new Node({ TypeName, CURRENT_TOKEN_INC });
        
        if (isList) {
            Node* temp = node;
            node = new Node({ List, { Lexer::LSquareBracket, "[" } });
            node->children.push_back(temp);
            
            if (expect(Lexer::RSquareBracket)) CURRENT_TOKEN_INC;
            else { FAILED }
        }
        
        SUCCEED
    }
}

Node* operatorParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;
    
    if (loopChecker("operatorParse")) { FAILED }
    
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
    
    if (loopChecker("operandParse")) { FAILED }
    
    bool inBracket = expect(Lexer::LBracket);
    if (inBracket) ++pointer;
    
    temp = functionCallParse();
    if (IS_MATCH) {
        node = new Node({ Operand });
        node->children.push_back(temp);
        if (inBracket) {
            if (expect(Lexer::RBracket)) CURRENT_TOKEN_INC;
            else { FAILED }
        }
        SUCCEED
    }
    
    // remmeber to check it isnt a type
    if (expect(Lexer::Identifier) or
        expect(Lexer::NumConstant) or
        expect(Lexer::StringLiteral) or
        expect(Lexer::True) or
        expect(Lexer::False)) {
        node = new Node({ Operand, CURRENT_TOKEN_INC });
        if (inBracket) {
            if (expect(Lexer::RBracket)) CURRENT_TOKEN_INC;
            else { FAILED }
        }
        SUCCEED
    }
    
    temp = listPatternParse();
    if (IS_MATCH) {
        node = new Node({ Operand, { Lexer::LSquareBracket } });
        node->children.push_back(temp);
        if (inBracket) {
            if (expect(Lexer::RBracket)) CURRENT_TOKEN_INC;
            else { FAILED }
        }
        SUCCEED
    }
        
    FAILED;
}

Node* constructorPatternParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;
    Node* temp;
    
    if (loopChecker("constructorPatternParse")) { FAILED }
    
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
    Node* node = new Node({ TuplePattern });
    Node* temp;
    
    if (loopChecker("tuplePatternParse")) { FAILED }
    
    if (!expect(Lexer::LBracket)) { FAILED }
    ++pointer;
    
    temp = patternParse();
    if (MATCH_FAILED) { FAILED }
    
    while (IS_MATCH) {
        node->children.push_back(temp);
        if (!expect(Lexer::Comma)) break;
        temp = patternParse();
    }
    
    if (!expect(Lexer::RBracket)) { FAILED }
        
    SUCCEED
}

Node* listPatternParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ List, pointer->token });
    Node* temp;
    
    if (loopChecker("listPatternParse")) { FAILED }
    
    if (!expect(Lexer::LSquareBracket)) { FAILED }
    ++pointer;
    
    temp = patternParse();
    while (IS_MATCH) {
        node->children.push_back(temp);
        if (!expect(Lexer::Comma)) break;
        ++pointer;
        temp = patternParse();
    }
    
    if (!expect(Lexer::RSquareBracket)) { FAILED }
    ++pointer;
        
    SUCCEED
}

Node* unitPatternParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;
    
    if (loopChecker("unitPatternParse")) { FAILED }
    
    if (!expect(Lexer::Unit)) { FAILED }
    node = new Node({ UnitPattern, CURRENT_TOKEN_INC });
    
    SUCCEED
}

Node* infixExprParse();

Node* patternParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ Pattern });
    
    if (loopChecker("patternParse")) { FAILED }
    
    bool inBracket = expect(Lexer::LBracket);
    if (inBracket) ++pointer;
    
    node = constructorPatternParse();
    if (IS_MATCH_NODE) {
        if (inBracket) {
            if (expect(Lexer::RBracket)) CURRENT_TOKEN_INC;
            else { FAILED }
        }
        
        SUCCEED
    }
    
    node = tuplePatternParse();
    if (IS_MATCH_NODE) {
        if (inBracket) {
            if (expect(Lexer::RBracket)) CURRENT_TOKEN_INC;
            else { FAILED }
        }
        SUCCEED
    }
    
    node = listPatternParse();
    if (IS_MATCH_NODE) {
        if (inBracket) {
            if (expect(Lexer::RBracket)) CURRENT_TOKEN_INC;
            else { FAILED }
        }
        SUCCEED
    }
    
    node = unitPatternParse();
    if (IS_MATCH_NODE) {
        if (inBracket) {
            if (expect(Lexer::RBracket)) CURRENT_TOKEN_INC;
            else { FAILED }
        }
        SUCCEED
    }
    
    if (inBracket) {
        node = infixExprParse();
        if (IS_MATCH_NODE) {
            if (inBracket) {
                if (expect(Lexer::RBracket)) CURRENT_TOKEN_INC;
                else { FAILED }
            }
            SUCCEED
        }
    }
    
    node = operandParse();
    if (IS_MATCH_NODE) {
        if (inBracket) {
            if (expect(Lexer::RBracket)) CURRENT_TOKEN_INC;
            else { FAILED }
        }
        SUCCEED
    }
    
    FAILED
}

Node* declerationParse();

Node* ifExprParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ IfExpr });
    Node* temp;
    
    if (loopChecker("ifExprParse")) { FAILED }
    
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
    
    if (loopChecker("letExprParse")) { FAILED }
    
    if (!expect(Lexer::Let)) { FAILED }
    
    temp = declerationParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    if (!expect(Lexer::In)) { FAILED }
    
    temp = expressionParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    SUCCEED
}

Node* lambdaExprParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;
    Node* temp;
    
    if (loopChecker("lambdaExprParse")) { FAILED }
    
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
    
    if (loopChecker("caseExprParse")) { FAILED }
    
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
    
    if (loopChecker("infixExprParse")) { FAILED }
    
    std::vector<Node*> tokens = {};
    
    temp = operandParse();
    if (MATCH_FAILED) { FAILED }
    tokens.push_back(temp);
    while (IS_MATCH) {
        temp = operatorParse();
        if (MATCH_FAILED) break;
        tokens.push_back(temp);
        temp = operandParse();
        tokens.push_back(temp);
    }
    
    std::vector<Node*> stack;
    std::vector<Node*> postfix;
    
    for (int i = 0; i < tokens.size(); ++i) {
        switch (tokens[i]->nonTerminal) {
            case Operator:
                if (tokens[i]->token.token == Lexer::LBracket) stack.push_back(tokens[i]);
                else if (tokens[i]->token.token == Lexer::RBracket) {
                    while (stack.size() > 0 and tokens[i]->token.token != Lexer::LBracket and stack.back()->nonTerminal == Operand) {
                        stack.back()->children.push_back(postfix[postfix.size() - 2]);
                        stack.back()->children.push_back(postfix.back());
                        postfix.pop_back();
                        postfix.pop_back() ;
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

Node* expressionParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ Expression });
    Node* temp;
    
    if (loopChecker("expressionParse")) { FAILED }
    
    bool inBracket = expect(Lexer::LBracket);
    if (inBracket) ++pointer;
    
    temp = ifExprParse();
    if (IS_MATCH) {
        node->children.push_back(temp);
        if (inBracket) {
            if (expect(Lexer::RBracket)) CURRENT_TOKEN_INC;
            else { FAILED }
        }
        SUCCEED
    }
    
    temp = letExprParse();
    if (IS_MATCH) {
        node->children.push_back(temp);
        if (inBracket) {
            if (expect(Lexer::RBracket)) CURRENT_TOKEN_INC;
            else { FAILED }
        }
        SUCCEED
    }
    
    temp = lambdaExprParse();
    if (IS_MATCH) {
        node->children.push_back(temp);
        if (inBracket) {
            if (expect(Lexer::RBracket)) CURRENT_TOKEN_INC;
            else { FAILED }
        }
        SUCCEED
    }
    
    temp = caseExprParse();
    if (IS_MATCH) {
        node->children.push_back(temp);
        if (inBracket) {
            if (expect(Lexer::RBracket)) CURRENT_TOKEN_INC;
            else { FAILED }
        }
        SUCCEED
    }
    
    temp = caseExprParse();
    if (IS_MATCH) {
        node->children.push_back(temp);
        if (inBracket) {
            if (expect(Lexer::RBracket)) CURRENT_TOKEN_INC;
            else { FAILED }
        }
        SUCCEED
    }
    
    temp = infixExprParse();
    if (IS_MATCH) {
        node->children.push_back(temp);
        if (inBracket) {
            if (expect(Lexer::RBracket)) CURRENT_TOKEN_INC;
            else { FAILED }
        }
        SUCCEED
    }
    
    FAILED
}

Node* typeSignatureParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ TypeSignature });
    Node* temp;
    
    if (loopChecker("typeSignatureParse")) { FAILED }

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
    if (!expect(Lexer::Identifier)) { FAILED }
    
    if (loopChecker("functionCallParse")) { FAILED }
    
    if (!functionArguementsNo.count(pointer->value)) { FAILED }
    
    int totalArguements = functionArguementsNo[pointer->value];
    
    node = new Node({ FunctionCall, CURRENT_TOKEN_INC });
    
    Node* temp = patternParse();
    int argNo = 0;
    while (IS_MATCH and argNo < totalArguements) {
        ++argNo;
        node->children.push_back(temp);
        temp = patternParse();
    }
    
    if (totalArguements != argNo) { FAILED }
    
    SUCCEED
}

Node* letExprDoParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ LetExpr });
    Node* temp;
    
    if (loopChecker("letExprDoParse")) { FAILED }
    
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
    
    if (loopChecker("bindingParse")) { FAILED }
    
    if (!expect(Lexer::Identifier)) { FAILED }
    node->children.push_back(new Node({ Operand, (pointer++)->token }));
    
    if (!expect(Lexer::LArrow)) { FAILED }
    CURRENT_TOKEN_INC;
    
    if (!expect(Lexer::Identifier)) { FAILED }
    node->children.push_back(new Node({ Operand, (pointer++)->token }));
    
    SUCCEED
}

Node* guardParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ GuardStmt });
    Node* temp;
    
    if (loopChecker("guardParse")) { FAILED }
    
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
    
    if (loopChecker("actionParse")) { FAILED }
    
    temp = functionCallParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    SUCCEED
}

Node* returnParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ ReturnStmt });
    Node* temp;
    
    if (loopChecker("returnParse")) { FAILED }
    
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
    
    if (loopChecker("monadParse")) { FAILED }
    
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
    
    if (loopChecker("doParse")) { FAILED }
    
    if (!expect(Lexer::Do)) { FAILED }
    CURRENT_TOKEN_INC;
    
    temp = monadParse();
    while (IS_MATCH) {
        node->children.push_back(temp);
        temp = monadParse();
    }
    
    SUCCEED
}

Node* equationParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ Equation });
    Node* temp;
    
    if (loopChecker("equationParse")) { FAILED }
    
    temp = operandParse();
    if (MATCH_FAILED)  temp = patternParse();
    while (IS_MATCH) {
        node->children.push_back(temp);
        temp = operandParse();
        if (MATCH_FAILED)  temp = patternParse();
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

    if (loopChecker("functionDeclParse")) { FAILED }
    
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
    
    if (loopChecker("dataDeclParse")) { FAILED }
    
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
    
    if (loopChecker("typeDeclParse")) { FAILED }
    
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
    
    if (loopChecker("classDeclParse")) { FAILED }
    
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
    
    if (loopChecker("instanceDeclParse")) { FAILED }
    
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
    
    if (loopChecker("importParse")) { FAILED }
    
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
    
    if (loopChecker("declerationParse")) { FAILED }
    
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
    
    if (loopChecker("moduleParse")) { FAILED }
    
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
    Bool,
    Int,
    Integer,
    Float,
    Double,
    Char,
    Tuple,
    Void
};

class HsklType {
public:
    ~HsklType() = default;
    
    Type type;
    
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
    Type type = List;
    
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
    Type type = Bool;
    
    HsklBool(bool valueIn) { value = valueIn; }
    
    std::string toString() override {
        if (value) return "True";
        else return "False";
    }
    
    std::shared_ptr<HsklType> operator==(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value == otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator>(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value > otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator<(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value < otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator>=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value >= otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator<=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value <= otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator!=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value != otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator*(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value * otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator/(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value / otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator+(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value + otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator-(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
            return std::make_shared<HsklBool>(value - otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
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
        throw std::runtime_error("Type mismatch");
    }
};

class HsklInt : public HsklType {
public:
    int value;
    Type type = Int;
    
    HsklInt(int valueIn) { value = valueIn; }
    
    std::string toString() override {
        return std::to_string(value);
    }
    
    std::shared_ptr<HsklType> operator==(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklBool>(value == otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator>(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklBool>(value > otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator<(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklBool>(value < otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator>=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklBool>(value >= otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator<=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklBool>(value < otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator!=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklBool>(value != otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator*(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklInt>(value * otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator/(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklInt>(value / otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator+(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklInt>(value + otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator-(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklInt>(value - otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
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
        throw std::runtime_error("Type mismatch");
    }
};

class HsklInteger : public HsklType {
public:
    // should be infinite precision
    long value;
    Type type = Integer;
    
    HsklInteger(int valueIn) { value = valueIn; }
    
    std::string toString() override {
        return std::to_string(value);
    }
    
    std::shared_ptr<HsklType> operator==(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklBool>(value == otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator>(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklBool>(value > otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator<(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklBool>(value < otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator>=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklBool>(value >= otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator<=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklBool>(value <= otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator!=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklBool>(value != otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator*(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklInteger>(value * otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator/(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklInteger>(value / otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator+(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklInteger>(value + otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator-(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklInteger>(value - otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on integer");
    }
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
            std::vector<std::shared_ptr<HsklType>> list = { std::make_shared<HsklInteger>(value) };
            for (int i = 0; i < otherInt->value.size(); ++i) list.push_back(otherInt->value[i]);
            return std::make_shared<HsklList>(list);
        }
        throw std::runtime_error("Type mismatch");
    }
};

class HsklFloat : public HsklType {
public:
    float value;
    Type type = Float;
    
    HsklFloat(float valueIn) { value = valueIn; }
    
    std::string toString() override {
        return std::to_string(value);
    }
    
    std::shared_ptr<HsklType> operator==(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklBool>(value == otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator>(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklBool>(value > otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator<(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklBool>(value < otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator>=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklBool>(value >= otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator<=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklBool>(value <= otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator!=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklBool>(value != otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator*(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklFloat>(value * otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator/(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklFloat>(value / otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator+(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklFloat>(value + otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator-(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklFloat>(value - otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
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
        throw std::runtime_error("Type mismatch");
    }
};

class HsklDouble : public HsklType {
public:
    double value;
    Type type = Double;
    
    HsklDouble(double valueIn) { value = valueIn; }
    
    std::string toString() override {
        return std::to_string(value);
    }
    
    std::shared_ptr<HsklType> operator==(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklBool>(value == otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator>(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklBool>(value > otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator<(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklBool>(value < otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator>=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklBool>(value >= otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator<=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklBool>(value <= otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator!=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklBool>(value != otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator*(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklDouble>(value * otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator/(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklDouble>(value / otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator+(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklDouble>(value + otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator-(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklDouble>(value - otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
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
        throw std::runtime_error("Type mismatch");
    }
};

class HsklChar : public HsklType {
public:
    char value;
    Type type = Char;
    
    HsklChar(char valueIn) { value = valueIn; }
    
    std::string toString() override {
        std::string s(1, value);
        return s;
    }
    
    std::shared_ptr<HsklType> operator==(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklBool>(value == otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator>(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklBool>(value > otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator<(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklBool>(value < otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator>=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklBool>(value >= otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator<=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklBool>(value <= otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator!=(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklBool>(value != otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator*(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklChar>(value * otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator/(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklChar>(value / otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator+(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklChar>(value + otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
    }
    
    std::shared_ptr<HsklType> operator-(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
            return std::make_shared<HsklChar>(value - otherInt->value);
        }
        throw std::runtime_error("Type mismatch");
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
        throw std::runtime_error("Type mismatch");
    }
};

class HsklTuple : public HsklType {
public:
    std::vector<std::shared_ptr<HsklType>> value;
    Type type = Tuple;
    
    HsklTuple(std::vector<std::shared_ptr<HsklType>> valueIn) { value = valueIn; }
    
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
        throw std::runtime_error("Type mismatch");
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
        throw std::runtime_error("Type mismatch");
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

HsklList::HsklList(std::vector<std::shared_ptr<HsklType>> valueIn) {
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
    throw std::runtime_error("Type mismatch");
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
    throw std::runtime_error("Type mismatch");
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
    throw std::runtime_error("Type mismatch");
}

std::shared_ptr<HsklType> HsklList::singleListConcat(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
        std::vector<std::shared_ptr<HsklType>> list = value;
        for (int i = 0; i < otherInt->value.size(); ++i) list.push_back(otherInt->value[i]);
        return std::make_shared<HsklList>(list);
    }
    throw std::runtime_error("Type mismatch");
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

bool patternMatch(SyntaxAnalyser::Node* testArgs, std::vector<std::shared_ptr<HsklType>> args) {
    
}

std::shared_ptr<HsklType> getTypeFromString(Lexer::Token token, std::string input) {
    if (token == Lexer::Integer or token == Lexer::Int or token == Lexer::NumConstant) {
        return std::make_shared<HsklInteger>(std::stoi(input));
    }
    if (token == Lexer::String or token == Lexer::StringLiteral) {
        std::vector<std::shared_ptr<HsklType>> strList;
        for (int i = 1; i < input.size() - 1; ++i) strList.push_back(std::make_shared<HsklChar>(input[i]));
        return std::make_shared<HsklList>(strList);
    }
    if (token == Lexer::True) return std::make_shared<HsklBool>(true);
    if (token == Lexer::False) return std::make_shared<HsklBool>(false);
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
                if (declarations[i]->children[j]->token.token == Lexer::Identifier) {
                    std::shared_ptr<HsklVar> sym = addSymbolVar(declarations[i]->children[j]->token.value);
                    sym->value = arguements[j];
                    ++count;
                }
                else if (declarations[i]->children[j]->token.token == Lexer::LSquareBracket) {
                    std::shared_ptr<HsklType> compVar =  execute(declarations[i]->children[j]);
                    std::shared_ptr<HsklType> condition = (*arguements[j] == *compVar);
                    if (auto temp = std::dynamic_pointer_cast<HsklBool>(condition)) {
                        if (temp->value) ++count;
                        else break;
                    }
                    else throw std::runtime_error("Something has gone weird with boolean expressions");
                }
                else if (declarations[i]->children[j]->token.token == Lexer::Colon) {
                    if (auto temp = std::dynamic_pointer_cast<HsklList>(arguements[j])) {
                        if (!colonArguementParse(declarations[i]->children[j], temp->value)) break;
                        ++count;
                    }
                }
                else {
                    std::shared_ptr<HsklType> compVar = getTypeFromString(typeSignature[j]->token.token, declarations[i]->children[j]->token.value);
                    std::shared_ptr<HsklType> condition = (*arguements[j] == *compVar);
                    if (auto temp = std::dynamic_pointer_cast<HsklBool>(condition)) {
                        if (temp->value) ++count;
                        else break;
                    }
                    else throw std::runtime_error("Something has gone weird with boolean expressions");
                }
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

void enterScope() {
    std::map<std::string, std::shared_ptr<HsklSymbol>> temp;
    scoped_symbol_table.push_back(temp);
}

void exitScope() {
    scoped_symbol_table.pop_back();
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
            return std::shared_ptr<HsklVoid>();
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
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::ConstructorPattern: {
            return std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::ListPattern: {
            return std::shared_ptr<HsklVoid>();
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
                    std::cout << "\e[0;36m" << "Returning " << "\e[0;33m" << getSymbol(node->token.value)->identifier << "\e[0;34m " << rtrnVal->toString() << "\e[0;37m" << std::endl;
                }
                else {
                    std::cout << "\e[0;36m" << "Returning " << "\e[0;33m" << getSymbol(node->token.value)->identifier << "\e[0;37m" << std::endl;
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
            std::vector<std::shared_ptr<HsklType>> list;
            for (int i = 0; i < node->children.size(); ++i) {
                list.push_back(execute(node->children[i]));
            }
            return std::make_shared<HsklList>(list);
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
        std::cout << "Shouldnt be more than one arguement being the filename";
        return 1;
    }
    else {
        filename = argv[1];
    }
    
    Executer::addStdFunctions();
    
    std::vector<std::string> lines = readFile(filename);
    Lexer::getAllTokens(lines);
    
    for (int i = 0; i < Lexer::getTokens().size(); ++i) std::cout << Lexer::tokenToString[Lexer::getTokens()[i].token] << ": " << Lexer::getTokens()[i].value << std::endl;
    
    SyntaxAnalyser::parse(Lexer::getTokens());
    
    std::cout << std::endl;
    SyntaxAnalyser::printAST();
    
    std::cout << std::endl << "Output: " << std::endl;
    Executer::runWithStdFuncs(SyntaxAnalyser::getAST());
}
