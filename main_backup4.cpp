#include <iostream>
#include <fstream>
#include <utility>
#include <algorithm>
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
#define EXE_RETURN callStack.pop_back(); return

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

std::map<Token, std::string> tokenToString {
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

std::vector<std::string> input;
std::vector<TokenType> tokens;
int linePointer = 0;
int pointer = 0;
int longestString = 9;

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
    FuncType,
    UnaryExpression,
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
    { FuncType,           "FuncType" },
    { UnaryExpression,    "UnaryExpression"}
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
std::map<std::string, std::vector<std::pair<int, int>>> higherOrderFunctionArgs;

std::vector<Lexer::Token> typeConstructors = {
    Lexer::Maybe,
    Lexer::Either,
    Lexer::Just,
    Lexer::Nothing,
};

std::vector<std::string> createdTypeConstructors = { "IO" };

std::vector<Lexer::Token> operatorsPrecedence = {
    Lexer::Circumflex,
    Lexer::Star,
    Lexer::Slash,
    Lexer::Plus,
    Lexer::Minus,
    Lexer::PlusPlus,
    Lexer::Colon,
    Lexer::BSlashBSlash,
    Lexer::ExclamationExclamation,
    Lexer::EqualEqual,
    Lexer::SlashEqual,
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
    
    Node* copy() {
        Node* temp = new Node();
        temp->nonTerminal = nonTerminal;
        temp->token = token;
        for (int i = 0; i < children.size(); ++i) {
            temp->children.push_back(children[i]->copy());
        }
        return temp;
    }
    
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

bool isFuncTypeCurrently = false;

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
    
    if (!expect(Lexer::RBracket)) {
        voidShenanigans(startPointer + 1);
        FAILED
    }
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

Node* typeSignatureParse();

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
    
    if (expect(Lexer::LBracket)) {
        ++pointer;
        node = new Node({ FuncType });
        
        temp = typeParse();
        while (IS_MATCH) {
            node->children.push_back(temp);
            if (!expect(Lexer::RArrow)) break;
            CURRENT_TOKEN_INC;
            temp = typeParse();
        }
        
        if (!expect(Lexer::RBracket)) { FAILED }
        ++pointer;
        
        SUCCEED;
    }
    
    if (expect(Lexer::Identifier)) {
        /*if (std::find(createdTypes.begin(), createdTypes.end(), pointer->value) != createdTypes.end()) {
            node = new Node({ Type, CURRENT_TOKEN_INC });
            
            SUCCEED;
        }
        FAILED;*/
        node = new Node({ Type, CURRENT_TOKEN_INC });
        SUCCEED;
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
Node* lambdaExprParse();
Node* unaryExprParse();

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
    
    temp = unaryExprParse();
    if (IS_MATCH) {
        node = new Node({ Operand });
        node->children.push_back(temp);
        
        SUCCEED
    }
    
    temp = patternParse();
    if (IS_MATCH) {
        node = new Node({ Operand });
        node->children.push_back(temp);
        
        SUCCEED
    }
    
    temp = lambdaExprParse();
    if (IS_MATCH) {
        node = new Node({ Operand });
        node->children.push_back(temp);
        
        SUCCEED
    }
    
    //node = retryWithBrackets(patternParse);
    //if (IS_MATCH_NODE) { SUCCEED }
        
    FAILED;
}

Node* unaryExprParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node;
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (expect(Lexer::Minus)) {
        node = new Node({ UnaryExpression, CURRENT_TOKEN_INC });

        temp = operandParse();
        if (IS_MATCH) {
            node->children.push_back(temp);
            
            SUCCEED
        }
    }
    
    FAILED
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
    
    if (expect(Lexer::In)) {
        ++pointer;
        
        temp = expressionParse();
        
        if (MATCH_FAILED) { FAILED }
        node->children.push_back(temp);
    }
    
    SUCCEED
}

Node* lambdaExprParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ LambdaExpr });
    Node* temp;
    
    isFuncTypeCurrently = false;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::LBracket)) { FAILED }
    ++pointer;
    
    if (!expect(Lexer::BSlash)) { FAILED }
    ++pointer;
    
    temp = patternParse();
    if (MATCH_FAILED) { FAILED }
    while (IS_MATCH) {
        node->children.push_back(temp);
        temp = patternParse();
    }
    
    if (!expect(Lexer::RArrow)) { FAILED }
    ++pointer;
    
    temp = expressionParse();
    if (MATCH_FAILED) { FAILED }
    node->children.push_back(temp);
    
    if (!expect(Lexer::RBracket)) { FAILED }
    ++pointer;
    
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
    
    node = letExprParse();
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
    
    if (isFuncTypeCurrently) { FAILED }
    
    if (expect(Lexer::Identifier)) {
        if (loopChecker(__func__)) { FAILED }

        if (!functionArguementsNo.count(pointer->value)) { FAILED }
        
        int totalArguements = functionArguementsNo[pointer->value];
        
        node = new Node({ FunctionCall, CURRENT_TOKEN_INC });
        
        std::vector<std::pair<int, int>> funcArgsPos = higherOrderFunctionArgs[node->token.value];
        std::map<int, int> funcArgsMap;
        for (int i = 0; i < funcArgsPos.size(); ++i) {
            funcArgsMap[funcArgsPos[i].first] = funcArgsPos[i].second;
        }
        
        if (expect(Lexer::Dollar)) {
            if (totalArguements != 1) throw std::runtime_error("$ can only be used on function that take in a single arguement");
            
            ++pointer;
            
            Node* temp = functionCallParse();
            if (IS_MATCH) {
                node->children.push_back(temp);
                
                isFuncTypeCurrently = false;
                SUCCEED
            }
            
            isFuncTypeCurrently = false;
            FAILED
        }
        else {
            Node* temp;
            int argNo = 0;
            while (IS_MATCH and argNo < totalArguements) {
                isFuncTypeCurrently = funcArgsMap.count(argNo);
                ++argNo;
                
                temp = operandParse();
                if (IS_MATCH) {
                    node->children.push_back(temp);
                }
            }
            
            isFuncTypeCurrently = false;
            
            if (totalArguements != argNo) { FAILED }
        }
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
    POINTER_TYPE previousPointer = pointer;
    while (IS_MATCH) {
        node->children.push_back(temp);
        temp = declerationParse();
        if (temp->children[0]->nonTerminal == TypeSignature) {
            temp = NULL;
            voidShenanigans(previousPointer);
            pointer = previousPointer;
        }
        else previousPointer = pointer;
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
    if (MATCH_FAILED) {
        if (expect(Lexer::Otherwise)) {
            temp = new Node({ Expression, CURRENT_TOKEN_INC });
        }
        else { FAILED }
    }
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
    Node* whereNode;
    
    if (loopChecker(__func__)) { FAILED }

    POINTER_TYPE wherePointerEnd;
    
    if (expect(Lexer::Bar)) {
        while (++pointer < tokens.end()) {
            if (expect(Lexer::Where)) break;
            if (expect(Lexer::ColonColon)) break;
        }
        if (expect(Lexer::Where)) {
            whereNode = whereClauseParse();
            wherePointerEnd = pointer;
            pointer = startPointer;
        }
        else {
            voidShenanigans(startPointer);
            pointer = startPointer;
        }
    }
    
    temp = guardExprParse();
    if (MATCH_FAILED) { FAILED }
    while (IS_MATCH) {
        node->children.push_back(temp);
        temp = guardExprParse();
    }
    
    if (whereNode && expect(Lexer::Where)) {
        temp = whereNode;
        if (IS_MATCH) {
            node->children.push_back(temp);
        }
        pointer = wherePointerEnd;
    }
    
    SUCCEED
}

Node* equationParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ Equation });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }

    isFuncTypeCurrently = true;
    temp = operandParse();
    if (MATCH_FAILED) temp = patternParse();
    while (IS_MATCH) {
        node->children.push_back(temp);
        temp = operandParse();
        if (MATCH_FAILED) temp = patternParse();
    }
    isFuncTypeCurrently = false;
    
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
        
        std::vector<std::pair<int, int>> temp2;
        for (int i = 0; i < temp->children.size(); ++i) {
            if (temp->children[i]->nonTerminal == FuncType) temp2.push_back(std::make_pair(i, temp->children[i]->children.size() - 1));
        }
        higherOrderFunctionArgs[node->token.value] = temp2;
        
        SUCCEED
    }

    std::vector<Node*> args;
    std::vector<std::pair<int, int>> funcArgsPos = higherOrderFunctionArgs[node->token.value];
    
    if (higherOrderFunctionArgs.count(node->token.value)) {
        POINTER_TYPE tempPointer = pointer;
        
        temp = operandParse();
        if (MATCH_FAILED) temp = patternParse();
        while (IS_MATCH) {
            args.push_back(temp);
            temp = operandParse();
            if (MATCH_FAILED) temp = patternParse();
        }
        
        for (int i = 0; i < funcArgsPos.size(); ++i) {
            functionArguementsNo[args[funcArgsPos[i].first]->token.value] = funcArgsPos[i].second;
        }
        voidShenanigans(tempPointer);
        pointer = tempPointer;
    }
        
    temp = equationParse();
        
    for (int i = 0; i < funcArgsPos.size(); ++i) {
        functionArguementsNo.erase(args[funcArgsPos[i].first]->token.value);
    }
    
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
    { List,        "List" },
    { SmartList,   "SmartList"},
    { Bool,        "Bool" },
    { Int,         "Int" },
    { Integer,     "Integer" },
    { Float,       "Float" },
    { Double,      "Double" },
    { Char,        "Char" },
    { Tuple,       "Tuple" },
    { Void,        "Void" },
    { Empty,       "Empty" }
};

