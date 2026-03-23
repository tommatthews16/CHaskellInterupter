#include <iostream>
#include <fstream>
#include <utility>
#include <algorithm>
#include <map>

#include "lexer.h"
#include "syntax_analyser.h"
#include "executer.h"

#define EXE_RETURN if (!std::dynamic_pointer_cast<HsklVoid>(ret) and !noMemoisation) memoisedNodes[nodeLookupStr][getDependenciesLookupString(node)] = ret; return ret;
#define SET_RET std::shared_ptr<HsklType> ret =

namespace Executer {

//std::vector<SyntaxAnalyser::Node*> callStack;
std::map<std::string, std::shared_ptr<HsklSymbol>> symbol_table;
std::vector<std::map<std::string, std::shared_ptr<HsklSymbol>>> scoped_symbol_table;
int traceDepth = 0;
bool showStackTrace = false;
bool noMemoisation = true;
bool deconstructFunctions = false;
std::map<std::string, int> recentFunctions;
int recursionLimit = 20;
std::map<std::string, std::map<std::string, std::shared_ptr<HsklType>>> memoisedNodes;
std::map<std::shared_ptr<HsklSymbol>, std::map<std::string, std::shared_ptr<HsklType>>> memoisedFunctions;
std::map<std::shared_ptr<HsklSymbol>, std::map<std::string, SyntaxAnalyser::Node*>> memoisedFunctionsNode;
std::pair<int, int> currentFilePos = std::make_pair(0,0);

void printErrorPositioning() {
    std::cout << "\e[0;31mERROR\e[0;37m on Line " << currentFilePos.first << " Char " << currentFilePos.second - 1 << std::endl;
    std::cout << Lexer::input[currentFilePos.first] << std::endl;
    std::cout << std::string(currentFilePos.second - 1, ' ') << "^" << std::endl;
}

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

void enterScope() {
    std::map<std::string, std::shared_ptr<HsklSymbol>> temp;
    scoped_symbol_table.push_back(temp);
    
    std::vector<std::string> temp2;
}

void exitScope() {
    scoped_symbol_table.pop_back();
}

std::shared_ptr<HsklSymbol> getSymbol(std::string identifier) {
    for (int i = scoped_symbol_table.size() - 1; i >= 0; --i) {
        if (scoped_symbol_table[i].count(identifier)) {
            scoped_symbol_table[i][identifier]->identifier = identifier;
            return scoped_symbol_table[i][identifier];
        }
    }
    printErrorPositioning();
    throw std::runtime_error(identifier + " is not defined");
}

std::shared_ptr<HsklSymbol> getSymbolExplicitFunc(std::string identifier) {
    for (int i = scoped_symbol_table.size() - 1; i >= 0; --i) {
        if (scoped_symbol_table[i].count(identifier)) {
            if (std::dynamic_pointer_cast<HsklFunc>(scoped_symbol_table[i][identifier])) {
                scoped_symbol_table[i][identifier]->identifier = identifier;
                return scoped_symbol_table[i][identifier];
            }
        }
    }
    printErrorPositioning();
    throw std::runtime_error(identifier + " is not defined");
}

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
    else {
        printErrorPositioning();
        throw std::runtime_error("failed to get type from string");
    }
}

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
            // Got to be a better way of doing this
            if (auto argList = std::dynamic_pointer_cast<HsklList>(arg->getValue({}))) {
                if (argList->value.size() != testArg->children.size()) return false;
                
                for (int i = 0; i < testArg->children.size(); ++i) {
                    std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
                    sym->value = argList->value[i]->copy();
                    
                    if (!patternMatch(typeSignature->children[0], testArg->children[i], sym)) return false;
                }
                
                return true;
            }
            else if (auto argList = std::dynamic_pointer_cast<HsklLazyList>(arg->getValue({}))->toList()) {
                if (argList->value.size() != testArg->children.size()) return false;
                
                for (int i = 0; i < testArg->children.size(); ++i) {
                    std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
                    sym->value = argList->value[i]->copy();
                    
                    if (!patternMatch(typeSignature->children[0], testArg->children[i], sym)) return false;
                }
                
                return true;
            }
            else {
                printErrorPositioning();
                throw std::runtime_error("Arguements provided is not a list");
            }
        }
            
        case Lexer::LBracket: {
            if (auto argTuple = std::dynamic_pointer_cast<HsklTuple>(arg->getValue({}))) {
                if (argTuple->value.size() != testArg->children.size()) return false;
                
                for (int i = 0; i < testArg->children.size(); ++i) {
                    std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
                    sym->value = argTuple->value[i]->copy();
                    
                    if (!patternMatch(typeSignature->children[0], testArg->children[i], sym)) return false;
                }
                
                return true;
            }
            else {
                printErrorPositioning();
                throw std::runtime_error("Arguements provided is not a tuple");
            }

        }
            
        case Lexer::Colon: {
            // Got to be a better way of doing this
            if (auto argList = std::dynamic_pointer_cast<HsklList>(arg->getValue({}))) {
                if (argList->value.size() == 0) return false;
                
                std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
                sym->value = argList->value[0]->copy();
                
                if (!patternMatch(typeSignature->children[0], testArg->children[0], sym)) return false;
                
                argList->value.erase(argList->value.begin());
                
                std::shared_ptr<HsklVar> sym2 = std::make_shared<HsklVar>();
                sym2->value = argList->copy();
                
                if (patternMatch(typeSignature, testArg->children[1], sym2)) return true;
            }
            else if (auto argList = std::dynamic_pointer_cast<HsklLazyList>(arg->getValue({}))->toList()) {
                if (argList->value.size() == 0) return false;
                
                std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
                sym->value = argList->value[0]->copy();
                
                if (!patternMatch(typeSignature->children[0], testArg->children[0], sym)) return false;
                
                argList->value.erase(argList->value.begin());
                
                std::shared_ptr<HsklVar> sym2 = std::make_shared<HsklVar>();
                sym2->value = argList->copy();
                
                if (patternMatch(typeSignature, testArg->children[1], sym2)) return true;
            }
            else {
                printErrorPositioning();
                throw std::runtime_error("Arguements provided is not a list");
            }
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
            else {
                printErrorPositioning();
                throw std::runtime_error("Something has gone weird with boolean expressions");
            }
        }
            
        default: {
            std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
            sym->value = arg->getValue({})->copy();
            return patternMatch(typeSignature, testArg->children[0], sym);
        }
    }
    printErrorPositioning();
    throw std::runtime_error("Pattern match error");
}

