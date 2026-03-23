#ifndef SYNTAX_ANALYSER
#define SYNTAX_ANALYSER

#include <iostream>
#include <fstream>
#include <utility>
#include <algorithm>
#include <map>
#include <vector>

#include "lexer.h"
#include "hskl_types.h"

#define POINTER_TYPE std::vector<Lexer::TokenType>::iterator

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
    FunctionDeconstruct,
    LetStmt
};

extern std::map<NonTerminal, std::string> nonTerminalToString;
extern std::vector<Lexer::Token> defaultTypes;
extern std::vector<Lexer::Token> typeConstructors;
extern std::vector<std::string> createdTypes;
extern std::vector<std::string> createdClasses;
extern std::map<std::string, int> functionArguementsNo;
extern std::map<std::string, std::vector<std::pair<int, int>>> higherOrderFunctionArgs;
extern std::vector<std::string> createdTypeConstructors;
extern std::vector<Lexer::Token> operatorsPrecedence;
extern bool debug;
extern int loopMax;
extern bool isFuncTypeCurrently;

class Node {
public:
    ~Node();
    
    NonTerminal nonTerminal;
    Lexer::TokenType token;
    std::vector<Node*> children;
    
    std::vector<std::shared_ptr<HsklSymbol>> dependencies;
    
    Node* copy();
    void print(int depth = 0, bool isLast = true, std::string prefix = "");
    void addDependencies(std::shared_ptr<HsklSymbol> sym);
    void propagateDependencies();
    std::string getLookupStr();
    
    void clearDependencies();
};

extern Node* root;
extern std::vector<Lexer::TokenType> tokens;
extern POINTER_TYPE pointer;
extern std::map<POINTER_TYPE, std::map<std::string, char>> checkMap;

extern std::vector<std::vector<Lexer::Token>> failedTokens;

int getOperatorPrecedence(Lexer::Token token);
void printNTokens(POINTER_TYPE pointer, int n);
bool expect(Lexer::Token token);
bool loopChecker(std::string input);
void voidShenanigans(POINTER_TYPE startPointer);
Node* retryWithBrackets(Node* (*originalFunction)());

Node* typeNameParse();
Node* classNameParse();
Node* tupleTypeParse();
Node* listTypeParse();
Node* typeParse();
Node* operatorParse();
Node* operandParse();
Node* unaryExprParse();
Node* constructorPatternParse();
Node* tuplePatternParse();
Node* listPatternParse();
Node* unitPatternParse();
Node* patternParse();
Node* ifExprParse();
Node* letExprParse();
Node* lambdaExprParse();
Node* caseExprParse();
Node* infixExprParse();
Node* qualifierParse();
Node* listComprehensionParse();
Node* expressionParse();
Node* typeSignatureParse();
Node* functionCallParse();
Node* letExprDoParse();
Node* bindingParse();
Node* guardParse();
Node* actionParse();
Node* returnParse();
Node* monadParse();
Node* doParse();
Node* whereClauseParse();
Node* guardExprParse();
Node* guardListParse();
Node* equationParse();
Node* functionDeclParse();
Node* dataDeclParse();
Node* typeDeclParse();
Node* classDeclParse();
Node* instanceDeclParse();
Node* importParse();
Node* declerationParse();
Node* moduleParse();
Node* programParse();

std::pair<int, std::vector<std::string>> attemptErrorRecovery(std::vector<Lexer::TokenType> currentTokens);

void reset();

void printAST();
bool parse(std::vector<Lexer::TokenType> input);
Node* getAST();

}

#endif