class HsklType {
public:
    virtual ~HsklType() = default;
    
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
    virtual std::shared_ptr<HsklType> operator^(HsklType& other) = 0;
    virtual std::shared_ptr<HsklType> listIndex(HsklType& other) = 0;
    virtual std::shared_ptr<HsklType> listDifference(HsklType& other) = 0;
    virtual std::shared_ptr<HsklType> listConcat(HsklType& other) = 0;
    virtual std::shared_ptr<HsklType> singleListConcat(HsklType& other) = 0;
};

std::shared_ptr<HsklType> execute(SyntaxAnalyser::Node* node);

class HsklSymbol {
public:
    ~HsklSymbol() = default;
    
    std::string identifier;
    std::shared_ptr<HsklType> value;
    std::vector<SyntaxAnalyser::Node*> typeSignature;
    std::vector<SyntaxAnalyser::Node*> declarations;
    
    virtual std::shared_ptr<HsklType> getValue(std::vector<std::shared_ptr<HsklSymbol>> arguements) = 0;
};

class HsklVar : public HsklSymbol {
public:
    std::shared_ptr<HsklType> getValue(std::vector<std::shared_ptr<HsklSymbol>> arguements) override {
        return value;
    }
};

class HsklFunc : public HsklSymbol {
public:
    std::shared_ptr<HsklType> getValue(std::vector<std::shared_ptr<HsklSymbol>> arguements) override;
};

class HsklBoundedVar : public HsklSymbol {
public:
    SyntaxAnalyser::Node* executionNode;
    
    std::shared_ptr<HsklType> getValue(std::vector<std::shared_ptr<HsklSymbol>> arguements) override {
        return execute(executionNode);
    }
};

std::map<std::string, std::shared_ptr<HsklSymbol>> symbol_table;

std::vector<std::map<std::string, std::shared_ptr<HsklSymbol>>> scoped_symbol_table;

std::vector<std::vector<std::string>> expression_dependencies;

void enterScope() {
    std::map<std::string, std::shared_ptr<HsklSymbol>> temp;
    scoped_symbol_table.push_back(temp);
    
    std::vector<std::string> temp2;
    expression_dependencies.push_back(temp2);
}

void exitScope() {
    scoped_symbol_table.pop_back();
    expression_dependencies.pop_back();
}

std::map<SyntaxAnalyser::Node*, std::vector<std::shared_ptr<HsklSymbol>>> dependencies;
std::vector<SyntaxAnalyser::Node*> callStack;

std::shared_ptr<HsklSymbol> getSymbol(std::string identifier) {
    for (int i = scoped_symbol_table.size() - 1; i >= 0; --i) {
        if (scoped_symbol_table[i].count(identifier)) {
            if (!std::dynamic_pointer_cast<HsklFunc>(scoped_symbol_table[i][identifier]) and std::find(dependencies[callStack.back()].begin(), dependencies[callStack.back()].end(), scoped_symbol_table[i][identifier]) == dependencies[callStack.back()].end()) {
                bool match = false;
                for (int k = 0; k < dependencies[callStack.back()].size(); ++k) {
                    if (dependencies[callStack.back()][k]->identifier == identifier) {
                        match = true;
                        break;
                    }
                }
                if (!match) {
                    // TODO fix not having identifier for some of them because they all should have it
                    std::cout << "     " << identifier << std::endl;
                    callStack.back()->print(0);
                    scoped_symbol_table[i][identifier]->identifier = identifier;
                    dependencies[callStack.back()].push_back(scoped_symbol_table[i][identifier]);
                }
            }
            return scoped_symbol_table[i][identifier];
        }
    }
    throw std::runtime_error(identifier + " is not defined");
}

bool patternMatch(SyntaxAnalyser::Node* typeSignature, SyntaxAnalyser::Node* testArg, std::shared_ptr<HsklSymbol> arg);

enum Solvability {
    Ambiguous,
    InstantTrue,
    InstantFalse,
    InstantEval
};

std::map<std::string, int> numComFromStr;

class SolveNode {
public:
    SyntaxAnalyser::Node* node;
    Solvability solvability;
    SolveNode* parent;
    std::vector<SolveNode*> children;
    std::vector<std::string> varDependencies;
    
    SolveNode(SyntaxAnalyser::Node* nodeIn, Solvability solvabilityIn) {
        node = nodeIn;
        solvability = solvabilityIn;
    }
    
    SolveNode* copy() {
        SolveNode* temp = new SolveNode(node->copy(), solvability);
        for (int i = 0; i < children.size(); ++i) {
            temp->children.push_back(children[i]->copy());
        }
        temp->varDependencies = varDependencies;
        return temp;
    }
    
    void addDependencies(std::vector<std::string> vars) {
        for (int i = 0; i < vars.size(); ++i) {
            if (std::find(varDependencies.begin(), varDependencies.end(), vars[i]) == varDependencies.end()) {
                varDependencies.push_back(vars[i]);
            }
        }
    }
    
    void getDependenciesFromChildren() {
        for (int i = 0; i < children.size(); ++i) {
            children[i]->getDependenciesFromChildren();
            addDependencies(children[i]->varDependencies);
        }
    }
    
    void makeNodesMimicSolveNodes() {
        node->children.clear();
        for (int i = 0; i < children.size(); ++i) {
            children[i]->makeNodesMimicSolveNodes();
            node->children.push_back(children[i]->node->copy());
        }
    }
    
    long combinations() {
        getDependenciesFromChildren();
        long coms = 1;
        for (int i = 0; i < varDependencies.size(); ++i) {
            if (numComFromStr.count(varDependencies[i])) {
                coms *= numComFromStr[varDependencies[i]];
            }
        }
        
        return coms;
    }
    
    std::vector<SolveNode*> getAllContainedSolveNodes() {
        std::vector<SolveNode*> ret;
        
        if (solvability != Ambiguous and node->nonTerminal != SyntaxAnalyser::Operand) {
            ret.push_back(this);
            
            for (int i = 0; i < children.size(); ++i) {
                std::vector<SolveNode*> temp = children[i]->getAllContainedSolveNodes();
                
                for (int j = 0; j < temp.size(); ++j) {
                    ret.push_back(temp[j]);
                }
            }
        }
        
        return ret;
    }
    
    void print(int depth) {
        for (int i = 0; i < depth; ++i) std::cout << "  ";
        
        std::cout << SyntaxAnalyser::nonTerminalToString[node->nonTerminal] << " " << node->token.value << " ";
        
        switch (solvability) {
            case Ambiguous: std::cout << "Ambiguous"; break;
            case InstantTrue: std::cout << "Instant True"; break;
            case InstantFalse: std::cout << "Instant False"; break;
            case InstantEval: std::cout << "Instant Eval"; break;
        }
        
        std::cout << " " << combinations() << std::endl;
        
        for (int i = 0; i < children.size(); ++i) {
            children[i]->print(depth + 1);
        }
    }
};

// these are both the same thing your just forgetful sort it out
std::map<std::string, SolveNode*> compositeVars;
std::vector<std::map<std::string, SolveNode*>> functionArgRep;
std::vector<std::string> funcCalls;

SolveNode* getVar(std::string id) {
    int i = functionArgRep.size() - 1;
    
    while (i >= 0) {
        if (functionArgRep[i].count(id)) {
            return functionArgRep[i][id];
        }
        --i;
    }
    
    return NULL;
}

SolveNode* updateDependencies(SolveNode* node) {
    if (node->node->nonTerminal == SyntaxAnalyser::Operand) {
        if (compositeVars.count(node->node->token.value)) {
            node = compositeVars[node->node->token.value];
        }
    }
    else {
        for (int i = 0; i < node->children.size(); ++i) {
            node->children[i] = updateDependencies(node->children[i]);
        }
    }
    
    return node;
}

bool boolPatternMatch(SyntaxAnalyser::Node* typeSignature, SyntaxAnalyser::Node* testArg, SolveNode* arg) {
    // TODO this needs a lot of work it is very loose and crap
    
    //typeSignature->print(0);
    //testArg->print(0);
    //arg->print(0);
    //std::cout << std::endl;
    
    switch (testArg->token.token) {
        case Lexer::Wildcard: {
            return true;
        }
            
        case Lexer::Identifier: {
            functionArgRep.back()[testArg->token.value] = arg;
            return true;
        }
            
        case Lexer::LSquareBracket: {
            if (testArg->children.size() == arg->children.size()) {
                for (int i = 0; i < testArg->children.size(); ++i) {
                    if (!boolPatternMatch(typeSignature->children[i], testArg->children[i], arg->children[i])) return false;
                }
                return true;
            }
            else return false;
        }
            
        case Lexer::LBracket: {
            if (testArg->children.size() == arg->children.size()) {
                for (int i = 0; i < testArg->children.size(); ++i) {
                    if (!boolPatternMatch(typeSignature->children[i], testArg->children[i], arg->children[i])) return false;
                }
                return true;
            }
            else return false;
        }
            
        case Lexer::Colon: {
            if (arg->node->nonTerminal == SyntaxAnalyser::ListPattern) {
                functionArgRep.back()[testArg->children[0]->token.value] = arg->children[0];
                SolveNode* temp = arg->copy();
                temp->children.erase(temp->children.begin());
                temp->makeNodesMimicSolveNodes();
                functionArgRep.back()[testArg->children[1]->token.value] = temp;
                return true;
            }
            return false;
        }
            
        default: {
            if (testArg->children.size() > 0) return boolPatternMatch(typeSignature, testArg->children[0], arg);
            return true;
        }
    }
}

std::map<SyntaxAnalyser::Node*, int> done;