bool patternMatchForLet(SyntaxAnalyser::Node* testArg, std::shared_ptr<HsklSymbol> arg) {
    // TODO add another switch to make sure for proper type checking even though type checking is already alright probably
    
    switch (testArg->token.token) {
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
            // Got to be a better way of doing this
            if (auto argList = std::dynamic_pointer_cast<HsklList>(arg->getValue({}))) {
                if (argList->value.size() != testArg->children.size()) return false;
                
                for (int i = 0; i < testArg->children.size(); ++i) {
                    std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
                    sym->value = argList->value[i]->copy();
                    
                    if (!patternMatchForLet(testArg->children[i], sym)) return false;
                }
                
                return true;
            }
            else if (auto argList = std::dynamic_pointer_cast<HsklLazyList>(arg->getValue({}))->toList()) {
                if (argList->value.size() != testArg->children.size()) return false;
                
                for (int i = 0; i < testArg->children.size(); ++i) {
                    std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
                    sym->value = argList->value[i]->copy();
                    
                    if (!patternMatchForLet(testArg->children[i], sym)) return false;
                }
                
                return true;
            }
            else {
                printErrorPositioning();
                throw std::runtime_error("Arguements provided is not a list");
            }
        }
            
        case Lexer::LBracket: {
            if (auto argTuple = std::dynamic_pointer_cast<HsklTuple>(arg->getValue({}))) {
                if (argTuple->value.size() != testArg->children.size()) return false;
                
                for (int i = 0; i < testArg->children.size(); ++i) {
                    std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
                    sym->value = argTuple->value[i]->copy();
                    
                    if (!patternMatchForLet(testArg->children[i], sym)) return false;
                }
                
                return true;
            }
            else {
                printErrorPositioning();
                throw std::runtime_error("Arguements provided is not a tuple");
            }

        }
            
        case Lexer::Colon: {
            // Got to be a better way of doing this
            if (auto argList = std::dynamic_pointer_cast<HsklList>(arg->getValue({}))) {
                if (argList->value.size() == 0) return false;
                
                std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
                sym->value = argList->value[0]->copy();
                
                if (!patternMatchForLet(testArg->children[0], sym)) return false;
                
                argList->value.erase(argList->value.begin());
                
                std::shared_ptr<HsklVar> sym2 = std::make_shared<HsklVar>();
                sym2->value = argList->copy();
                
                if (patternMatchForLet(testArg->children[1], sym2)) return true;
            }
            else if (auto argList = std::dynamic_pointer_cast<HsklLazyList>(arg->getValue({}))->toList()) {
                if (argList->value.size() == 0) return false;
                
                std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
                sym->value = argList->value[0]->copy();
                
                if (!patternMatchForLet(testArg->children[0], sym)) return false;
                
                argList->value.erase(argList->value.begin());
                
                std::shared_ptr<HsklVar> sym2 = std::make_shared<HsklVar>();
                sym2->value = argList->copy();
                
                if (patternMatchForLet(testArg->children[1], sym2)) return true;
            }
            else {
                printErrorPositioning();
                throw std::runtime_error("Arguements provided is not a list");
            }
        }
            
        default: {
            std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
            sym->value = arg->getValue({})->copy();
            return patternMatchForLet(testArg->children[0], sym);
        }
    }
    printErrorPositioning();
    throw std::runtime_error("Pattern match error");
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

