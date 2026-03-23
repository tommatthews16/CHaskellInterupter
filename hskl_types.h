#ifndef HSKL_TYPES
#define HSKL_TYPES

#include <string>
#include <vector>
#include <memory>
#include <map>

namespace SyntaxAnalyser {
    extern class Node;
}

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

extern std::map<Type, std::string> typeToString;

// TODO This should be changed it works but isnt brilliant
extern std::vector<SyntaxAnalyser::Node*> selectedDec;

class HsklVar;

class HsklType {
public:
    virtual ~HsklType() = default;
    
    Type type = Empty;
    
    // for HsklLazyLists
    // i need to get rid of this because its the same as dependencies in a node but its helps transfer them from a HsklType to SyntaxAnalyser::Node
    std::vector<std::shared_ptr<HsklVar>> fromWhichList;
    
    virtual std::vector<std::shared_ptr<HsklVar>> getFromWhichList() {
        return fromWhichList;
    }
    
    virtual std::shared_ptr<HsklType> copy() = 0;
    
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
    virtual std::shared_ptr<HsklType> operator%(HsklType& other) = 0;
    virtual std::shared_ptr<HsklType> listIndex(HsklType& other) = 0;
    virtual std::shared_ptr<HsklType> listDifference(HsklType& other) = 0;
    virtual std::shared_ptr<HsklType> listConcat(HsklType& other) = 0;
    virtual std::shared_ptr<HsklType> singleListConcat(HsklType& other) = 0;
};

class HsklSymbol {
public:
public:
    ~HsklSymbol() = default;
    
    std::string identifier;
    std::shared_ptr<HsklType> value;
    std::vector<SyntaxAnalyser::Node*> typeSignature;
    std::vector<SyntaxAnalyser::Node*> declarations;
    SyntaxAnalyser::Node* executionNode;
    
    virtual std::shared_ptr<HsklType> getValue(std::vector<std::shared_ptr<HsklSymbol>> arguements) = 0;
};

class HsklVar : public HsklSymbol {
public:
    std::shared_ptr<HsklType> getValue(std::vector<std::shared_ptr<HsklSymbol>> arguements) override;
};

class HsklFunc : public HsklSymbol {
public:
    std::shared_ptr<HsklType> getValue(std::vector<std::shared_ptr<HsklSymbol>> arguements) override;
};

class HsklBoundedVar : public HsklSymbol {
public:
    std::shared_ptr<HsklType> getValue(std::vector<std::shared_ptr<HsklSymbol>> arguements) override;
};

class HsklBool : public HsklType {
public:
    bool value;
    
    HsklBool(bool valueIn);
    
    std::shared_ptr<HsklType> copy() override;
    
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
    
    std::shared_ptr<HsklType> operator%(HsklType& other) override;
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override;
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override;
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override;
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other);
};

class HsklInt : public HsklType {
public:
    int value;
    
    HsklInt(int valueIn);
    
    std::shared_ptr<HsklType> copy() override;
    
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
    
    std::shared_ptr<HsklType> operator%(HsklType& other) override;
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override;
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override;
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override;
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) override;
};

class HsklInteger : public HsklType {
public:
    // should be infinite precision
    long value;
    
    HsklInteger(int valueIn);
    
    std::shared_ptr<HsklType> copy() override;
    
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
    
    std::shared_ptr<HsklType> operator%(HsklType& other) override;
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override;
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override;
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override;
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) override;
};

class HsklFloat : public HsklType {
public:
    float value;
    
    HsklFloat(float valueIn);
    
    std::shared_ptr<HsklType> copy() override;
    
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
    
    std::shared_ptr<HsklType> operator%(HsklType& other) override;
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override;
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override;
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override;
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) override;
};

class HsklDouble : public HsklType {
public:
    double value;
    
    HsklDouble(double valueIn);
    
    std::shared_ptr<HsklType> copy() override;
    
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
    
    std::shared_ptr<HsklType> operator%(HsklType& other) override;
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override;
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override;
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override;
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) override;
};

class HsklChar : public HsklType {
public:
    char value;
    
    HsklChar(char valueIn);
    
    std::shared_ptr<HsklType> copy() override;
    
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
    
    std::shared_ptr<HsklType> operator%(HsklType& other) override;
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override;
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override;
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override;
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) override;
};

class HsklList : public HsklType {
public:
    std::vector<std::shared_ptr<HsklType>> value;
    
    HsklList(std::vector<std::shared_ptr<HsklType>> valueIn);
    
