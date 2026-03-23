#include "syntax_analyser.h"

#define FAILED pointer = startPointer; return NULL; delete node;
#define SUCCEED return node;
#define IS_MATCH temp != NULL
#define IS_MATCH_NODE node != NULL
#define MATCH_FAILED temp == NULL
#define MATCH_FAILED_NODE node == NULL
#define CURRENT_TOKEN_INC *(pointer++)

namespace SyntaxAnalyser {

std::map<NonTerminal, std::string> nonTerminalToString = {
    { Program,             "Program" },
    { Module,              "Module" },
    { ModuleName,          "ModuleName" },
    { ImportStmt,          "ImportStmt" },
    { TypeDecl,            "TypeDecl" },
    { FuncDecl,            "FuncDecl" },
    { ClassDecl,           "ClassDecl" },
    { InstanceDecl,        "InstanceDecl" },
    { DataDecl,            "DataDecl" },
    { Pattern,             "Pattern" },
    { Expression,          "Expression" },
    { Type,                "Type" },
    { InfixExpr,           "InfixExpr" },
    { IfExpr,              "IfExpr" },
    { LetExpr,             "LetExpr" },
    { CaseExpr,            "CaseExpr" },
    { LambdaExpr,          "LambdaExpr" },
    { FunctionApp,         "FunctionApp" },
    { Literal,             "Literal" },
    { ConstructorPattern,  "ConstructorPattern"},
    { TuplePattern,        "TuplePattern" },
    { ListPattern,         "ListPattern" },
    { SimpleType,          "SimpleType" },
    { FunctionType,        "FunctionType" },
    { TupleType,           "TupleType" },
    { ListType,            "ListType" },
    { TypeVar,             "TypeVar" },
    { ConstructorType,     "ConstructorType" },
    { LetDecl,             "LetDecl" },
    { BindPattern,         "BindPattern" },
    { TypeName,            "TypeName" },
    { ClassName,           "ClassName" },
    { Operand,             "Operand" },
    { TypeSignature,       "TypeSignature" },
    { Equation,            "Equation" },
    { UnitPattern,         "UnitPattern" },
    { DoStmt,              "DoStmt" },
    { BindingStmt,         "BindingStmt" },
    { GuardStmt,           "GuardStmt" },
    { ActionStmt,          "ActionStmt" },
    { ReturnStmt,          "ReturnStmt" },
    { FunctionCall,        "FunctionCall" },
    { Operator,            "Operator" },
    { List,                "List" },
    { ListConcatPattern,   "ListConcatPattern" },
    { Tuple,               "Tuple" },
    { ListRange,           "ListRange" },
    { ListComprehension,   "ListComprehension" },
    { GuardExpr,           "GuardExpr" },
    { WhereClause,         "WhereClause" },
    { GuardList,           "GuardList" },
    { OtherwiseGuard,      "OtherwiseGuard" },
    { FuncType,            "FuncType" },
    { UnaryExpression,     "UnaryExpression" },
    { FunctionDeconstruct, "FunctionDeconstruct" },
    { LetStmt,             "LetStmt"}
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

std::vector<Lexer::Token> typeConstructors = {
    Lexer::Maybe,
    Lexer::Either,
    Lexer::Just,
    Lexer::Nothing,
};

std::vector<std::string> createdTypes;
std::vector<std::string> createdClasses;
std::map<std::string, int> functionArguementsNo;
std::map<std::string, std::vector<std::pair<int, int>>> higherOrderFunctionArgs;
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

Node* root = nullptr;
std::vector<Lexer::TokenType> tokens;
POINTER_TYPE pointer;
std::map<POINTER_TYPE, std::map<std::string, char>> checkMap;
bool debug = false;
int loopMax = 1;
bool isFuncTypeCurrently = false;

std::vector<std::vector<Lexer::Token>> failedTokens;

int getOperatorPrecedence(Lexer::Token token) {
    return std::find(operatorsPrecedence.begin(), operatorsPrecedence.end(), token) - operatorsPrecedence.begin();
}

// DEBUG FUCNTION

void printNTokens(POINTER_TYPE pointer, int n) {
    for (int i = 0; i < n; ++i) std::cout << (pointer + i)->value << " ";
    std::cout << std::endl;
}

Node::~Node() {
    for (int i = 0; i < children.size(); ++i) delete children[i];
}

Node* Node::copy() {
    Node* temp = new Node();
    temp->nonTerminal = nonTerminal;
    temp->token = token;
    temp->dependencies = dependencies;
    
    for (int i = 0; i < children.size(); ++i) {
        temp->children.push_back(children[i]->copy());
    }
    return temp;
}

void Node::print(int depth, bool isLast, std::string prefix) {
    std::cout << prefix;
    if (depth > 0) {
        std::cout << "\e[0;34m" << (isLast ? "└── " : "├── ");
    }
    
    std::cout << "\e[0;36m" << nonTerminalToString[nonTerminal];
    if (token.value != "") {
        std::cout << "\e[0;33m " << Lexer::tokenToString[token.token]
                 << "\e[0;35m " << token.value;
    }
    std::cout << "\e[0;37m" << std::endl;

    std::string childPrefix = prefix;
    if (depth > 0) {
        childPrefix += isLast ? "     " : "\e[0;34m│\e[0m    ";
    }

    for (int i = 0; i < children.size(); ++i) {
        bool childIsLast = (i == children.size() - 1);
        children[i]->print(depth + 1, childIsLast, childPrefix);
    }
}

void Node::addDependencies(std::shared_ptr<HsklSymbol> sym) {
    bool match = false;
    for (int k = 0; k < dependencies.size(); ++k) {
        if (dependencies[k]->identifier == sym->identifier) {
            match = true;
            break;
        }
    }
    if (!match) dependencies.push_back(sym);
}

void Node::propagateDependencies() {
    int childrenSize = children.size();
    if (nonTerminal == FunctionDeconstruct) {
        --childrenSize;
        children.back()->propagateDependencies();
    }
        
    for (int i = 0; i < childrenSize; ++i) {
        children[i]->propagateDependencies();
        for (int j = 0; j < children[i]->dependencies.size(); ++j) {
            bool match = false;
            for (int k = 0; k < dependencies.size(); ++k) {
                if (dependencies[k]->identifier == children[i]->dependencies[j]->identifier) {
                    match = true;
                    break;
                }
            }
            if (!match) dependencies.push_back(children[i]->dependencies[j]);
        }
    }
}

std::string Node::getLookupStr() {
    std::string lookupStr = "";
    lookupStr = SyntaxAnalyser::nonTerminalToString[nonTerminal] + "|" + Lexer::tokenToString[token.token] + "|" + token.value + "|";
    for (int i = 0; i < children.size(); ++i) lookupStr += children[i]->getLookupStr();
        
    return lookupStr;
}

void Node::clearDependencies() {
    dependencies.clear();
    
    for (int i = 0; i < children.size(); ++i) children[i]->clearDependencies();
}

bool expect(Lexer::Token token) {
    if (pointer < tokens.end()) {
        if (pointer->token == token) return true;
        else {
            int index = std::distance(tokens.begin(), pointer);
            while (failedTokens.size() < index + 1) failedTokens.push_back(std::vector<Lexer::Token>{});
            failedTokens[index].push_back(token);
            return false;
        }
    }
    
    return false;
}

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

Node* letStmtParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ LetStmt });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }

    temp = patternParse();
    
    if (IS_MATCH) {
        node->children.push_back(temp);
        
        if (!expect(Lexer::Equal)) { FAILED }
        ++pointer;
        
        temp = expressionParse();
        node->children.push_back(temp);
        
        SUCCEED
    }
    
    FAILED
}