void recursionChecker(std::string identifier) {
    if (!recentFunctions.count(identifier)) {
        recentFunctions[identifier] = 0;
        return;
    }
    
    if (++recentFunctions[identifier] > recursionLimit) {
        throw std::runtime_error("Function " + identifier + " has exceeded recursion limit of " + std::to_string(recursionLimit) + "\nUse -recursion_limit flag to increase limit.");
    }
}

void functionComplete(std::string identifier) {
    --recentFunctions[identifier];
}

std::string getDependenciesLookupString(SyntaxAnalyser::Node* node) {
    std::string mapLookup = "";
    for (int i = 0; i < node->dependencies.size(); ++i) {
        // TODO fix this incase it receives a function
        if (std::dynamic_pointer_cast<HsklFunc>(getSymbol(node->dependencies[i]->identifier))) continue;
        if (std::dynamic_pointer_cast<HsklLazyList>(getSymbol(node->dependencies[i]->identifier)->getValue({}))) continue;
            
        mapLookup += getSymbol(node->dependencies[i]->identifier)->getValue({})->toString() + "|";
    }
    
    return mapLookup;
}

void print(SyntaxAnalyser::Node* n, int depth, std::map<std::string, int> combinations) {
    for (int i = 0; i < depth; ++i) std::cout << "  ";
    std::cout << "\e[0;36m" << SyntaxAnalyser::nonTerminalToString[n->nonTerminal];
    if (n->token.value != "") std::cout << "\e[0;33m " << Lexer::tokenToString[n->token.token] << "\e[0;35m " << n->token.value;
    std::cout << "\e[0;37m";
    
    int coms = 1;
    
    for (int i = 0; i < n->dependencies.size(); ++i) {
        std::cout << " " << n->dependencies[i]->identifier << ": " << combinations[n->dependencies[i]->identifier];
        coms *= combinations[n->dependencies[i]->identifier];
    }
    std::cout << " Total: " << coms << std::endl;
    
    for (int i = 0; i < n->children.size(); ++i) print(n->children[i], depth + 1, combinations);
}