    std::shared_ptr<HsklType> copy() override;
    
    std::vector<std::shared_ptr<HsklVar>> getFromWhichList() override;
    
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
    
    std::shared_ptr<HsklType> operator%(HsklType& other) override;
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override;
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override;

    std::shared_ptr<HsklType> listConcat(HsklType& other) override;
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) override;
};

class HsklTuple : public HsklType {
public:
    std::vector<std::shared_ptr<HsklType>> value;
    
    HsklTuple(std::vector<std::shared_ptr<HsklType>> valueIn);
    
    std::shared_ptr<HsklType> copy() override;
    
    std::vector<std::shared_ptr<HsklVar>> getFromWhichList() override;
    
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
    
    std::shared_ptr<HsklType> operator%(HsklType& other) override;
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override;
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override;
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override;
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other);
};

class HsklLazyList : public HsklType {
public:
    std::vector<std::pair<std::string, std::shared_ptr<HsklList>>> value;
    std::vector<SyntaxAnalyser::Node*> conditions;
    SyntaxAnalyser::Node* elemConstrNode;
    std::vector<SyntaxAnalyser::Node*> otherNodes;
    std::vector<std::shared_ptr<HsklBoundedVar>> boundedVars;
    std::vector<std::map<std::string, std::shared_ptr<HsklSymbol>>> frozen_scoped_symbol_table;
    
    int frontPointer = 0;
    
    std::vector<std::pair<std::string, std::vector<std::shared_ptr<HsklVar>>>> removeDups(std::vector<std::pair<std::string, std::vector<std::shared_ptr<HsklVar>>>> input);
    
    HsklLazyList(std::vector<std::pair<std::string, std::shared_ptr<HsklList>>> valueIn, std::vector<SyntaxAnalyser::Node*> conditionsIn,
                 SyntaxAnalyser::Node* elemConstrNodeIn, std::vector<SyntaxAnalyser::Node*> otherNodesIn);
    
    HsklLazyList(std::vector<std::pair<std::string, std::shared_ptr<HsklType>>> valueIn, std::vector<SyntaxAnalyser::Node*> conditionsIn,
                 SyntaxAnalyser::Node* elemConstrNodeIn, std::vector<SyntaxAnalyser::Node*> otherNodesIn);
    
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
    
    /*void print(SyntaxAnalyser::Node* n, int depth) {
        for (int i = 0; i < depth; ++i) std::cout << "  ";
        std::cout << "\e[0;36m" << SyntaxAnalyser::nonTerminalToString[n->nonTerminal];
        if (n->token.value != "") std::cout << "\e[0;33m " << Lexer::tokenToString[n->token.token] << "\e[0;35m " << n->token.value;
        std::cout << "\e[0;37m";
        
        for (int i = 0; i < Executer::dependencies[n].size(); ++i) {
            std::cout << " " << Executer::dependencies[n][i]->identifier;
        }
        std::cout << std::endl;
        
        for (int i = 0; i < n->children.size(); ++i) print(n->children[i], depth + 1);
    }*/
    
    std::shared_ptr<HsklList> toList(std::vector<SyntaxAnalyser::Node*> extraConditions);
    
    std::shared_ptr<HsklList> toList();
    
    std::shared_ptr<HsklType> copy() override;
    
    std::string toString();
    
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
    
    std::shared_ptr<HsklType> operator%(HsklType& other) override;
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override;
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override;
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override;
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other);
};

class HsklVoid : public HsklType {
public:
    HsklVoid();
    
    Type type = Void;
    
    std::shared_ptr<HsklType> copy() override;
    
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
    
    std::shared_ptr<HsklType> operator%(HsklType& other) override;
    
    std::shared_ptr<HsklType> listIndex(HsklType& other) override;
    
    std::shared_ptr<HsklType> listDifference(HsklType& other) override;
    
    std::shared_ptr<HsklType> listConcat(HsklType& other) override;
    
    std::shared_ptr<HsklType> singleListConcat(HsklType& other) override;
};

std::vector<std::pair<std::string, std::vector<std::shared_ptr<HsklVar>>>> getAllListCombinations(std::vector<std::pair<std::string, std::shared_ptr<HsklList>>> lists);

std::shared_ptr<HsklVar> addSymbolVar(std::string identifier);

std::shared_ptr<HsklBoundedVar> addSymbolBoundedVar(std::string identifier);

std::shared_ptr<HsklFunc> addSymbolFunc(std::string identifier);

#endif