SolveNode* boolEvaluator(SyntaxAnalyser::Node* node, SolveNode* parent) {
    //std::cout << SyntaxAnalyser::nonTerminalToString[node->nonTerminal] << std::endl;
    
    if (done.count(node)) {
        if (done[node] > 100) {
            return new SolveNode( new SyntaxAnalyser::Node(), Ambiguous );
        }
        else ++done[node];
    }
    else done[node] = true;
    
    //node->print(0);
    //std::cout << std::endl;
    
    /*for (const auto& [key, value] : compositeVars) { // Range-based for loop
        std::cout << "Key: " << key;
        if (value) { // Check if pointer is not null
            std::cout << ", Value: " << std::endl;
            value->print(0);
        } else {
            std::cout << ", Value: nullptr\n";
        }
    }
    std::cout << std::endl;*/
    
    switch(node->nonTerminal) {
        case SyntaxAnalyser::IfExpr: {
            SolveNode* temp = new SolveNode(node, Ambiguous);
            
            for (int i = 0; i < node->children.size(); ++i) {
                temp->children.push_back(boolEvaluator(node->children[i], temp));
            }
            
            if (temp->children[1]->node->token.token == Lexer::True) {
                temp->solvability = InstantTrue;
                
                if (temp->children[2]->node->token.token == Lexer::True) {
                    temp->solvability = InstantEval;
                }
                else if (temp->children[2]->node->token.token == Lexer::False) {
                    temp->solvability = InstantEval;
                }
            }
            else if (temp->children[1]->node->token.token == Lexer::False) {
                temp->solvability = InstantFalse;
                
                if (temp->children[2]->node->token.token == Lexer::True) {
                    temp->solvability = InstantEval;
                }
                else if (temp->children[2]->node->token.token == Lexer::False) {
                    temp->solvability = InstantEval;
                }
            }
            else {
                if (temp->children[2]->node->token.token == Lexer::True) {
                    temp->solvability = InstantTrue;
                }
                if (temp->children[2]->node->token.token == Lexer::False) {
                    temp->solvability = InstantFalse;
                }
            }
            
            if (temp->children[1]->solvability == InstantEval) {
                temp->solvability = InstantEval;
            }
            
            if (temp->children[2]->solvability == InstantEval) {
                temp->solvability = InstantEval;
            }
            
            return temp;
        }
            
        case SyntaxAnalyser::LetExpr: {
            SolveNode* temp = new SolveNode(node, Ambiguous);
            
            if (node->children.back()->nonTerminal == SyntaxAnalyser::Expression) {
                for (int i = 0; i < node->children.size() - 1; ++i) {
                    compositeVars[node->children[i]->token.value] = boolEvaluator(node->children[i]->children[0]->children[0], temp);
                }

                temp = boolEvaluator(node->children.back(), parent);
                //temp->print(0);
                return temp;
            }
            else {
                for (int i = 0; i < node->children.size(); ++i) {
                    temp->children.push_back(boolEvaluator(node->children[i], temp));
                    compositeVars[node->token.value] = temp->children.back();
                }
            }
            
            return temp;
        }
            
        case SyntaxAnalyser::Operand: {
            if (node->token.value.size() == 0) {
                return boolEvaluator(node->children[0], parent);
            }
            if (node->token.token == Lexer::Identifier) {
                if (node->token.token == Lexer::True or
                    node->token.token == Lexer::False) {
                    SolveNode* temp = new SolveNode(node, InstantEval);
                    return temp;
                }
                if (compositeVars.count(node->token.value)) {
                    return updateDependencies(compositeVars[node->token.value]->copy()); //temp->addDependencies(compositeVars[node->token.value]->varDependencies);
                }
                else if (getVar(node->token.value) != NULL) {
                    return updateDependencies(getVar(node->token.value)->copy());
                }
                else {
                    SolveNode* temp = new SolveNode(node, Ambiguous);
                    temp->addDependencies({node->token.value});
                    return temp;
                }
            }
            else return new SolveNode(node, Ambiguous);
        }
            
        case SyntaxAnalyser::FunctionCall: {
            SolveNode* temp = new SolveNode(node, Ambiguous);
            
            std::vector<SolveNode*> arguementsSolve;
            
            std::map<std::string, SolveNode*> temp3;
            functionArgRep.push_back(temp3);
            
            if (std::find(funcCalls.begin(), funcCalls.end(), node->token.value) != funcCalls.end()) {
                return new SolveNode(node, Ambiguous); //temp;
            }
            
            std::shared_ptr<HsklSymbol> sym = getSymbol(node->token.value);
            
            std::vector<SolveNode*> args;
            
            /*for (int i = 0; i < node->children.size(); ++i) {
                SolveNode* temp3 = boolEvaluator(node->children[i], temp);
                temp3->makeNodesMimicSolveNodes();
                for (int j = 0; j < sym->declarations.size(); ++j) {
                    if (sym->declarations[j]->children[i]->token.token == Lexer::Identifier) {
                        // TODO this is wrong
                        functionArgRep.back()[sym->declarations[j]->children[i]->token.value] = temp3;
                    }
                }
            }*/
            
            for (int i = 0; i < node->children.size(); ++i) {
                SolveNode* temp3 = boolEvaluator(node->children[i], temp);
                temp3->getDependenciesFromChildren();
                temp3->makeNodesMimicSolveNodes();
                args.push_back(temp3);
            }
            
            for (int i = 0; i < sym->declarations.size(); ++i) {
                bool match = true;
                for (int j = 0; j < args.size(); ++j) {
                    if (!boolPatternMatch(sym->typeSignature[j], sym->declarations[i]->children[j], args[j])) {
                        match = false;
                        break;
                    }
                }
                
                if (match) {
                    temp = boolEvaluator(sym->declarations[i]->children[node->children.size()], parent);
                    
                    //std::cout << node->token.value << std::endl;
                    //parent->print(0);
                    //temp->print(0);
                    //std::cout << std::endl;
                    
                    functionArgRep.pop_back();
                    
                    return temp;
                }
            }
            
            /*std::cout << "FAILED TO MATCH: ";
            std::cout << node->token.value << std::endl;
            std::cout << "ARG: " << std::endl;
            for (int i = 0; i < args.size(); ++i) {
                args[i]->print(0);
            }
            std::cout << "DEC: " << std::endl;
            for (int i = 0; i < sym->declarations.size(); ++i) {
                sym->declarations[i]->print(0);
            }
            std::cout << std::endl;*/
            
            funcCalls.push_back(node->token.value);
            
            //std::cout << "CALLING" << std::endl;
            for (int i = 0; i < node->children.size(); ++i) {
                temp->children.push_back(boolEvaluator(node->children[i], temp));
            }
            
            funcCalls.pop_back();
            
            functionArgRep.pop_back();
            
            //return temp;
            return temp;
            
            //execute(declarations[selectedDeclaration]->children.back());
        }
            
        case SyntaxAnalyser::Expression: {
            return boolEvaluator(node->children[0], parent);
        }
        
        case SyntaxAnalyser::Operator: {
            switch (node->token.token) {
                case Lexer::AmpersandAmpersand: {
                    SolveNode* temp = new SolveNode(node, InstantEval);
                    
                    for (int i = 0; i < node->children.size(); ++i) {
                        temp->children.push_back(boolEvaluator(node->children[i], temp));
                        temp->children.back()->solvability = InstantFalse;
                    }
                    
                    return temp;
                }
                    
                case Lexer::BarBar: {
                    SolveNode* temp = new SolveNode(node, InstantEval);
                    
                    for (int i = 0; i < node->children.size(); ++i) {
                        temp->children.push_back(boolEvaluator(node->children[i], temp));
                        temp->children.back()->solvability = InstantTrue;
                    }
                    
                    return temp;
                }
                    
                case Lexer::PlusPlus: {
                    SolveNode* temp = new SolveNode(node, Ambiguous);
                    
                    SolveNode* temp1 = boolEvaluator(node->children[0], NULL);
                    SolveNode* temp2 = boolEvaluator(node->children[1], NULL);
                    
                    if (temp1->node->nonTerminal == SyntaxAnalyser::ListPattern and temp2->node->nonTerminal == SyntaxAnalyser::ListPattern) {
                        temp = temp1;
                        for (int i = 0; i < temp2->children.size(); ++i) {
                            temp->children.push_back(temp2->children[i]);
                        }
                    }
                    else{
                        temp->children.push_back(temp1);
                        temp->children.push_back(temp2);
                    }
                    
                    return temp;
                }
                    
                default: {
                    SolveNode* temp = new SolveNode(node, Ambiguous);

                    for (int i = 0; i < node->children.size(); ++i) {
                        temp->children.push_back(boolEvaluator(node->children[i], temp));
                    }
                    
                    return temp;
                }
            }
        }
            
        case SyntaxAnalyser::TuplePattern:
        case SyntaxAnalyser::ListPattern: {
            SolveNode* temp = new SolveNode(node, Ambiguous);
            //node->print(0);
            for (int i = 0; i < node->children.size(); ++i) {
                temp->children.push_back(boolEvaluator(node->children[i], temp));
            }
            return temp;
        }
            
        default: {
            //std::cout << "No Case for: " << SyntaxAnalyser::nonTerminalToString[node->nonTerminal] << std::endl;
            //if (parent) parent->print(0);
            //node->print(0);
            throw std::runtime_error("No Case for: " + SyntaxAnalyser::nonTerminalToString[node->nonTerminal]);
            
            SolveNode* temp = new SolveNode(node, Ambiguous);
            for (int i = 0; i < node->children.size(); ++i) {
                temp->children.push_back(boolEvaluator(node->children[i], temp));
            }
            
            return temp;
        }
    }
}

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
    
    std::shared_ptr<HsklType> operator^(HsklType& other) override;
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override;
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override;

    std::shared_ptr<HsklType> listConcat(HsklType& other) override;
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) override;
};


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
    
    std::shared_ptr<HsklType> operator^(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on bool");
    }
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on bool");
    }
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on bool");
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
    
    std::shared_ptr<HsklType> operator^(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
            return std::make_shared<HsklInt>(std::pow(value, otherInt->value));
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on bool");
    }
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on bool");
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
    
    std::shared_ptr<HsklType> operator^(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
            return std::make_shared<HsklInteger>(std::pow(value, otherInt->value));
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on integer");
    }
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on integer");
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
    
    std::shared_ptr<HsklType> operator^(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
            return std::make_shared<HsklFloat>(std::pow(value, otherInt->value));
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on float");
    }
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on float");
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
    
    std::shared_ptr<HsklType> operator^(HsklType& other) override {
        if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
            return std::make_shared<HsklDouble>(std::pow(value, otherInt->value));
        }
        throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
    }
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on double");
    }
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on double");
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
    
    std::shared_ptr<HsklType> operator^(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on char");
    }
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on char");
    }
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on char");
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
    
    std::shared_ptr<HsklType> operator^(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on tuple");
    }
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on tuple");
    }
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on tuple");
    }
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on tuple");
    }
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) {
        throw std::runtime_error("Cannot perform operations on tuple");
    }
};