Node* letExprParse() {
    POINTER_TYPE startPointer = pointer;
    Node* node = new Node({ LetExpr });
    Node* temp;
    
    if (loopChecker(__func__)) { FAILED }
    
    if (!expect(Lexer::Let)) { FAILED }
    ++pointer;
    temp = letStmtParse();
    
    if (MATCH_FAILED) { FAILED }
    while (IS_MATCH) {
        node->children.push_back(temp);
        temp = letStmtParse();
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

Node* qualifierParse() {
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
    
    if (IS_MATCH) {
        for (int i = 0; i < funcArgsPos.size(); ++i) {
            functionArguementsNo.erase(args[funcArgsPos[i].first]->token.value);
        }
        
        node->children.push_back(temp);
        
        if (expect(Lexer::Where)) {
            
        }
        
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

std::pair<int, std::vector<std::string>> attemptErrorRecovery(std::vector<Lexer::TokenType> currentTokens) {
    reset();
    SyntaxAnalyser::parse(currentTokens);
    
    std::vector<std::vector<Lexer::Token>> tokensToTest = failedTokens;
    
    std::pair<int, std::string> optimalSolution = std::make_pair(0, "");
    std::vector<Lexer::TokenType> optimalTokens = currentTokens;
    
    for (int i = tokensToTest.size() - 1; i >= 0; --i) {
        for (int j = 0; j < tokensToTest[i].size(); ++j) {
            std::vector<Lexer::TokenType> testTokens = currentTokens;
            Lexer::TokenType originalToken = testTokens[i];
            testTokens[i].token = tokensToTest[i][j];
            testTokens[i].value = Lexer::literalTokenToString[tokensToTest[i][j]];
            
            reset();
            bool parsedSucessfully = parse(testTokens);
            int reachedPos = failedTokens.size();
            if (std::distance(tokens.begin(), pointer) > reachedPos) reachedPos = std::distance(tokens.begin(), pointer);
            
            if (parsedSucessfully) {
                return std::make_pair(reachedPos, std::vector<std::string>{"I think you meant " + Lexer::literalTokenToString[tokensToTest[i][j]] + " instead of " + Lexer::literalTokenToString[originalToken.token] + " on line " + std::to_string(originalToken.lineNo + 1) + "\n" + Lexer::input[originalToken.lineNo] + "\n" + std::string(originalToken.charNo - 1, ' ') + "^"});
            }
            else {
                if (reachedPos > optimalSolution.first) {
                    optimalSolution = std::make_pair(reachedPos, "I think you meant " + Lexer::literalTokenToString[tokensToTest[i][j]] + " instead of " + Lexer::literalTokenToString[originalToken.token] + " on line " + std::to_string(originalToken.lineNo + 1) + "\n" + Lexer::input[originalToken.lineNo] + "\n" + std::string(originalToken.charNo - 1, ' ') + "^");
                }
            }
        }
    }
    
    for (int i = tokensToTest.size() - 1; i >= 0; --i) {
        for (int j = 0; j < tokensToTest[i].size(); ++j) {
            std::vector<Lexer::TokenType> testTokens = currentTokens;
            Lexer::TokenType originalToken = testTokens[i - 1];
            testTokens.insert(testTokens.begin() + i, testTokens[i]);
            testTokens[i].token = tokensToTest[i][j];
            testTokens[i].value = Lexer::literalTokenToString[tokensToTest[i][j]];
            
            reset();
            bool parsedSucessfully = parse(testTokens);
            int reachedPos = failedTokens.size();
            if (std::distance(tokens.begin(), pointer) > reachedPos) reachedPos = std::distance(tokens.begin(), pointer);
            
            if (parsedSucessfully) {
                return std::make_pair(reachedPos, std::vector<std::string>{"I think your missing a " + Lexer::literalTokenToString[tokensToTest[i][j]] + " on line " + std::to_string(originalToken.lineNo + 1) + "\n" + Lexer::input[originalToken.lineNo] + "\n" + std::string(originalToken.charNo, ' ') + "^"});
            }
            else {
                if (reachedPos > optimalSolution.first) {
                    optimalSolution = std::make_pair(reachedPos, "I think your missing a " + Lexer::literalTokenToString[tokensToTest[i][j]] + " on line " + std::to_string(originalToken.lineNo + 1) + "\n" + Lexer::input[originalToken.lineNo] + "\n" + std::string(originalToken.charNo, ' ') + "^");
                    optimalTokens = testTokens;
                }
            }
        }
    }
    
    for (int i = tokensToTest.size() - 1; i >= 0; --i) {
        for (int j = 0; j < tokensToTest[i].size(); ++j) {
            std::vector<Lexer::TokenType> testTokens = currentTokens;
            Lexer::TokenType originalToken = testTokens[i];
            testTokens.erase(testTokens.begin() + i);
            
            reset();
            bool parsedSucessfully = parse(testTokens);
            int reachedPos = failedTokens.size();
            if (std::distance(tokens.begin(), pointer) > reachedPos) reachedPos = std::distance(tokens.begin(), pointer);
            
            if (parsedSucessfully) {
                return std::make_pair(reachedPos, std::vector<std::string>{"I think you added an extraneous " + Lexer::literalTokenToString[originalToken.token] + " on line " + std::to_string(originalToken.lineNo + 1) + "\n" + Lexer::input[originalToken.lineNo] + "\n" + std::string(originalToken.charNo, ' ') + "^"});
            }
            else {
                if (reachedPos > optimalSolution.first) {
                    optimalSolution = std::make_pair(reachedPos, "I think you added an extraneous " + Lexer::literalTokenToString[originalToken.token] + " on line " + std::to_string(originalToken.lineNo + 1) + "\n" + Lexer::input[originalToken.lineNo] + "\n" + std::string(originalToken.charNo, ' ') + "^");
                    optimalTokens = testTokens;
                }
            }
        }
    }
    
    std::pair<int, std::vector<std::string>> ret = attemptErrorRecovery(optimalTokens);
    
    ret.second.push_back(optimalSolution.second);
    
    return ret;
}

void reset() {
    checkMap.clear();
    isFuncTypeCurrently = false;
    createdTypeConstructors = { "IO" };
    createdTypes.clear();
    createdClasses.clear();
    higherOrderFunctionArgs.clear();
    failedTokens.clear();
}

void printAST() { root->print(); }

bool parse(std::vector<Lexer::TokenType> input) {
    tokens = input;
    pointer = tokens.begin();
    root = programParse();
    return pointer == tokens.end() - 1;
}

Node* getAST() { return root; }

}