std::shared_ptr<HsklType> execute(SyntaxAnalyser::Node* node) {
    //node->print();
    //std::cout << SyntaxAnalyser::nonTerminalToString[node->nonTerminal] << " " << node->token.value << std::endl;
    
    if (node->token.lineNo) currentFilePos = std::make_pair(node->token.lineNo, node->token.charNo);
    
    /*callStack.push_back(node);
    if (!dependencies.count(node)) {
        std::vector<std::shared_ptr<HsklSymbol>> depTemp;
        dependencies[node] = depTemp;
    }*/
    
    std::string nodeLookupStr;
    if (!noMemoisation) {
        nodeLookupStr = node->getLookupStr();
        if (memoisedNodes.count(nodeLookupStr)) {
            std::string mapLookup = getDependenciesLookupString(node);
            if (mapLookup.size() > 0 and memoisedNodes[nodeLookupStr].count(mapLookup)) {
                return memoisedNodes[nodeLookupStr][mapLookup];
            }
        }
        else {
            std::map<std::string, std::shared_ptr<HsklType>> temp;
            memoisedNodes[nodeLookupStr] = temp;
        }
    }
    
    switch(node->nonTerminal) {
        case SyntaxAnalyser::Program: {
            for (int i = 0; i < node->children.size(); ++i) execute(node->children[i]);
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::Module: {
            for (int i = 0; i < node->children.size(); ++i) execute(node->children[i]);
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::ModuleName: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::ImportStmt: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::TypeDecl: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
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
                SET_RET std::shared_ptr<HsklVoid>();
                EXE_RETURN
            }
            else if (node->children[0]->nonTerminal == SyntaxAnalyser::Equation) {
                std::string symbolName = node->token.value;
                
                getSymbol(symbolName)->declarations.push_back(node->children[0]);
                SET_RET std::shared_ptr<HsklVoid>();
                EXE_RETURN
            }
            else {
                std::cout << SyntaxAnalyser::nonTerminalToString[node->children[0]->nonTerminal] << std::endl;
                std::cout << "Undefined AST" << std::endl;
            }
            break;
        }
            
        case SyntaxAnalyser::ClassDecl: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::InstanceDecl: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::DataDecl: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::Pattern: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::Expression: {
            if (node->token.token == Lexer::Otherwise) {
                SET_RET std::make_shared<HsklBool>(true);
                EXE_RETURN
            }
            SET_RET execute(node->children[0]);
            EXE_RETURN
        }
            
        case SyntaxAnalyser::UnaryExpression: {
            if (node->token.token == Lexer::Minus) {
                std::shared_ptr<HsklType> temp = execute(node->children[0]);
                if (auto tempConv = std::dynamic_pointer_cast<HsklInt>(temp)) {
                    SET_RET *std::make_shared<HsklInt>(0) - *tempConv;
                    EXE_RETURN
                }
                if (auto tempConv = std::dynamic_pointer_cast<HsklInteger>(temp)) {
                    SET_RET *std::make_shared<HsklInteger>(0) - *tempConv;
                    EXE_RETURN
                }
                if (auto tempConv = std::dynamic_pointer_cast<HsklFloat>(temp)) {
                    SET_RET *std::make_shared<HsklFloat>(0) - *tempConv;
                    EXE_RETURN
                }
                if (auto tempConv = std::dynamic_pointer_cast<HsklBool>(temp)) {
                    SET_RET *std::make_shared<HsklBool>(0) - *tempConv;
                    EXE_RETURN
                }
                if (auto tempConv = std::dynamic_pointer_cast<HsklChar>(temp)) {
                    SET_RET *std::make_shared<HsklChar>(0) - *tempConv;
                    EXE_RETURN
                }
            }
            else {
                printErrorPositioning();
                throw std::runtime_error("Undefined unary expression");
            }
        }
            
        case SyntaxAnalyser::Type: {
            SET_RET execute(node->children[0]);
            EXE_RETURN
        }
            
        case SyntaxAnalyser::InfixExpr: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::IfExpr: {
            std::shared_ptr<HsklType> condition = execute(node->children[0]);
            if (auto condConvt = std::dynamic_pointer_cast<HsklBool>(condition)) {
                if (condConvt->value) {
                    SET_RET execute(node->children[1]);
                    
                    if (deconstructFunctions) {
                        SyntaxAnalyser::Node* condNode = node->children[0];
                        *node = *node->children[1];
                        condNode->propagateDependencies();
                        for (int i = 0; i < condNode->dependencies.size(); ++i) node->addDependencies(condNode->dependencies[i]);
                    }
                    
                    EXE_RETURN
                }
                else {
                    SET_RET execute(node->children[2]);
                    
                    if (deconstructFunctions) {
                        SyntaxAnalyser::Node* condNode = node->children[0];
                        *node = *node->children[2];
                        condNode->propagateDependencies();
                        for (int i = 0; i < condNode->dependencies.size(); ++i) node->addDependencies(condNode->dependencies[i]);
                    }
                    
                    EXE_RETURN
                }
            }
            else {
                printErrorPositioning();
                throw std::runtime_error("If condition does not evaluate to 0");
            }
        }
            
        case SyntaxAnalyser::LetExpr: {
            /*if (node->children.size() == 1) { // Ive changed this from 1 to 2 but this may ruin stuff
                std::string name = node->children[0]->token.value;
                
                std::shared_ptr<HsklBoundedVar> sym = addSymbolBoundedVar(name);
                
                sym->executionNode = node->children[0]->children[0]->children[0];
                
                SET_RET std::shared_ptr<HsklVoid>();
                EXE_RETURN
            }*/
            
            // The let expressions are a mess they should be one and then come to 2 but somehwere it is going wrong
            if (node->children.size() == 1) { // Ive changed this from 1 to 2 but this may ruin stuff
                std::string name = node->children[0]->token.value;
                
                std::shared_ptr<HsklBoundedVar> sym = addSymbolBoundedVar(name);
                
                sym->executionNode = node->children[0]->children[0]->children[0];
                
                SET_RET std::shared_ptr<HsklVoid>();
                EXE_RETURN
            }
            else if (node->children.size() == 2 and node->children[0]->children.size() == 0) { // Ive changed this from 1 to 2 but this may ruin stuff
                std::string name = node->children[0]->token.value;
                
                std::shared_ptr<HsklBoundedVar> sym = addSymbolBoundedVar(name);
                
                sym->executionNode = node->children[1]->children[0];
                
                SET_RET std::shared_ptr<HsklVoid>();
                EXE_RETURN
            }
            else {
                for (int i = 0; i < node->children.size() - 1; ++i) {
                    if (node->children[i]->nonTerminal == SyntaxAnalyser::LetStmt) {
                        // This removing the binding and they are frozen by value no good
                        
                        std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
                        
                        sym->value = execute(node->children[i]->children[1]->children[0]);
                        patternMatchForLet(node->children[i]->children[0], sym);
                    }
                    else {
                        std::string name = node->children[i]->token.value;
                        
                        std::shared_ptr<HsklBoundedVar> sym = addSymbolBoundedVar(name);
                        
                        sym->executionNode = node->children[i]->children[0]->children[0];
                    }
                }
                
                //symbol_table[name] = sym;
                
                *node = *node->children.back();
                
                SET_RET execute(node->children.back());
                EXE_RETURN
            }
        }
            
        case SyntaxAnalyser::CaseExpr: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::LambdaExpr: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::FunctionApp: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::Literal: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::TuplePattern: {
            std::vector<std::shared_ptr<HsklType>> list;
            for (int i = 0; i < node->children.size(); ++i) {
                list.push_back(execute(node->children[i]));
            }
            SET_RET std::make_shared<HsklTuple>(list);
            EXE_RETURN
        }
            
        case SyntaxAnalyser::ConstructorPattern: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::ListPattern: {
            // TODO dont like this change it at a later date
            if (node->children.size() == 1 and node->children[0]->nonTerminal == SyntaxAnalyser::ListRange) {
                SET_RET execute(node->children[0]);
                EXE_RETURN
            }
            
            std::vector<std::shared_ptr<HsklType>> list;
            for (int i = 0; i < node->children.size(); ++i) {
                list.push_back(execute(node->children[i]));
            }
            SET_RET std::make_shared<HsklList>(list);
            EXE_RETURN
        }
            
        case SyntaxAnalyser::LiteralPattern: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::SimpleType: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::FunctionType: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::TupleType: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::ListType: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::TypeVar: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::ConstructorType: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::LetDecl: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::BindPattern: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::TypeName: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::ClassName: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::Operand: {
            if (node->token.value.size() == 0) {
                SET_RET execute(node->children[0]);
                EXE_RETURN
            }
            if (node->token.token == Lexer::LSquareBracket) {
                std::vector<std::shared_ptr<HsklType>> list;
                for (int i = 0; i < node->children.size(); ++i) {
                    list.push_back(execute(node->children[i]));
                }
                SET_RET std::make_shared<HsklList>(list);
                EXE_RETURN
            }
            if (node->token.token == Lexer::Identifier) {
                std::vector<std::shared_ptr<HsklSymbol>> arguements;
                
                for (int i = 0; i < node->children.size(); ++i) {
                    std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
                    sym->identifier = node->token.value;
                    sym->value = execute(node->children[i]);
                    arguements.push_back(sym);
                }
                
                SET_RET getSymbol(node->token.value)->getValue(arguements);
                
                if (auto temp = std::dynamic_pointer_cast<HsklBoundedVar>(getSymbol(node->token.value))) {
                    *node = *temp->executionNode;
                }
                else {
                    std::vector<std::shared_ptr<HsklVar>> listDeps = getSymbol(node->token.value)->value->getFromWhichList();
                    
                    for (int i = 0; i < listDeps.size(); ++i) {
                        node->addDependencies(listDeps[i]);
                    }
                        
                    //node->addDependencies(getSymbol(node->token.value));
                }
                
                EXE_RETURN
            }
            else {
                SET_RET getTypeFromString(node->token.token, node->token.value);
                EXE_RETURN
            }
        }
            
        case SyntaxAnalyser::TypeSignature: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::Equation: {
            SET_RET execute(node->children[0]);
            EXE_RETURN
        }
            
        case SyntaxAnalyser::UnitPattern: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::DoStmt: {
            for (int i = 0; i < node->children.size(); ++i) execute(node->children[i]);
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::BindingStmt: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::GuardStmt: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
        
        case SyntaxAnalyser::GuardExpr: {
            SET_RET execute(node->children[0]);
            EXE_RETURN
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
                        SET_RET execute(node->children[i]->children[1]);
                        EXE_RETURN
                    }
                }
                else {
                    printErrorPositioning();
                    throw std::runtime_error("Guard not returning a bool");
                }
            }
        }
        
        case SyntaxAnalyser::ActionStmt: {
            SET_RET execute(node->children[0]);
            EXE_RETURN
        }
            
        case SyntaxAnalyser::ReturnStmt: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::FunctionCall: {
            recursionChecker(node->token.value);
            
            if (showStackTrace) {
                if (node->children.size() > 0) {
                    for (int i = 0; i < Executer::traceDepth; ++i) std::cout << "  ";
                    std::cout << "\e[0;36m" << "GetArgs " << "\e[0;33m" << node->token.value << "\e[0;37m" << std::endl;
                }
                ++traceDepth;
            }
            
            enterScope();
            
            std::vector<std::shared_ptr<HsklSymbol>> arguements;
            
            std::vector<std::pair<int, int>> funcArgsPos = SyntaxAnalyser::higherOrderFunctionArgs[node->token.value];
            std::map<int, int> funcArgsMap;
            for (int i = 0; i < funcArgsPos.size(); ++i) {
                funcArgsMap[funcArgsPos[i].first] = funcArgsPos[i].second;
            }
            
            std::string mapLookup = "";
            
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
                        
                        mapLookup += node->children[i]->token.value + "|";
                    }
                }
                else {
                    std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
                    
                    sym->executionNode = node->children[i];
                    sym->value = execute(node->children[i]);
                    
                    node->propagateDependencies();
                    for (int j = 0; j < node->children[i]->dependencies.size(); ++j) {
                        if (auto a = std::dynamic_pointer_cast<HsklVar>(node->children[i]->dependencies[j])) { sym->value->fromWhichList.push_back(a);
                        }
                    }
                    arguements.push_back(sym);

                    if (!std::dynamic_pointer_cast<HsklLazyList>(sym->value)) mapLookup += sym->value->toString();
                }
            }
            
            std::shared_ptr<HsklSymbol> sym = getSymbolExplicitFunc(node->token.value);
            
            SET_RET std::shared_ptr<HsklVoid>();
            
            if (showStackTrace) --traceDepth;
            
            bool isMemoised = false;
            if (!noMemoisation and memoisedFunctions.count(sym) and memoisedFunctions[sym].count(mapLookup)) {                
                isMemoised = true;
                
                if (showStackTrace) {
                    for (int i = 0; i < Executer::traceDepth; ++i) std::cout << "  ";
                    ++traceDepth;
                    std::cout << "\e[0;36m" << "Calling " << "\e[0;33m" << sym->identifier << "\e[0;35m ";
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
                
                ret = memoisedFunctions[sym][mapLookup];
                selectedDec.push_back(memoisedFunctionsNode[sym][mapLookup]);
            }
            else {
                if (!memoisedFunctions.count(sym)) {
                    std::map<std::string, std::shared_ptr<HsklType>> temp;
                    memoisedFunctions[sym] = temp;
                }
                ret = sym->getValue(arguements);
                
                if (sym->identifier != "print" and sym->identifier != "putStrLn" and sym->identifier != "show") {
                    memoisedFunctions[sym][mapLookup] = ret;
                    memoisedFunctionsNode[sym][mapLookup] = selectedDec.back();
                }
            }
            
            if (showStackTrace) {
                --traceDepth;
                for (int i = 0; i < traceDepth; ++i) std::cout << "  ";
                if (ret) {
                    if (auto a = std::dynamic_pointer_cast<HsklLazyList>(ret)) {
                        std::cout << "\e[0;36m" << "Return  " << "\e[0;33m" << sym->identifier << "\e[0;34m " << "<HsklLazyList>";
                        if (isMemoised) std::cout << "\e[0;32m" << " [MEMOISED]";
                        std::cout << "\e[0;37m" << std::endl;
                    }
                    else {
                        std::cout << "\e[0;36m" << "Return  " << "\e[0;33m" << sym->identifier << "\e[0;34m " << ret->toString();
                        if (isMemoised) std::cout << "\e[0;32m" << " [MEMOISED]";
                        std::cout << "\e[0;37m" << std::endl;
                    }
                }
                else {
                    std::cout << "\e[0;36m" << "Return  " << "\e[0;33m" << sym->identifier << "\e[0;37m" << std::endl;
                }
            }
            
            functionComplete(node->token.value);
            
            if (deconstructFunctions) {
                if (sym and selectedDec.size() > 0) {
                    *node = *selectedDec.back();
                    selectedDec.pop_back();
                }
            }
            
            exitScope();
            
            EXE_RETURN
        }
        
        case SyntaxAnalyser::Operator: {
            std::shared_ptr<HsklType> left = execute(node->children[0]);
            std::shared_ptr<HsklType> right = execute(node->children[1]);
            
            switch (node->token.token) {
                case Lexer::Circumflex: {
                    SET_RET *left ^ *right;
                    EXE_RETURN
                }
                    
                case Lexer::Star: {
                    SET_RET *left * *right;
                    EXE_RETURN
                }
                    
                case Lexer::Slash: {
                    SET_RET *left / *right;
                    EXE_RETURN
                }
                    
                case Lexer::Plus: {
                    SET_RET *left + *right;
                    EXE_RETURN
                }
                    
                case Lexer::Minus: {
                    SET_RET *left - *right;
                    EXE_RETURN
                }
                    
                case Lexer::LChevron: {
                    SET_RET *left < *right;
                    EXE_RETURN
                }
                    
                case Lexer::RChevron: {
                    SET_RET *left > *right;
                    EXE_RETURN
                }
                    
                case Lexer::LChevronEqual: {
                    SET_RET *left <= *right;
                    EXE_RETURN
                }
                    
                case Lexer::RChevronEqual: {
                    SET_RET *left >= *right;
                    EXE_RETURN
                }
                    
                case Lexer::SlashEqual: {
                    SET_RET *left != *right;
                    EXE_RETURN
                }
                    
                case Lexer::EqualEqual: {
                    SET_RET *left == *right;
                    EXE_RETURN
                }
                    
                case Lexer::PlusPlus: {
                    SET_RET left->listConcat(*right);
                    EXE_RETURN
                }
                    
                case Lexer::Colon: {
                    SET_RET left->singleListConcat(*right);
                    EXE_RETURN
                }
                    
                case Lexer::BSlashBSlash: {
                    SET_RET left->listDifference(*right);
                    EXE_RETURN
                }
                    
                case Lexer::ExclamationExclamation: {
                    SET_RET left->listIndex(*right);
                    EXE_RETURN
                }
                
                case Lexer::AmpersandAmpersand: {
                    if (auto leftBool = std::dynamic_pointer_cast<HsklBool>(left)) {
                        
                        if (!leftBool->value) {
                            SET_RET std::make_shared<HsklBool>(false);
                            
                            if (deconstructFunctions) *node = *node->children[0];
                            
                            EXE_RETURN
                        }
                        
                        if (auto rightBool = std::dynamic_pointer_cast<HsklBool>(right)) {
                            SET_RET std::make_shared<HsklBool>(rightBool->value);
                            
                            if (!rightBool->value and deconstructFunctions) *node = *node->children[1];
                            
                            EXE_RETURN
                        }
                    }
                    printErrorPositioning();
                    throw std::runtime_error("Boolean operator has to be on boolean types");
                }
                
                case Lexer::BarBar: {
                    if (auto leftBool = std::dynamic_pointer_cast<HsklBool>(left)) {
                        
                        if (leftBool->value) {
                            SET_RET std::make_shared<HsklBool>(true);
                            
                            if (deconstructFunctions) *node = *node->children[0];
                            
                            EXE_RETURN
                        }
                        
                        if (auto rightBool = std::dynamic_pointer_cast<HsklBool>(right)) {
                            SET_RET std::make_shared<HsklBool>(rightBool->value);
                            
                            if (rightBool->value and deconstructFunctions) *node = *node->children[1];
                            
                            EXE_RETURN
                        }
                    }
                    printErrorPositioning();
                    throw std::runtime_error("Boolean operator has to be on boolean types");
                }
                    
                default: {
                    printErrorPositioning();
                    throw std::runtime_error("Invalid Operator");
                }
            }
        }
            
        case SyntaxAnalyser::List: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
        }
            
        case SyntaxAnalyser::Tuple: {
            SET_RET std::shared_ptr<HsklVoid>();
            EXE_RETURN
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
            
            SET_RET std::make_shared<HsklList>(list);
            EXE_RETURN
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
                        other.push_back(node->children[i]);
                        /*for (int j = 0; j < node->children[i]->children.size(); ++j) {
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
                        }*/
                        break;
                    }
                }
            }
            
            SET_RET std::make_shared<HsklLazyList>(lists, nodeQualifiers, node->children[0], other);
            EXE_RETURN
            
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
                 
    //SyntaxAnalyser::getAST()->print();
        
    run(SyntaxAnalyser::getAST());
}
    
void runWithStdFuncs(SyntaxAnalyser::Node* node) {
    execute(node);
            
    if (!symbol_table.count("main")) throw std::runtime_error("Main function not defined");
    
    symbol_table["main"]->getValue({});
}

}