class HsklLazyList : public HsklType {
public:
    std::vector<std::pair<std::string, std::shared_ptr<HsklList>>> value;
    std::vector<SyntaxAnalyser::Node*> conditions;
    SyntaxAnalyser::Node* elemConstrNode;
    std::vector<std::map<std::string, std::shared_ptr<HsklSymbol>>> scoped_symbol_table_attime;
    std::vector<SyntaxAnalyser::Node*> otherNodes;
    
    int frontPointer = 0;
    
    std::vector<std::pair<std::string, std::vector<std::shared_ptr<HsklVar>>>> removeDups(std::vector<std::pair<std::string, std::vector<std::shared_ptr<HsklVar>>>> input) {
        
        std::vector<std::pair<std::string, std::vector<std::shared_ptr<HsklVar>>>> ret;
        
        std::vector<std::shared_ptr<HsklVar>> temp;
        for (int i = 0; i < input.size(); ++i) {
            ret.push_back(std::make_pair(input[i].first, temp));
        }
        
        std::map<std::string, bool> dup;
        
        for (int i = 0; i < input[0].second.size(); ++i) {
            std::string temp = "";
            for (int k = 0; k < ret.size(); ++k) {
                temp += input[k].second[i]->value->toString() + "|";
            }
            
            if (!dup.count(temp)) {
                dup[temp] = true;
                for (int j = 0; j < input.size(); ++j) {
                    ret[j].second.push_back(input[j].second[i]);
                }
            }
        }
        
        /*for (int i = 0; i < input[0].second.size(); ++i) {
            bool isDup = false;
            for (int j = 0; j < ret[0].second.size(); ++j) {
                bool isMatch = true;
                for (int k = 0; k < ret.size(); ++k) {
                    if (ret[k].second[j]->value != input[k].second[i]->value) {
                        isMatch = false;
                        break;
                    }
                }
                if (isMatch) {
                    isDup = true;
                    break;
                }
            }
            
            if (!isDup) {
                for (int j = 0; j < input.size(); ++j) {
                    ret[j].second.push_back(input[j].second[i]);
                }
            }
        }*/
        
        return ret;
    }
    
    HsklLazyList(std::vector<std::pair<std::string, std::shared_ptr<HsklList>>> valueIn, std::vector<SyntaxAnalyser::Node*> conditionsIn,
        SyntaxAnalyser::Node* elemConstrNodeIn, std::vector<SyntaxAnalyser::Node*> otherNodesIn) {
        type = SmartList;
        conditions = conditionsIn;
        elemConstrNode = elemConstrNodeIn;
        value = valueIn;
        otherNodes = otherNodesIn;
        scoped_symbol_table_attime = scoped_symbol_table;
    }
    
    HsklLazyList(std::vector<std::pair<std::string, std::shared_ptr<HsklType>>> valueIn, std::vector<SyntaxAnalyser::Node*> conditionsIn,
        SyntaxAnalyser::Node* elemConstrNodeIn, std::vector<SyntaxAnalyser::Node*> otherNodesIn) {
        type = SmartList;
        conditions = conditionsIn;
        elemConstrNode = elemConstrNodeIn;
        otherNodes = otherNodesIn;
        scoped_symbol_table_attime = scoped_symbol_table;
        
        for (int i = 0; i < valueIn.size(); ++i) {
            if (auto temp = std::dynamic_pointer_cast<HsklList>(valueIn[i].second)) {
                value.push_back(std::make_pair(valueIn[i].first, temp));
            }
            else if (auto temp = std::dynamic_pointer_cast<HsklLazyList>(valueIn[i].second)) {
                for (int j = 0; j < temp->value.size(); ++j) {
                    value.push_back(temp->value[j]);
                }
                for (int j = 0; j < temp->conditions.size(); ++j) {
                    conditions.push_back(temp->conditions[j]);
                }
                for (int j = 0; j < temp->otherNodes.size(); ++j) {
                    otherNodes.push_back(temp->otherNodes[j]);
                }
                
                // TODO fix this if its not straight forward
                //elemConstrNode = temp->elemConstrNode;
                
                compositeVars[valueIn[i].first] = boolEvaluator(temp->elemConstrNode, NULL);
                
                std::string name = valueIn[i].first;
                std::shared_ptr<HsklBoundedVar> sym = std::make_shared<HsklBoundedVar>();
                
                // TODO add these checks back
                //if (isSymbolDefinedInScope(identifier)) throw std::runtime_error(identifier + " is already declared");
                
                SolveNode* newConstrNode = boolEvaluator(elemConstrNode, NULL);
                newConstrNode->getDependenciesFromChildren();
                newConstrNode->makeNodesMimicSolveNodes();
                
                elemConstrNode = newConstrNode->node;
                
                //elemConstrNode = temp->elemConstrNode;
            }
        }
    }
    
    /*std::shared_ptr<HsklType> head() {
        // not sure which i prefer
        //return (*this)[frontPointer];
        return operator^(frontPointer);
    }
    
    std::shared_ptr<HsklLazyList> tail() {
        std::shared_ptr<HsklLazyList> temp = std::make_shared<HsklLazyList>(value, conditions, elemConstrNode);
        ++temp->frontPointer;
        return temp;
    }*/
    
