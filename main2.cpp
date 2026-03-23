#include <iostream>
#include <fstream>
#include <utility>
#include <algorithm>
#include <map>
#include <thread>
#include <chrono>

#include "lexer.h"
#include "syntax_analyser.h"
#include "executer.h"

bool dumpAST = false;
bool dumpTokens = false;
                    
int main(int argc, char* argv[]) {
    std::string filename;
                    
    if (argc != 2) {    
        for (int i = 1; i < argc; ++i) {
            if (argv[i][0] == '-') {
                std::string arg = std::string(argv[i]);
                                
                if (arg == "-trace") {
                    Executer::showStackTrace = true;
                }        
                else if (arg == "-ast") {
                    dumpAST = true;
                }
                else if (arg == "-tokens") {
                    dumpTokens = true;
                }
                else if (arg == "-recursion_limit") {
                    if (i == argc - 1) throw std::runtime_error("recursion flag needs to be given a value");
                    Executer::recursionLimit = std::stoi(std::string(argv[++i]));
                }
                else if (arg == "-enable_memo") {
                    Executer::noMemoisation = false;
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
    
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    
    Executer::addStdFunctions();
    
    std::vector<std::string> lines = Executer::readFile(filename);
    Lexer::getAllTokens(lines);
    
    std::vector<Lexer::TokenType> allTokens = Lexer::getTokens();
    
    if (dumpTokens) {
        for (int i = 0; i < allTokens.size(); ++i) std::cout << "\e[0;33m" << Lexer::tokenToString[allTokens[i].token] << " \e[0;35m" << allTokens[i].value << " \e[0;36m" << "loc<" << allTokens[i].lineNo << ":" << allTokens[i].charNo << ">\e[0;37m" << std::endl;
    }
    
    if (!SyntaxAnalyser::parse(allTokens)) {
        std::pair<int, std::vector<std::string>> errorSolutions = SyntaxAnalyser::attemptErrorRecovery(allTokens);
        
        for (int i = errorSolutions.second.size() - 1; i >= 0; --i) {
            std::cout << "\e[0;31mERROR\e[0;37m: "<< errorSolutions.second[i] << std::endl;
        }
        
        /*
        std::cout << "    _=,_    HARRY THE       " << std::endl;
        std::cout << " o_/6 /#\\   HASKELL HELPER " << std::endl;
        std::cout << " \\__ |##/                  " << std::endl;
        std::cout << "   '|--\\                   " << std::endl;
        std::cout << "    /   #'-.                " << std::endl;
        std::cout << "    \\#|_   _'-. .          " << std::endl;
        std::cout << "     |/ \\_( # |_/          " << std::endl;
        std::cout << "    C/ ,--___/              " << std::endl;
        */
         
        //std::cout << "\033[K";   // Clear the current line
        
        return 1;
    }
    
    if (dumpAST) SyntaxAnalyser::printAST();
    
    //std::cout << std::endl << "Output: " << std::endl;
    Executer::runWithStdFuncs(SyntaxAnalyser::getAST());
}   
