#ifndef EXECUTER_H
#define EXECUTER_H

#include <vector>
#include <map>
#include <memory>
#include <string>

#include "hskl_types.h"

namespace Executer {

//extern std::vector<SyntaxAnalyser::Node*> callStack;
extern std::map<std::string, std::shared_ptr<HsklSymbol>> symbol_table;
extern std::vector<std::map<std::string, std::shared_ptr<HsklSymbol>>> scoped_symbol_table;
extern int traceDepth;
extern bool showStackTrace;
extern bool noMemoisation;
extern bool deconstructFunctions;
extern std::map<std::string, int> recentFunctions;
extern int recursionLimit;
extern std::map<std::string, std::map<std::string, std::shared_ptr<HsklType>>> memoisedNodes;
extern std::map<std::shared_ptr<HsklSymbol>, std::map<std::string, std::shared_ptr<HsklType>>> memoisedFunctions;
extern std::map<std::shared_ptr<HsklSymbol>, std::map<std::string, SyntaxAnalyser::Node*>> memoisedFunctionsNode;
extern std::pair<int, int> currentFilePos;

void printErrorPositioning();
std::vector<std::string> readFile(std::string filename);
void enterScope();
void exitScope();
std::shared_ptr<HsklSymbol> getSymbol(std::string identifier);
std::shared_ptr<HsklSymbol> getSymbolExplicitFunc(std::string identifier);
std::shared_ptr<HsklType> getTypeFromString(Lexer::Token token, std::string input);
bool colonArguementParse(SyntaxAnalyser::Node* node, std::vector<std::shared_ptr<HsklType>> list);
bool patternMatch(SyntaxAnalyser::Node* typeSignature, SyntaxAnalyser::Node* testArg, std::shared_ptr<HsklSymbol> arg);
bool patternMatchForLet(SyntaxAnalyser::Node* testArg, std::shared_ptr<HsklSymbol> arg);
bool isSymbolDefined(std::string identifier);
bool isSymbolDefinedInScope(std::string identifier);
std::shared_ptr<HsklType> getHsklType(Lexer::Token token);
void recursionChecker(std::string identifier);
void functionComplete(std::string identifier);
std::string getDependenciesLookupString(SyntaxAnalyser::Node* node);
std::shared_ptr<HsklType> execute(SyntaxAnalyser::Node* node);
void run(SyntaxAnalyser::Node* node);
void addStdFunctions();
void runWithStdFuncs(SyntaxAnalyser::Node* node);

}

#endif