    std::shared_ptr<HsklList> toList(std::vector<SyntaxAnalyser::Node*> extraConditions) {
        
        std::vector<std::map<std::string, std::shared_ptr<HsklSymbol>>> scoped_symbol_table_copy = scoped_symbol_table;
        scoped_symbol_table = scoped_symbol_table_attime;
        
        std::vector<SolveNode*> solveConditions;
        
        numComFromStr.clear();
        
        for (int i = 0; i < value.size(); ++i) {
            numComFromStr[value[i].first] = value[i].second->value.size();
        }
        
        for (int i = 0; i < otherNodes.size(); ++i) {
            compositeVars[otherNodes[i]->token.value] = boolEvaluator(otherNodes[i]->children[0]->children[0], NULL);
        }
        
        std::map<std::string, std::shared_ptr<HsklList>> valueMap;
        
        for (int i = 0; i < value.size(); ++i) {
            valueMap[value[i].first] = value[i].second;
        }
        
        for (int i = 0; i < conditions.size(); ++i) {
            //conditions[i]->print(0);
            SolveNode* temp = boolEvaluator(conditions[i], NULL);
            temp->getDependenciesFromChildren();
            //temp->makeNodesMimicSolveNodes();
            
            //temp->print(0);
            //std::cout << std::endl;
            
            // this kind of buggers everything up
            temp->solvability = InstantEval;
            
            std::vector<SolveNode*> allNodes = temp->getAllContainedSolveNodes();
            
            // the solvality set before this screws this up
            if (allNodes.size() == 0) {
                temp->print(0);
                conditions[i]->print(0);
                throw std::runtime_error("List comprehension qualifier expression not returning bool");
            }
            
            for (int j = 0; j < allNodes.size(); ++j) {
                solveConditions.push_back(allNodes[j]);
            }
        }
        
 
        for (int i = 0; i < extraConditions.size(); ++i) {
            SolveNode* temp = boolEvaluator(extraConditions[i], NULL);
            temp->getDependenciesFromChildren();
            temp->makeNodesMimicSolveNodes();
            
            std::vector<SolveNode*> allNodes = temp->getAllContainedSolveNodes();
            
            for (int j = 0; j < allNodes.size(); ++j) {
                solveConditions.push_back(allNodes[j]);
            }
        }
        
        std::sort(solveConditions.begin(), solveConditions.end(),
            [](SolveNode* a, SolveNode* b) {
                return a->combinations() < b->combinations();
            });
        
        /*for (int i = 0; i < solveConditions.size(); ++i) {
            solveConditions[i]->print(0);
            std::cout << std::endl;
        }*/
        
        // Needs to be last but should always end up last else something gone wrong
        solveConditions.push_back(boolEvaluator(elemConstrNode, NULL));
        solveConditions.back()->getDependenciesFromChildren();
        solveConditions.back()->makeNodesMimicSolveNodes();
        
        std::vector<std::vector<std::pair<std::string, std::vector<std::shared_ptr<HsklType>>>>> reducedCombos;
        
        for (int i = 0; i < value.size(); ++i) {
            reducedCombos.push_back({std::make_pair(value[i].first, value[i].second->value)});
        }
        
        std::vector<std::shared_ptr<HsklType>> evalList;

        //  TODO you need to make it so that it does the expr cond node thingy so that it actually goes back into the right parts thats why its crashing
        
        for (int i = 0; i < solveConditions.size(); ++i) {
            
            std::vector<std::pair<std::string, std::shared_ptr<HsklList>>> vars;
            
            for (int j = 0; j < solveConditions[i]->varDependencies.size(); ++j) {
                std::string name = solveConditions[i]->varDependencies[j];
                vars.push_back(std::make_pair(name, valueMap[name]));
            }
            
            std::vector<std::pair<std::string, std::vector<std::shared_ptr<HsklVar>>>> retVars;
            
            if (reducedCombos.size() == 0) {
                retVars = getAllListCombinations(vars);
            }
            
            for (int j = reducedCombos.size(); j >= 0; --j) {
                int count = 0;
                std::vector<std::pair<std::string, int>> contains;
                
                for (int k = 0; k < vars.size(); ++k) {
                    for (int l = 0; l < reducedCombos[j].size(); ++l) {
                        if (vars[k].first == reducedCombos[j][l].first) {
                            ++count;
                            contains.push_back(std::make_pair(vars[k].first, l));
                            break;
                        }
                    }
                }
                
                if (count > 0) {
                    std::vector<std::pair<std::string, std::pair<int, int>>> matches;
                    
                    for (int k = 0; k < contains.size(); ++k) {
                        for (int l = 0; l < retVars.size(); ++l) {
                            for (int m = 0; m < solveConditions[i]->varDependencies.size(); ++m) {
                                if (contains[k].first == retVars[l].first and retVars[l].first == solveConditions[i]->varDependencies[m]) { matches.push_back(std::make_pair(contains[k].first, std::make_pair(contains[k].second, l)));
                                }
                            }
                        }
                    }
                    
                    /*std::cout << "DEPS: ";
                    for (int k = 0; k < solveConditions[i]->varDependencies.size(); ++k) {
                        std::cout << solveConditions[i]->varDependencies[k] << " ";
                    }
                    std::cout << std::endl;
                    solveConditions[i]->print(0);
                    std::cout << std::endl;*/
                    
                    std::vector<std::pair<std::string, std::vector<std::shared_ptr<HsklVar>>>> retVarsNew;
                    
                    std::vector<std::shared_ptr<HsklVar>> temp;
                    
                    for (int l = 0; l < reducedCombos[j].size(); ++l) {
                        if (std::find(solveConditions[i]->varDependencies.begin(), solveConditions[i]->varDependencies.end(), reducedCombos[j][l].first) != solveConditions[i]->varDependencies.end()) {
                            retVarsNew.push_back(std::make_pair(reducedCombos[j][l].first, temp));
                        }
                    }
                    
                    if (retVars.size() > 0) {
                        for (int l = 0; l < retVars.size(); ++l) {
                            if (std::find(solveConditions[i]->varDependencies.begin(), solveConditions[i]->varDependencies.end(), retVars[l].first) != solveConditions[i]->varDependencies.end()) {
                                bool alreadyAdded = false;
                                for (int m = 0; m < matches.size(); ++m) {
                                    if (matches[m].second.second == l)
                                    {
                                        alreadyAdded = true;
                                        break;
                                    }
                                }
                                
                                if (!alreadyAdded) {
                                    retVarsNew.push_back(std::make_pair(retVars[l].first, temp));
                                }
                            }
                        }
                    }
                    
                    /*std::cout << "RETVARSNEW: ";
                    for (int k = 0; k < retVarsNew.size(); ++k) {
                        std::cout << retVarsNew[k].first << ", ";
                    }
                    if (retVarsNew.size() > 0) std::cout << " SIZE: " << retVarsNew[0].second.size() << std::endl;
                    else std::cout << " SIZE: 0" << std::endl;
                    
                    std::cout << "REDUCEDCOMBOS: " << std::endl << "  ";
                    for (int k = 0; k < reducedCombos.size(); ++k) {
                        for (int l = 0; l < reducedCombos[k].size(); ++l) {
                            std::cout << reducedCombos[k][l].first << ", ";
                        }
                        if (reducedCombos[k].size()) std::cout << " SIZE: " << reducedCombos[k][0].second.size() << std::endl << "  ";
                    }
                    std::cout << std::endl;*/
                    
                    std::map<std::string, bool> dup;
                    
                    for (int k = 0; k < reducedCombos[j][0].second.size(); ++k) {
                        //std::cout << "\r" << k << "/" << reducedCombos[j][0].second.size() << std::flush;
                        if (retVars.size() > 0) {
                            for (int l = 0; l < retVars[0].second.size(); ++l) {
                                bool isMatch = true;
                                
                                for (int m = 0; m < matches.size(); ++m) {
                                    if (reducedCombos[j][matches[m].second.first].second[k] != retVars[matches[m].second.second].second[l]->value) {
                                        isMatch = false;
                                    }
                                }
                                
                                if (isMatch) {
                                    int index = 0;
                                    
                                    std::vector<std::shared_ptr<HsklVar>> row;
                                    std::string mapLookup = "";
                                    
                                    for (int n = 0; n < reducedCombos[j].size(); ++n) {
                                        if (std::find(solveConditions[i]->varDependencies.begin(), solveConditions[i]->varDependencies.end(), reducedCombos[j][n].first) != solveConditions[i]->varDependencies.end()) {
                                            std::shared_ptr<HsklVar> temp = std::make_shared<HsklVar>();
                                            temp->identifier = reducedCombos[j][n].first;
                                            temp->value = reducedCombos[j][n].second[k];
                                            //retVarsNew[index++].second.push_back(temp);
                                            row.push_back(temp);
                                            mapLookup += temp->value->toString() + "|";
                                        }
                                    }
                                    
                                    if (retVars.size() > 0) {
                                        for (int n = 0; n < retVars.size(); ++n) {
                                            if (std::find(solveConditions[i]->varDependencies.begin(), solveConditions[i]->varDependencies.end(), retVars[n].first) != solveConditions[i]->varDependencies.end()) {
                                                bool alreadyAdded = false;
                                                for (int m = 0; m < matches.size(); ++m) {
                                                    if (matches[m].second.second == n)
                                                    {
                                                        alreadyAdded = true;
                                                        break;
                                                    }
                                                }
                                                
                                                if (!alreadyAdded) {
                                                    //retVarsNew[index++].second.push_back(retVars[n].second[l]);
                                                    row.push_back(retVars[n].second[l]);
                                                    mapLookup += retVars[n].second[l]->value->toString() + "|";
                                                }
                                            }
                                        }
                                    }
                                    
                                    if (!dup.count(mapLookup)) {
                                        dup[mapLookup] = true;
                                        for (int n = 0; n < row.size(); ++n) {
                                            retVarsNew[n].second.push_back(row[n]);
                                        }
                                    }
                                }
                            }
                        }
                        else {
                            int index = 0;
                            
                            std::vector<std::shared_ptr<HsklVar>> row;
                            std::string mapLookup = "";
                            std::string mapLookupWhole = "";
                            
                            for (int n = 0; n < reducedCombos[j].size(); ++n) {
                                if (std::find(solveConditions[i]->varDependencies.begin(), solveConditions[i]->varDependencies.end(), reducedCombos[j][n].first) != solveConditions[i]->varDependencies.end()) {
                                    std::shared_ptr<HsklVar> temp = std::make_shared<HsklVar>();
                                    temp->identifier = reducedCombos[j][n].first;
                                    temp->value = reducedCombos[j][n].second[k];
                                    row.push_back(temp);
                                    mapLookup += temp->value->toString() + "|";
                                    //retVarsNew[index++].second.push_back(temp);
                                }
                                mapLookupWhole += reducedCombos[j][n].second[k]->toString() + "|";
                            }
                            
                            if (!dup.count(mapLookup)) {
                                dup[mapLookup] = true;
                                for (int n = 0; n < row.size(); ++n) {
                                    retVarsNew[n].second.push_back(row[n]);
                                }
                            }
                            
                            /*if (dup.count(mapLookupWhole)) {
                                std::cout << "DELETE: " << mapLookupWhole << std::endl;
                                for (int n = 0; n < row.size(); ++n) {
                                    reducedCombos[j][n].second.erase(reducedCombos[j][n].second.begin() + k);
                                    --k;
                                }
                            }
                            else dup[mapLookupWhole] = true;*/
                        }
                    }
                    
                    //std::cout << std::endl << "retVarsNew: " << retVarsNew[0].second.size() << std::endl;
                    retVars = retVarsNew;
                    
                    //if (i != solveConditions.size() - 1 and count == solveConditions[i]->varDependencies.size()) break;
                    
                    /*std::cout << retVarsNew[0].second.size() << std::endl;
                    std::cout << retVarsNew.size() << std::endl;
                    for (int i = 0; i < retVarsNew.size(); ++i) {
                        std::cout << retVarsNew[i].first << std::endl;
                    }
                    retVars = removeDups(retVarsNew);
                    std::cout << retVars[0].second.size() << std::endl << std::endl;*/
                    
                    /*for (int k = 0; k < contains.size(); ++k) {
                        std::cout << contains[k].first << ", ";
                    }
                    std::cout << count << std::endl;*/
                }
            }
            
            /*for (int k = 0; k < retVars.size(); ++k) {
                std::cout << retVars[k].first << ": ";
                for (int l = 0; l < retVars[k].second.size(); ++l) {
                    std::cout << retVars[k].second[l]->value->toString() << ", ";
                }
                std::cout << std::endl;
            }*/
            
            std::vector<std::pair<std::string, std::vector<std::shared_ptr<HsklType>>>> retList;
            
            std::vector<std::shared_ptr<HsklType>> temp;
            for (int k = 0; k < retVars.size(); ++k) {
                retList.push_back(std::make_pair(retVars[k].first, temp));
            }
            
            //solveConditions[i]->node->print(0);
            //solveConditions[i]->print(0);
            //std::cout << std::endl;
            
            if (i < solveConditions.size() - 1) {
                if (retVars.size() > 0) {
                    for (int j = 0; j < retVars[0].second.size(); ++j) {
                        for (int k = 0; k < retVars.size(); ++k) {
                            scoped_symbol_table.back()[retVars[k].first] = retVars[k].second[j];
                        }
                        bool isAdd = true;
                        //std::cout << "COND:" << std::endl;
                        //solveConditions[i]->print(0);
                        solveConditions[i]->getDependenciesFromChildren();
                        solveConditions[i]->makeNodesMimicSolveNodes();
                        //solveConditions[i]->print(0);
                        //solveConditions[i]->node->print(0);
                        std::shared_ptr<HsklType> cond = execute(solveConditions[i]->node);
                        //std::cout << "done" << std::endl;
                        
                        if (auto condBool = std::dynamic_pointer_cast<HsklBool>(cond)) {
                            if (!condBool->value) {
                                isAdd = false;
                                //break;
                            }
                        }
                        else {
                            solveConditions[i]->print(0);
                            solveConditions[i]->node->print(0);
                            throw std::runtime_error("List comprehension qualifier expression not returning bool");
                        }
                        
                        /*if (!isAdd) std::cout << "\033[31m";
                         std::cout << "(";
                         std::cout << retVars[0].second[j]->value->toString();
                         for (int k = 1; k < retVars.size(); ++k) {
                         //std::cout << retVars[k].first << ": " <<  retVars[k].second[j]->value->toString();
                         std::cout << ", " << retVars[k].second[j]->value->toString();
                         }
                         std::cout << ")\033[0m, ";*/
                        
                        if (isAdd) {
                            for (int k = 0; k < retVars.size(); ++k) {
                                retList[k].second.push_back(retVars[k].second[j]->value);
                            }
                        }
                        
                        // its doing sections so this is done at the end
                        //if (isAdd) retList.push_back(execute(elemConstrNode));
                    }
                }
                //std::cout << std::endl;
            }
            else {
                for (int j = 0; j < retVars[0].second.size(); ++j) {
                    /*std::cout << "(";
                    std::cout << retVars[0].second[j]->value->toString();
                    for (int k = 1; k < retVars.size(); ++k) {
                        //std::cout << retVars[k].first << ": " <<  retVars[k].second[j]->value->toString();
                        std::cout << ", " << retVars[k].second[j]->value->toString();
                    }
                    std::cout << "), ";*/
                    
                    for (int k = 0; k < retVars.size(); ++k) {
                        retList[k].second.push_back(retVars[k].second[j]->value);
                    }
                    
                    for (int k = 0; k < retVars.size(); ++k) {
                        scoped_symbol_table.back()[retVars[k].first] = retVars[k].second[j];
                    }
                    
                    // its doing sections so this is done at the end
                    evalList.push_back(execute(elemConstrNode));
                }
            }
            
            std::string check = "";
            std::string org = "";
            
            for (int i = 0; i < retList.size(); ++i) {
                org += retList[i].first + "|";
            }
            
            for (int i = 0; i < reducedCombos.size(); ++i) {
                check = "";
                for (int j = 0; j < reducedCombos[i].size(); ++j) {
                    check += reducedCombos[i][j].first + "|";
                }
                if (check == org) { reducedCombos.erase(reducedCombos.begin() + i);
                    //--i;
                }
            }
            reducedCombos.push_back(retList);

            //auto a = std::make_shared<HsklList>(retList);
            //std::cout << a->toString() << std::endl;
            
            //std::cout << solveConditions[i]->combinations() << std::endl;
        }
        
        scoped_symbol_table = scoped_symbol_table_copy;
        
        return std::make_shared<HsklList>(evalList);
    }
    
    std::shared_ptr<HsklList> toList() {
        return toList({});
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
    
    std::shared_ptr<HsklType> operator^(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on smart list");
    }
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on smart list not been implemented yet because tom is laz");
    }
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on smart list not been implemented yet because tom is lazy");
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

std::shared_ptr<HsklType> HsklList::operator^(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on list");
}


std::shared_ptr<HsklType> HsklList::listIndex(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
        return value[otherInt->value];
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklList::listDifference(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
        std::vector<std::shared_ptr<HsklType>> list = value;
        for (int i = 0; i < otherInt->value.size(); ++i) list.push_back(otherInt->value[i]);
        return std::make_shared<HsklList>(list);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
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
    
    std::shared_ptr<HsklType> operator^(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on void");
    }
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override {
        throw std::runtime_error("Cannot perform operations on void");
    }
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override {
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
        if (std::stoi(input) == std::stof(input)) {
            return std::make_shared<HsklInteger>(std::stof(input));
        }
        else return std::make_shared<HsklInteger>(std::stof(input));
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
        case SmartList: {
            if (auto temp = std::dynamic_pointer_cast<HsklLazyList>(type)) {
                return std::make_shared<HsklLazyList>(temp->value, temp->conditions, temp->elemConstrNode, temp->otherNodes);
            }
            else std::runtime_error("Wrong type");
        }
            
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

bool patternMatch(SyntaxAnalyser::Node* typeSignature, SyntaxAnalyser::Node* testArg, std::shared_ptr<HsklSymbol> arg) {
    
    // TODO add another switch to make sure for proper type checking even though type checking is already alright probably
    
    switch (testArg->token.token) {
        case Lexer::Wildcard: {
            return true;
        }
            
        case Lexer::Identifier: {
            //std::shared_ptr<HsklVar> sym = addSymbolVar(testArg->token.value);
            if (std::dynamic_pointer_cast<HsklFunc>(arg)) {
                scoped_symbol_table.back()[testArg->token.value] = arg;
                return true;
            }
            else if (auto temp = std::dynamic_pointer_cast<HsklVar>(arg)) {
                std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
                *sym = *temp;
                scoped_symbol_table.back()[testArg->token.value] = sym;
                return true;
            }
            else if (auto temp = std::dynamic_pointer_cast<HsklBoundedVar>(arg)) {
                std::shared_ptr<HsklBoundedVar> sym = std::make_shared<HsklBoundedVar>();
                *sym = *temp;
                scoped_symbol_table.back()[testArg->token.value] = sym;
                return true;
            }
            else return true;
        }
            
        case Lexer::LSquareBracket: {
            if (auto argList = std::dynamic_pointer_cast<HsklList>(arg->getValue({}))) {
                if (argList->value.size() != testArg->children.size()) return false;
                
                for (int i = 0; i < testArg->children.size(); ++i) {
                    std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
                    sym->value = copyType(argList->value[i]);
                    
                    if (!patternMatch(typeSignature->children[0], testArg->children[i], sym)) return false;
                }
                
                return true;
            }
            else throw std::runtime_error("Arguements provided is not a list");
        }
            
        case Lexer::LBracket: {
            if (auto argTuple = std::dynamic_pointer_cast<HsklTuple>(arg->getValue({}))) {
                if (argTuple->value.size() != testArg->children.size()) return false;
                
                for (int i = 0; i < testArg->children.size(); ++i) {
                    std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
                    sym->value = copyType(argTuple->value[i]);
                    
                    if (!patternMatch(typeSignature->children[0], testArg->children[i], sym)) return false;
                }
                
                return true;
            }
            else throw std::runtime_error("Arguements provided is not a tuple");

        }
            
        case Lexer::Colon: {
            if (auto argList = std::dynamic_pointer_cast<HsklList>(arg->getValue({}))) {
                if (argList->value.size() == 0) return false;
                
                std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
                sym->value = copyType(argList->value[0]);
                
                if (!patternMatch(typeSignature->children[0], testArg->children[0], sym)) return false;
                
                argList->value.erase(argList->value.begin());
                
                std::shared_ptr<HsklVar> sym2 = std::make_shared<HsklVar>();
                sym2->value = copyType(argList);
                
                if (patternMatch(typeSignature, testArg->children[1], sym2)) return true;
            }
            else throw std::runtime_error("Arguements provided is not a list");
        }
            
        case Lexer::NumConstant:
        case Lexer::StringLiteral:
        case Lexer::CharLiteral:
        case Lexer::True:
        case Lexer::False: {
            std::shared_ptr<HsklType> compVar = getTypeFromString(typeSignature->token.token, testArg->token.value);
            std::shared_ptr<HsklType> condition = (*(arg->getValue({})) == *compVar);
            if (auto temp = std::dynamic_pointer_cast<HsklBool>(condition)) {
                if (temp->value) return true;
                else return false;
            }
            else throw std::runtime_error("Something has gone weird with boolean expressions");
        }
            
        default: {
            std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
            sym->value = copyType(arg->getValue({}));
            return patternMatch(typeSignature, testArg->children[0], sym);
        }
    }

    throw std::runtime_error("Pattern match error");
}

std::shared_ptr<HsklType> HsklFunc::getValue(std::vector<std::shared_ptr<HsklSymbol>> arguements) {
    
    if (showStackTrace) {
        for (int i = 0; i < traceDepth; ++i) std::cout << "  ";
        ++traceDepth;
        std::cout << "\e[0;36m" << "Calling " << "\e[0;33m" << identifier << "\e[0;35m ";
        for (int i = 0; i < arguements.size(); ++i) {
            if (std::dynamic_pointer_cast<HsklFunc>(arguements[i])) {
                std::cout << arguements[i]->identifier << " ";
            }
            else {
                if (auto a = std::dynamic_pointer_cast<HsklLazyList>(arguements[i]->getValue({}))) {
                    std::cout << "<HsklLazyList> ";
                }
                else {
                    std::cout << arguements[i]->getValue({})->toString() << " ";
                }
            }
        }
        std::cout << "\e[0;37m" << std::endl;
    }
    
    if (declarations.size() == 0) throw std::runtime_error(identifier + " is not defined");
    if (arguements.size() != typeSignature.size() - 1) throw std::runtime_error(identifier + " expects " + std::to_string(typeSignature.size() - 1) + " arguements but got " + std::to_string(arguements.size()));
    
    if (identifier == "show") {
        return getTypeFromString(Lexer::String, "\"" + arguements[0]->getValue({})->toString() + "\"");
    }
    
    else if (identifier == "putStrLn") {
        if (auto str = std::dynamic_pointer_cast<HsklList>(arguements[0]->value)) {
            for (int i = 0; i < str->value.size(); ++i) {
                std::cout << str->value[i]->toString();
            }
            std::cout << std::endl;
        }
        else throw std::runtime_error("putStrLn expects a String input");
        return std::shared_ptr<HsklVoid>();
    }
    
    else if (identifier == "print") {
        std::cout << arguements[0]->getValue({})->toString() << std::endl;
        return std::shared_ptr<HsklVoid>();
    }
            
    else {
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
        
        return execute(declarations[selectedDeclaration]->children.back());
    }
}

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

std::shared_ptr<HsklVar> addSymbolVar(std::string identifier) {
    if (isSymbolDefinedInScope(identifier)) throw std::runtime_error(identifier + " is already declared");
    std::shared_ptr<HsklVar> symbol = std::make_shared<HsklVar>();
    scoped_symbol_table.back()[identifier] = symbol;
    return symbol;
}

std::shared_ptr<HsklBoundedVar> addSymbolBoundedVar(std::string identifier) {
    if (isSymbolDefinedInScope(identifier)) throw std::runtime_error(identifier + " is already declared");
    std::shared_ptr<HsklBoundedVar> symbol = std::make_shared<HsklBoundedVar>();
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

std::map<std::string, int> recentFunctions;
int recursionLimit = 20;

void recursionChecker(std::string identifier) {
    if (!recentFunctions.count(identifier)) {
        recentFunctions[identifier] = 0;
        return;
    }
    
    if (++recentFunctions[identifier] > recursionLimit) {
        throw std::runtime_error("Function " + identifier + " has exceeded recursion limit of " + std::to_string(recursionLimit) + "\nUse -recursion flag to increase limit.");
    }
}

void functionComplete(std::string identifier) {
    --recentFunctions[identifier];
}

void propagateDependencies(SyntaxAnalyser::Node* node) {
    for (int i = 0; i < node->children.size(); ++i) {
        propagateDependencies(node->children[i]);
        for (int j = 0; j < dependencies[node->children[i]].size(); ++j) {
            bool match = false;
            for (int k = 0; k < dependencies[node].size(); ++k) {
                if (dependencies[node][k]->identifier == dependencies[node->children[i]][j]->identifier) {
                    match = true;
                    break;
                }
            }
            if (!match) dependencies[node].push_back(dependencies[node->children[i]][j]);
        }
    }
}

std::shared_ptr<HsklType> execute(SyntaxAnalyser::Node* node) {
    std::cout << SyntaxAnalyser::nonTerminalToString[node->nonTerminal] << " " << node->token.value << std::endl;
    
    callStack.push_back(node);
    if (!dependencies.count(node)) {
        std::vector<std::shared_ptr<HsklSymbol>> depTemp;
        dependencies[node] = depTemp;
    }
    
    switch(node->nonTerminal) {
        case SyntaxAnalyser::Program: {
            for (int i = 0; i < node->children.size(); ++i) execute(node->children[i]);
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::Module: {
            for (int i = 0; i < node->children.size(); ++i) execute(node->children[i]);
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::ModuleName: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::ImportStmt: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::TypeDecl: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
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
                    /*else if (node->children[0]->children.back()->nonTerminal == SyntaxAnalyser::Operand) {
                        std::cout << "Polymorphic " << node->children[0]->children.back()->token.value << std::endl;
                        Lexer::Token symbolType = node->children[0]->children.back()->token.token;
                        type = getHsklType(symbolType);
                    }
                    else std::cout << "Function output type not valid" << std::endl;*/
                }
                else { type = std::make_shared<HsklVoid>(); }
                
                std::shared_ptr<HsklFunc> symbol = addSymbolFunc(symbolName);
                
                symbol->value = type;
                symbol->typeSignature = node->children[0]->children;
                symbol->identifier = symbolName;
                
                symbol_table[node->token.value] = symbol;
                EXE_RETURN std::shared_ptr<HsklVoid>();
            }
            else if (node->children[0]->nonTerminal == SyntaxAnalyser::Equation) {
                std::string symbolName = node->token.value;
                
                getSymbol(symbolName)->declarations.push_back(node->children[0]);
                EXE_RETURN std::shared_ptr<HsklVoid>();
            }
            else {
                std::cout << SyntaxAnalyser::nonTerminalToString[node->children[0]->nonTerminal] << std::endl;
                std::cout << "Undefined AST" << std::endl;
            }
            break;
        }
            
        case SyntaxAnalyser::ClassDecl: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::InstanceDecl: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::DataDecl: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::Pattern: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::Expression: {
            if (node->token.token == Lexer::Otherwise) { EXE_RETURN std::make_shared<HsklBool>(true); }
            std::shared_ptr<HsklType> ret = execute(node->children[0]);
            EXE_RETURN ret;
        }
            
        case SyntaxAnalyser::UnaryExpression: {
            if (node->token.token == Lexer::Minus) {
                std::shared_ptr<HsklType> temp = execute(node->children[0]);
                if (auto tempConv = std::dynamic_pointer_cast<HsklInt>(temp)) {
                    std::shared_ptr<HsklType> ret = *std::make_shared<HsklInt>(0) - *tempConv;
                    EXE_RETURN ret;
                }
                if (auto tempConv = std::dynamic_pointer_cast<HsklInteger>(temp)) {
                    std::shared_ptr<HsklType> ret = *std::make_shared<HsklInteger>(0) - *tempConv;
                    EXE_RETURN ret;
                }
                if (auto tempConv = std::dynamic_pointer_cast<HsklFloat>(temp)) {
                    std::shared_ptr<HsklType> ret = *std::make_shared<HsklFloat>(0) - *tempConv;
                    EXE_RETURN ret;
                }
                if (auto tempConv = std::dynamic_pointer_cast<HsklBool>(temp)) {
                    std::shared_ptr<HsklType> ret = *std::make_shared<HsklBool>(0) - *tempConv;
                    EXE_RETURN ret;
                }
                if (auto tempConv = std::dynamic_pointer_cast<HsklChar>(temp)) {
                    std::shared_ptr<HsklType> ret = *std::make_shared<HsklChar>(0) - *tempConv;
                    EXE_RETURN ret;
                }
            }
            else throw std::runtime_error("Undefined unary expression");
        }
            
        case SyntaxAnalyser::Type: {
            std::shared_ptr<HsklType> ret = execute(node->children[0]);
            EXE_RETURN ret;
        }
            
        case SyntaxAnalyser::InfixExpr: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::IfExpr: {
            std::shared_ptr<HsklType> condition = execute(node->children[0]);
            if (auto condConvt = std::dynamic_pointer_cast<HsklBool>(condition)) {
                if (condConvt->value) {
                    std::shared_ptr<HsklType> ret = execute(node->children[1]);
                    EXE_RETURN ret;
                }
                else {
                    std::shared_ptr<HsklType> ret = execute(node->children[2]);
                    EXE_RETURN ret;
                }
            }
            else throw std::runtime_error("If condition does not evaluate to 0");
        }
            
        case SyntaxAnalyser::LetExpr: {
            std::string name = node->children[0]->token.value;
            
            std::shared_ptr<HsklBoundedVar> sym = addSymbolBoundedVar(name);
            sym->executionNode = node->children[1];
            //symbol_table[name] = sym;
            
            if (node->children.size() > 2) {
                std::shared_ptr<HsklType> ret = execute(node->children[2]);
                EXE_RETURN ret;
            }
            else { EXE_RETURN std::shared_ptr<HsklVoid>(); }
        }
            
        case SyntaxAnalyser::CaseExpr: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::LambdaExpr: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::FunctionApp: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::Literal: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::TuplePattern: {
            std::vector<std::shared_ptr<HsklType>> list;
            for (int i = 0; i < node->children.size(); ++i) {
                list.push_back(execute(node->children[i]));
            }
            EXE_RETURN std::make_shared<HsklTuple>(list);
        }
            
        case SyntaxAnalyser::ConstructorPattern: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::ListPattern: {
            // TODO dont like this change it at a later date
            if (node->children.size() == 1 and node->children[0]->nonTerminal == SyntaxAnalyser::ListRange) {
                std::shared_ptr<HsklType> ret = execute(node->children[0]);
                EXE_RETURN ret;
            }
            
            std::vector<std::shared_ptr<HsklType>> list;
            for (int i = 0; i < node->children.size(); ++i) {
                list.push_back(execute(node->children[i]));
            }
            EXE_RETURN std::make_shared<HsklList>(list);
        }
            
        case SyntaxAnalyser::LiteralPattern: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::SimpleType: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::FunctionType: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::TupleType: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::ListType: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::TypeVar: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::ConstructorType: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::LetDecl: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::BindPattern: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::TypeName: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::ClassName: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::Operand: {
            if (node->token.value.size() == 0) {
                std::shared_ptr<HsklType> ret = execute(node->children[0]);
                EXE_RETURN ret;
            }
            if (node->token.token == Lexer::LSquareBracket) {
                std::vector<std::shared_ptr<HsklType>> list;
                for (int i = 0; i < node->children.size(); ++i) {
                    list.push_back(execute(node->children[i]));
                }
                EXE_RETURN std::make_shared<HsklList>(list);
            }
            if (node->token.token == Lexer::Identifier) {
                std::vector<std::shared_ptr<HsklSymbol>> arguements;
                
                for (int i = 0; i < node->children.size(); ++i) {
                    std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
                    sym->identifier = node->token.value;
                    sym->value = execute(node->children[i]);
                    arguements.push_back(sym);
                }

                std::shared_ptr<HsklType> ret = getSymbol(node->token.value)->getValue(arguements);
                EXE_RETURN ret;
            }
            else {
                std::shared_ptr<HsklType> ret = getTypeFromString(node->token.token, node->token.value);
                EXE_RETURN ret;
            }
        }
            
        case SyntaxAnalyser::TypeSignature: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::Equation: {
            std::shared_ptr<HsklType> ret = execute(node->children[0]);
            EXE_RETURN ret;
        }
            
        case SyntaxAnalyser::UnitPattern: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::DoStmt: {
            for (int i = 0; i < node->children.size(); ++i) execute(node->children[i]);
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::BindingStmt: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::GuardStmt: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
        
        case SyntaxAnalyser::GuardExpr: {
            std::shared_ptr<HsklType> ret = execute(node->children[0]);
            EXE_RETURN ret;
        }
            
        case SyntaxAnalyser::GuardList: {
            std::shared_ptr<HsklType> cond;
            
            int childrenLength = node->children.size();
            
            if (node->children.back()->nonTerminal == SyntaxAnalyser::WhereClause) {
                for (int i = 0; i < node->children.back()->children.size(); ++i) {
                    execute(node->children.back()->children[i]);
                }
                --childrenLength;
            }
            
            for (int i = 0; i < childrenLength; ++i) {
                cond = execute(node->children[i]->children[0]);
                
                if (auto condBool = std::dynamic_pointer_cast<HsklBool>(cond)) {
                    if (condBool->value) {
                        std::shared_ptr<HsklType> ret = execute(node->children[i]->children[1]);
                        EXE_RETURN ret;
                    }
                }
                else throw std::runtime_error("Guard not returning a bool");
            }
        }
        
        case SyntaxAnalyser::ActionStmt: {
            std::shared_ptr<HsklType> ret = execute(node->children[0]);
            EXE_RETURN ret;
        }
            
        case SyntaxAnalyser::ReturnStmt: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::FunctionCall: {
            recursionChecker(node->token.value);
            
            enterScope();
            
            std::vector<std::shared_ptr<HsklSymbol>> arguements;
            
            std::vector<std::pair<int, int>> funcArgsPos = SyntaxAnalyser::higherOrderFunctionArgs[node->token.value];
            std::map<int, int> funcArgsMap;
            for (int i = 0; i < funcArgsPos.size(); ++i) {
                funcArgsMap[funcArgsPos[i].first] = funcArgsPos[i].second;
            }
            
            for (int i = 0; i < node->children.size(); ++i) {
                if (funcArgsMap.count(i)) {
                    if (node->children[i]->children.size() > 0 and node->children[i]->children[0]->nonTerminal == SyntaxAnalyser::LambdaExpr) {
                        
                        std::shared_ptr<HsklFunc> temp = std::make_shared<HsklFunc>();
                        for (int j = 0; j < node->children[i]->children[0]->children.size(); ++j) {
                            SyntaxAnalyser::Node* tempNode = new SyntaxAnalyser::Node({ SyntaxAnalyser::Operand });
                            tempNode->token.token = Lexer::Identifier;
                            tempNode->token.value = 'a' + i;
                            temp->typeSignature.push_back(tempNode);
                        }
                        
                        temp->identifier = "<LambdaExpr>";
                        temp->declarations.push_back(node->children[i]->children.back());
                        temp->declarations[0]->nonTerminal = SyntaxAnalyser::Equation;
                        
                        arguements.push_back(temp);
                    }
                    else {
                        arguements.push_back(getSymbol(node->children[i]->token.value));
                    }
                }
                else {
                    std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
                    sym->value = execute(node->children[i]);
                    arguements.push_back(sym);
                }
            }
            
            std::shared_ptr<HsklType> rtrnVal = getSymbol(node->token.value)->getValue(arguements);
            
            if (showStackTrace) {
                --traceDepth;
                for (int i = 0; i < traceDepth; ++i) std::cout << "  ";
                if (rtrnVal) {
                    if (auto a = std::dynamic_pointer_cast<HsklLazyList>(rtrnVal)) {
                        std::cout << "\e[0;36m" << "Return  " << "\e[0;33m" << getSymbol(node->token.value)->identifier << "\e[0;34m " << "<HsklLazyList>" << "\e[0;37m" << std::endl;
                    }
                    else std::cout << "\e[0;36m" << "Return  " << "\e[0;33m" << getSymbol(node->token.value)->identifier << "\e[0;34m " << rtrnVal->toString() << "\e[0;37m" << std::endl;
                }
                else {
                    std::cout << "\e[0;36m" << "Return  " << "\e[0;33m" << getSymbol(node->token.value)->identifier << "\e[0;37m" << std::endl;
                }
            }
            
            exitScope();
            
            functionComplete(node->token.value);
            
            EXE_RETURN rtrnVal;
        }
        
        case SyntaxAnalyser::Operator: {
            std::shared_ptr<HsklType> left = execute(node->children[0]);
            std::shared_ptr<HsklType> right = execute(node->children[1]);
            
            switch (node->token.token) {
                case Lexer::Circumflex: {
                    EXE_RETURN *left ^ *right;
                }
                    
                case Lexer::Star: {
                    EXE_RETURN *left * *right;
                }
                    
                case Lexer::Slash: {
                    EXE_RETURN *left / *right;
                }
                    
                case Lexer::Plus: {
                    EXE_RETURN *left + *right;
                }
                    
                case Lexer::Minus: {
                    EXE_RETURN *left - *right;
                }
                    
                case Lexer::LChevron: {
                    EXE_RETURN *left < *right;
                }
                    
                case Lexer::RChevron: {
                    EXE_RETURN *left > *right;
                }
                    
                case Lexer::LChevronEqual: {
                    EXE_RETURN *left <= *right;
                }
                    
                case Lexer::RChevronEqual: {
                    EXE_RETURN *left >= *right;
                }
                    
                case Lexer::SlashEqual: {
                    EXE_RETURN *left != *right;
                }
                    
                case Lexer::EqualEqual: {
                    EXE_RETURN *left == *right;
                }
                    
                case Lexer::PlusPlus: {
                    EXE_RETURN left->listConcat(*right);
                }
                    
                case Lexer::Colon: {
                    EXE_RETURN left->singleListConcat(*right);
                }
                    
                case Lexer::BSlashBSlash: {
                    EXE_RETURN left->listDifference(*right);
                }
                    
                case Lexer::ExclamationExclamation: {
                    EXE_RETURN left->listIndex(*right);
                }
                
                case Lexer::AmpersandAmpersand: {
                    if (auto leftBool = std::dynamic_pointer_cast<HsklBool>(left)) {

                        if (!leftBool->value) {
                            EXE_RETURN std::make_shared<HsklBool>(false);
                        }
                        
                        if (auto rightBool = std::dynamic_pointer_cast<HsklBool>(right)) {
                            EXE_RETURN std::make_shared<HsklBool>(rightBool->value);
                        }
                    }
                    throw std::runtime_error("Boolean operator has to be on boolean types");
                }
                
                case Lexer::BarBar: {
                    if (auto leftBool = std::dynamic_pointer_cast<HsklBool>(left)) {

                        if (leftBool->value) {
                            EXE_RETURN std::make_shared<HsklBool>(true);
                        }
                        
                        if (auto rightBool = std::dynamic_pointer_cast<HsklBool>(right)) {
                            EXE_RETURN std::make_shared<HsklBool>(rightBool->value);
                        }
                    }
                    throw std::runtime_error("Boolean operator has to be on boolean types");
                }
                    
                default: {
                    throw std::runtime_error("Invalid Operator");
                }
            }
        }
            
        case SyntaxAnalyser::List: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
        }
            
        case SyntaxAnalyser::Tuple: {
            EXE_RETURN std::shared_ptr<HsklVoid>();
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
            
            EXE_RETURN std::make_shared<HsklList>(list);
        }
            
        case SyntaxAnalyser::ListComprehension: {
            std::vector<std::pair<std::string, std::shared_ptr<HsklType>>> lists;
            std::vector<SyntaxAnalyser::Node*> nodeQualifiers;
            std::vector<SyntaxAnalyser::Node*> other;
            
            for (int i = 1; i < node->children.size(); ++i) {
                switch (node->children[i]->nonTerminal) {
                    case SyntaxAnalyser::BindingStmt: {
                        std::string name = node->children[i]->children[0]->token.value;
                        
                        std::shared_ptr<HsklType> value = execute(node->children[i]->children[1]);
                        
                        lists.push_back(std::make_pair(name, value));
                        
                        /*if (auto valueList = std::dynamic_pointer_cast<HsklList>(value)) {
                            lists.push_back(std::make_pair(name, valueList));
                        }
                        else throw std::runtime_error("Should be list");*/
                        break;
                    }
                    case SyntaxAnalyser::Operand:
                    case SyntaxAnalyser::Operator: {
                        nodeQualifiers.push_back(node->children[i]);
                        break;
                    }
                    case SyntaxAnalyser::LetExpr: {
                        for (int j = 0; j < node->children[i]->children.size(); ++j) {
                            switch (node->children[i]->children[j]->nonTerminal) {
                                case SyntaxAnalyser::FuncDecl: {
                                    other.push_back(node->children[i]->children[j]);
                                    break;
                                }
                                case SyntaxAnalyser::Expression: {
                                    nodeQualifiers.push_back(node->children[i]->children[j]);
                                    break;
                                }
                                default: {
                                    throw std::runtime_error("Unexpected node in list comprehension");
                                    break;
                                }
                            }
                        }
                        break;
                    }
                }
            }
            
            std::shared_ptr<HsklType> ret = std::make_shared<HsklLazyList>(lists, nodeQualifiers, node->children[0], other);
            EXE_RETURN ret;
            
            /*std::vector<std::pair<std::string, std::vector<std::shared_ptr<HsklVar>>>> vars = getAllListCombinations(lists);
            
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
            
            return std::make_shared<HsklList>(retList);*/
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

void print(SyntaxAnalyser::Node* n, int depth) {
    for (int i = 0; i < depth; ++i) std::cout << "  ";
    std::cout << "\e[0;36m" << SyntaxAnalyser::nonTerminalToString[n->nonTerminal];
    if (n->token.value != "") std::cout << "\e[0;33m " << Lexer::tokenToString[n->token.token] << "\e[0;35m " << n->token.value;
    std::cout << "\e[0;37m";
    
    for (int i = 0; i < Executer::dependencies[n].size(); ++i) {
        std::cout << " " << Executer::dependencies[n][i]->identifier;
    }
    std::cout << std::endl;
    
    for (int i = 0; i < n->children.size(); ++i)  print(n->children[i], depth + 1);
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
                else if (arg == "-recursion") {
                    if (i == argc - 1) throw std::runtime_error("recursion flag needs to be given a value");
                    Executer::recursionLimit = std::stoi(std::string(argv[++i]));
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
    
    //Executer::propagateDependencies(SyntaxAnalyser::root);
    //print(SyntaxAnalyser::root, 0);
}
