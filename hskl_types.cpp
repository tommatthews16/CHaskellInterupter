#include "hskl_types.h"
#include "syntax_analyser.h"
#include "executer.h"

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

std::vector<SyntaxAnalyser::Node*> selectedDec;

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

HsklBool::HsklBool(bool valueIn) {
    type = Bool;
    value = valueIn;
}

std::shared_ptr<HsklType> HsklBool::copy() {
    std::shared_ptr<HsklBool> temp = std::make_shared<HsklBool>(value);
    temp->fromWhichList = getFromWhichList();
    return temp;
}

std::string HsklBool::toString() {
    if (value) return "True";
    else return "False";
}

std::shared_ptr<HsklType> HsklBool::operator==(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
        return std::make_shared<HsklBool>(value == otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklBool::operator>(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
        return std::make_shared<HsklBool>(value > otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklBool::operator<(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
        return std::make_shared<HsklBool>(value < otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklBool::operator>=(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
        return std::make_shared<HsklBool>(value >= otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklBool::operator<=(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
        return std::make_shared<HsklBool>(value != otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklBool::operator!=(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
        return std::make_shared<HsklBool>(value != otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklBool::operator*(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
        return std::make_shared<HsklBool>(value * otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklBool::operator/(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
        return std::make_shared<HsklBool>(value / otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklBool::operator+(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
        return std::make_shared<HsklBool>(value + otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklBool::operator-(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklBool*>(&other)){
        return std::make_shared<HsklBool>(value - otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklBool::operator^(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on bool");
}

std::shared_ptr<HsklType> HsklBool::operator%(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on bool");
}

std::shared_ptr<HsklType> HsklBool::listIndex(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on bool");
}

std::shared_ptr<HsklType> HsklBool::listDifference(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on bool");
}

std::shared_ptr<HsklType> HsklBool::listConcat(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on bool");
}

std::shared_ptr<HsklType> HsklBool::singleListConcat(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
        std::vector<std::shared_ptr<HsklType>> list = { std::make_shared<HsklBool>(value) };
        for (int i = 0; i < otherInt->value.size(); ++i) list.push_back(otherInt->value[i]);
        return std::make_shared<HsklList>(list);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

HsklInt::HsklInt(int valueIn) {
    type = Int;
    value = valueIn;
}

std::shared_ptr<HsklType> HsklInt::copy() {
    std::shared_ptr<HsklInt> temp = std::make_shared<HsklInt>(value);
    temp->fromWhichList = getFromWhichList();
    return temp;
}

std::string HsklInt::toString() {
    return std::to_string(value);
}

std::shared_ptr<HsklType> HsklInt::operator==(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
        return std::make_shared<HsklBool>(value == otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInt::operator>(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
        return std::make_shared<HsklBool>(value > otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInt::operator<(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
        return std::make_shared<HsklBool>(value < otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInt::operator>=(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
        return std::make_shared<HsklBool>(value >= otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInt::operator<=(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
        return std::make_shared<HsklBool>(value < otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInt::operator!=(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
        return std::make_shared<HsklBool>(value != otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInt::operator*(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
        return std::make_shared<HsklInt>(value * otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInt::operator/(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
        return std::make_shared<HsklInt>(value / otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInt::operator+(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
        return std::make_shared<HsklInt>(value + otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInt::operator-(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
        return std::make_shared<HsklInt>(value - otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInt::operator^(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
        return std::make_shared<HsklInt>(std::pow(value, otherInt->value));
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInt::operator%(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
        return std::make_shared<HsklInt>(value % otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInt::listIndex(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on bool");
}

std::shared_ptr<HsklType> HsklInt::listDifference(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on bool");
}

std::shared_ptr<HsklType> HsklInt::listConcat(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on int");
}

std::shared_ptr<HsklType> HsklInt::singleListConcat(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
        std::vector<std::shared_ptr<HsklType>> list = { std::make_shared<HsklInt>(value) };
        for (int i = 0; i < otherInt->value.size(); ++i) list.push_back(otherInt->value[i]);
        return std::make_shared<HsklList>(list);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

HsklInteger::HsklInteger(int valueIn) {
    type = Integer;
    value = valueIn;
}

std::shared_ptr<HsklType> HsklInteger::copy() {
    std::shared_ptr<HsklInteger> temp = std::make_shared<HsklInteger>(value);
    temp->fromWhichList = getFromWhichList();
    return temp;
}

std::string HsklInteger::toString() {
    return std::to_string(value);
}

std::shared_ptr<HsklType> HsklInteger::operator==(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
        return std::make_shared<HsklBool>(value == otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInteger::operator>(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
        return std::make_shared<HsklBool>(value > otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInteger::operator<(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
        return std::make_shared<HsklBool>(value < otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInteger::operator>=(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
        return std::make_shared<HsklBool>(value >= otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInteger::operator<=(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
        return std::make_shared<HsklBool>(value <= otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInteger::operator!=(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
        return std::make_shared<HsklBool>(value != otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInteger::operator*(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
        return std::make_shared<HsklInteger>(value * otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInteger::operator/(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
        return std::make_shared<HsklInteger>(value / otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInteger::operator+(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
        return std::make_shared<HsklInteger>(value + otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInteger::operator-(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
        return std::make_shared<HsklInteger>(value - otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInteger::operator^(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
        return std::make_shared<HsklInteger>(std::pow(value, otherInt->value));
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInteger::operator%(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
        return std::make_shared<HsklInteger>(value % otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklInteger::listIndex(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on integer");
}

std::shared_ptr<HsklType> HsklInteger::listDifference(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on integer");
}

std::shared_ptr<HsklType> HsklInteger::listConcat(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on integer");
}

std::shared_ptr<HsklType> HsklInteger::singleListConcat(HsklType& other) {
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

HsklFloat::HsklFloat(float valueIn) {
    type = Float;
    value = valueIn;
}

std::shared_ptr<HsklType> HsklFloat::copy() {
    std::shared_ptr<HsklFloat> temp = std::make_shared<HsklFloat>(value);
    temp->fromWhichList = getFromWhichList();
    return temp;
}

std::string HsklFloat::toString() {
    return std::to_string(value);
}

std::shared_ptr<HsklType> HsklFloat::operator==(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
        return std::make_shared<HsklBool>(value == otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklFloat::operator>(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
        return std::make_shared<HsklBool>(value > otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklFloat::operator<(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
        return std::make_shared<HsklBool>(value < otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklFloat::operator>=(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
        return std::make_shared<HsklBool>(value >= otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklFloat::operator<=(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
        return std::make_shared<HsklBool>(value <= otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklFloat::operator!=(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
        return std::make_shared<HsklBool>(value != otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklFloat::operator*(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
        return std::make_shared<HsklFloat>(value * otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklFloat::operator/(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
        return std::make_shared<HsklFloat>(value / otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklFloat::operator+(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
        return std::make_shared<HsklFloat>(value + otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklFloat::operator-(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
        return std::make_shared<HsklFloat>(value - otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklFloat::operator^(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklFloat*>(&other)){
        return std::make_shared<HsklFloat>(std::pow(value, otherInt->value));
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklFloat::operator%(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on float");
}

std::shared_ptr<HsklType> HsklFloat::listIndex(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on float");
}

std::shared_ptr<HsklType> HsklFloat::listDifference(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on float");
}

std::shared_ptr<HsklType> HsklFloat::listConcat(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on float");
}

std::shared_ptr<HsklType> HsklFloat::singleListConcat(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
        std::vector<std::shared_ptr<HsklType>> list = { std::make_shared<HsklFloat>(value) };
        for (int i = 0; i < otherInt->value.size(); ++i) list.push_back(otherInt->value[i]);
        return std::make_shared<HsklList>(list);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

HsklDouble::HsklDouble(double valueIn) {
    type = Double;
    value = valueIn;
}

std::shared_ptr<HsklType> HsklDouble::copy() {
    std::shared_ptr<HsklDouble> temp = std::make_shared<HsklDouble>(value);
    temp->fromWhichList = getFromWhichList();
    return temp;
}

std::string HsklDouble::toString() {
    return std::to_string(value);
}

std::shared_ptr<HsklType> HsklDouble::operator==(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
        return std::make_shared<HsklBool>(value == otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklDouble::operator>(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
        return std::make_shared<HsklBool>(value > otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklDouble::operator<(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
        return std::make_shared<HsklBool>(value < otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklDouble::operator>=(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
        return std::make_shared<HsklBool>(value >= otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklDouble::operator<=(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
        return std::make_shared<HsklBool>(value <= otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklDouble::operator!=(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
        return std::make_shared<HsklBool>(value != otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklDouble::operator*(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
        return std::make_shared<HsklDouble>(value * otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklDouble::operator/(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
        return std::make_shared<HsklDouble>(value / otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklDouble::operator+(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
        return std::make_shared<HsklDouble>(value + otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklDouble::operator-(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
        return std::make_shared<HsklDouble>(value - otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklDouble::operator^(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklDouble*>(&other)){
        return std::make_shared<HsklDouble>(std::pow(value, otherInt->value));
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklDouble::operator%(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on double");
}

std::shared_ptr<HsklType> HsklDouble::listIndex(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on double");
}

std::shared_ptr<HsklType> HsklDouble::listDifference(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on double");
}

std::shared_ptr<HsklType> HsklDouble::listConcat(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on double");
}

std::shared_ptr<HsklType> HsklDouble::singleListConcat(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
        std::vector<std::shared_ptr<HsklType>> list = { std::make_shared<HsklDouble>(value) };
        for (int i = 0; i < otherInt->value.size(); ++i) list.push_back(otherInt->value[i]);
        return std::make_shared<HsklList>(list);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

HsklChar::HsklChar(char valueIn) {
    type = Char;
    value = valueIn;
}

std::shared_ptr<HsklType> HsklChar::copy() {
    std::shared_ptr<HsklChar> temp = std::make_shared<HsklChar>(value);
    temp->fromWhichList = getFromWhichList();
    return temp;
}

std::string HsklChar::toString() {
    std::string s(1, value);
    return s;
}

std::shared_ptr<HsklType> HsklChar::operator==(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
        return std::make_shared<HsklBool>(value == otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklChar::operator>(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
        return std::make_shared<HsklBool>(value > otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklChar::operator<(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
        return std::make_shared<HsklBool>(value < otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklChar::operator>=(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
        return std::make_shared<HsklBool>(value >= otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklChar::operator<=(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
        return std::make_shared<HsklBool>(value <= otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklChar::operator!=(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
        return std::make_shared<HsklBool>(value != otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklChar::operator*(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
        return std::make_shared<HsklChar>(value * otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklChar::operator/(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
        return std::make_shared<HsklChar>(value / otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklChar::operator+(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
        return std::make_shared<HsklChar>(value + otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklChar::operator-(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklChar*>(&other)){
        return std::make_shared<HsklChar>(value - otherInt->value);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklChar::operator^(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on char");
}

std::shared_ptr<HsklType> HsklChar::operator%(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on char");
}

std::shared_ptr<HsklType> HsklChar::listIndex(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on char");
}

std::shared_ptr<HsklType> HsklChar::listDifference(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on char");
}

std::shared_ptr<HsklType> HsklChar::listConcat(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on char");
}

std::shared_ptr<HsklType> HsklChar::singleListConcat(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
        std::vector<std::shared_ptr<HsklType>> list = { std::make_shared<HsklChar>(value) };
        for (int i = 0; i < otherInt->value.size(); ++i) list.push_back(otherInt->value[i]);
        return std::make_shared<HsklList>(list);
    }
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

HsklTuple::HsklTuple(std::vector<std::shared_ptr<HsklType>> valueIn) {
    type = Tuple;
    value = valueIn;
}

std::shared_ptr<HsklType> HsklTuple::copy() {
    std::shared_ptr<HsklTuple> temp = std::make_shared<HsklTuple>(value);
    temp->fromWhichList = getFromWhichList();
    return temp;
}

std::vector<std::shared_ptr<HsklVar>> HsklTuple::getFromWhichList() {
    std::vector<std::shared_ptr<HsklVar>> temp;
    
    for (int i = 0; i < value.size(); ++i) {
        std::vector<std::shared_ptr<HsklVar>> temp2 = value[i]->getFromWhichList();
        for (int j = 0; j < temp2.size(); ++j) {
            temp.push_back(temp2[j]);
        }
    }
    
    return temp;
}

std::string HsklTuple::toString() {
    std::string output = "(";
    
    if (value.size() > 0) output += value[0]->toString();
    for (int i = 1; i < value.size(); ++i) output += ", " + value[i]->toString();
    output += ")";
    
    return output;
}

std::shared_ptr<HsklType> HsklTuple::operator==(HsklType& other){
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

std::shared_ptr<HsklType> HsklTuple::operator>(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on tuple");
}

std::shared_ptr<HsklType> HsklTuple::operator<(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on tuple");
}

std::shared_ptr<HsklType> HsklTuple::operator>=(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on tuple");
}

std::shared_ptr<HsklType> HsklTuple::operator<=(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on tuple");
}

std::shared_ptr<HsklType> HsklTuple::operator!=(HsklType& other){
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

std::shared_ptr<HsklType> HsklTuple::operator*(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on tuple");
}

std::shared_ptr<HsklType> HsklTuple::operator/(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on tuple");
}

std::shared_ptr<HsklType> HsklTuple::operator+(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on tuple");
}

std::shared_ptr<HsklType> HsklTuple::operator-(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on tuple");
}

std::shared_ptr<HsklType> HsklTuple::operator^(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on tuple");
}

std::shared_ptr<HsklType> HsklTuple::operator%(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on tuple");
}

std::shared_ptr<HsklType> HsklTuple::listIndex(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on tuple");
}

std::shared_ptr<HsklType> HsklTuple::listDifference(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on tuple");
}

std::shared_ptr<HsklType> HsklTuple::listConcat(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on tuple");
}

std::shared_ptr<HsklType> HsklTuple::singleListConcat(HsklType& other) {
    throw std::runtime_error("Cannot perform operations on tuple");
}

std::vector<std::pair<std::string, std::vector<std::shared_ptr<HsklVar>>>> HsklLazyList::removeDups(std::vector<std::pair<std::string, std::vector<std::shared_ptr<HsklVar>>>> input) {
    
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

HsklLazyList::HsklLazyList(std::vector<std::pair<std::string, std::shared_ptr<HsklList>>> valueIn, std::vector<SyntaxAnalyser::Node*> conditionsIn,
    SyntaxAnalyser::Node* elemConstrNodeIn, std::vector<SyntaxAnalyser::Node*> otherNodesIn) {
    type = SmartList;
    conditions = conditionsIn;
    elemConstrNode = elemConstrNodeIn;
    value = valueIn;
    otherNodes = otherNodesIn;
    frozen_scoped_symbol_table = Executer::scoped_symbol_table;
}

HsklLazyList::HsklLazyList(std::vector<std::pair<std::string, std::shared_ptr<HsklType>>> valueIn, std::vector<SyntaxAnalyser::Node*> conditionsIn,
    SyntaxAnalyser::Node* elemConstrNodeIn, std::vector<SyntaxAnalyser::Node*> otherNodesIn) {
    type = SmartList;
    conditions = conditionsIn;
    elemConstrNode = elemConstrNodeIn;
    otherNodes = otherNodesIn;
    frozen_scoped_symbol_table = Executer::scoped_symbol_table;
    
    for (int i = 0; i < valueIn.size(); ++i) {
        if (auto temp = std::dynamic_pointer_cast<HsklList>(valueIn[i].second)) {
            value.push_back(std::make_pair(valueIn[i].first, temp));
        }
        else if (auto temp = std::dynamic_pointer_cast<HsklLazyList>(valueIn[i].second)) {
            for (int j = 0; j < temp->value.size(); ++j) {
                value.push_back(temp->value[j]);
            }
            for (int j = 0; j < temp->conditions.size(); ++j) {
                conditions.push_back(temp->conditions[j]->copy());
            }
            for (int j = 0; j < temp->otherNodes.size(); ++j) {
                otherNodes.push_back(temp->otherNodes[j]->copy());
            }
            
            // TODO fix this if its not straight forward
            //elemConstrNode = temp->elemConstrNode;
            
            // TODO WRONGGGGG
            std::shared_ptr<HsklBoundedVar> sym = std::make_shared<HsklBoundedVar>();
            sym->identifier = valueIn[i].first;
            sym->executionNode = temp->elemConstrNode;
            boundedVars.push_back(sym);
            
            /*compositeVars[valueIn[i].first] = boolEvaluator(temp->elemConstrNode, NULL);
            
            std::string name = valueIn[i].first;
            std::shared_ptr<HsklBoundedVar> sym = std::make_shared<HsklBoundedVar>();
            
            // TODO add these checks back
            //if (Executer::isSymbolDefinedInScope(identifier)) throw std::runtime_error(identifier + " is already declared");
            
            SolveNode* newConstrNode = boolEvaluator(elemConstrNode, NULL);
            newConstrNode->getDependenciesFromChildren();
            newConstrNode->makeNodesMimicSolveNodes();
            
            elemConstrNode = newConstrNode->node;*/
            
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

std::shared_ptr<HsklType> HsklLazyList::copy() {
    std::shared_ptr<HsklLazyList> temp = std::make_shared<HsklLazyList>(value, conditions, elemConstrNode, otherNodes);
    temp->frozen_scoped_symbol_table = frozen_scoped_symbol_table;
    return temp;
}

void print(SyntaxAnalyser::Node* n, int depth, std::map<std::shared_ptr<HsklSymbol>, int> combinations) {
    for (int i = 0; i < depth; ++i) std::cout << "  ";
    std::cout << "\e[0;36m" << SyntaxAnalyser::nonTerminalToString[n->nonTerminal];
    if (n->token.value != "") std::cout << "\e[0;33m " << Lexer::tokenToString[n->token.token] << "\e[0;35m " << n->token.value;
    std::cout << "\e[0;37m";
    
    int coms = 1;
    
    for (int i = 0; i < n->dependencies.size(); ++i) {
        std::cout << " " << n->dependencies[i]->identifier << ": " << combinations[n->dependencies[i]];
        coms *= combinations[n->dependencies[i]];
    }
    std::cout << " Total: " << coms << std::endl;
    
    for (int i = 0; i < n->children.size(); ++i) print(n->children[i], depth + 1, combinations);
}

class LazyListTree {
public:
    // No Comments needed work it out yourself but its a pretty sick little algorithm oooooooh yhhhhh
    
    LazyListTree() = default;
    
    LazyListTree(std::string identifierIn) {
        identifier = identifierIn;
    }
    
    std::vector<std::shared_ptr<HsklVar>> potentialValues;
    
    std::vector<LazyListTree*> children;
    
    std::string identifier;
    
    int valuePointer = 0;
    
    static std::map<LazyListTree*, LazyListTree*> cachedSubstr;
    static std::map<LazyListTree*, std::vector<std::vector<std::shared_ptr<HsklVar>>>> cachedSubstrVars;
    
    void resetValuePointer() {
        valuePointer = 0;
        for (int i = 0; i < children.size(); ++i) children[i]->resetValuePointer();
    }
    
    std::vector<std::shared_ptr<HsklVar>> getRandomValue() {
        std::vector<std::shared_ptr<HsklVar>> ret;
        if (children.size() == 0) return ret;
        
        int index = std::rand() % children.size();
        
        ret = children[index]->getRandomValue();
        
        ret.push_back(potentialValues[index]);
        
        return ret;
    }
    
    std::vector<std::shared_ptr<HsklVar>> getNextValue() {
        std::vector<std::shared_ptr<HsklVar>> ret;
        if (children.size() == 0) return ret;
        if (valuePointer == potentialValues.size()) return ret;
        
        if (valuePointer < children.size()) ret = children[valuePointer]->getNextValueInner();
        ret.push_back(potentialValues[valuePointer]);
        // When completed all and at the end
        if (valuePointer < children.size() and children[valuePointer]->valuePointer >= children[valuePointer]->potentialValues.size()) {
            if (valuePointer < children.size()) children[valuePointer]->valuePointer = 0;
            ++valuePointer;
            if (valuePointer < children.size()) children[valuePointer]->resetValuePointer();
            //while (isDefiniteTrue.count(++valuePointer)) {};
        }
        
        return ret;
    }
    
    std::vector<std::shared_ptr<HsklVar>> getNextValueInner() {
        std::vector<std::shared_ptr<HsklVar>> ret;
        if (children.size() == 0) return ret;
        
        if (valuePointer < children.size()) ret = children[valuePointer]->getNextValueInner();
        ret.push_back(potentialValues[valuePointer]);
        
        if (valuePointer < children.size() and children[valuePointer]->valuePointer >= children[valuePointer]->potentialValues.size()) {
            if (valuePointer < children.size()) children[valuePointer]->valuePointer = 0;
            ++valuePointer;
            if (valuePointer < children.size()) children[valuePointer]->resetValuePointer();
            //while (isDefiniteTrue.count(++valuePointer)) {};
        }
        
        return ret;
    }
    
    std::vector<std::vector<std::shared_ptr<HsklVar>>> getAllValues() {
        std::vector<std::vector<std::shared_ptr<HsklVar>>> ret;
        resetValuePointer();
        std::vector<std::shared_ptr<HsklVar>> curVal = getNextValue();
        while (curVal.size() > 0) {
            ret.push_back(curVal);
            curVal = getNextValue();
        }
        
        return ret;
    }
    
    void printTree(int depth = 0, bool isLast = true, std::string prefix = "") {
        // Skip if no values or children
        if (potentialValues.empty() && children.empty()) {
            return;
        }

        // Print identifier
        std::cout << prefix;
        if (depth > 0) {
            std::cout << (isLast ? "└── " : "├── ");
        }
        std::cout << identifier << std::endl;

        // Calculate prefix for next level
        std::string nextPrefix = prefix;
        if (depth > 0) {
            nextPrefix += isLast ? "     " : "│    ";
        }

        // Print each value and its corresponding child exactly once
        for (size_t i = 0; i < potentialValues.size(); ++i) {
            bool isLastValue = (i == potentialValues.size() - 1);
            
            std::cout << nextPrefix;
            std::cout << (isLastValue ? "└── " : "├── ");
            std::cout << potentialValues[i]->value->toString() << std::endl;

            // Print the corresponding child
            if (i < children.size()) {  // Safety check
                std::string childPrefix = nextPrefix + (isLastValue ? "     " : "│    ");
                children[i]->printTree(depth + 1, isLastValue, childPrefix);
            }
        }
    }
    
    LazyListTree* getSubstrIds(std::vector<std::string> subsetIds) {
        if (cachedSubstr.count(this)) return cachedSubstr[this];
        
        auto index = std::find(subsetIds.begin(), subsetIds.end(), identifier);
        if (index != subsetIds.end()) {
            subsetIds.erase(index);
            LazyListTree* ret = new LazyListTree(identifier);
            ret->potentialValues = potentialValues;
            for (int i = 0; i < children.size(); ++i) {
                ret->children.push_back(getSubstrIds(subsetIds));
            }
            
            cachedSubstr[this] = ret;
            return ret;
        }
        else {
            std::map<LazyListTree*, bool> doneAlready;
            LazyListTree* ret = new LazyListTree();
            LazyListTree* temp;
            
            for (int i = 0; i < children.size(); ++i) {
                if (!doneAlready.count(children[i])) {
                    temp = children[i]->getSubstrIds(subsetIds);
                    
                    for (int j = 0; j < temp->potentialValues.size(); ++j) {
                        if (std::find(ret->potentialValues.begin(), ret->potentialValues.end(), temp->potentialValues[j]) == ret->potentialValues.end()) {
                            ret->potentialValues.push_back(temp->potentialValues[j]);
                            ret->children.push_back(temp->children[j]);
                        }
                    }
                }
            }
            
            if (children.size() > 0) ret->identifier = temp->identifier;
            
            cachedSubstr[this] = ret;
            return ret;
        }
    }
    
    void removeSubstrSetVals(std::vector<std::shared_ptr<HsklVar>> substrVars) {
        if (cachedSubstr.count(this)) return;
        
        // New syntax use this again its good but bit weird but i like it
        auto idIt = std::find_if(substrVars.begin(), substrVars.end(),
            [this](const std::shared_ptr<HsklVar>& var) {
                return var->identifier == this->identifier;
            }
        );
        
        // Add check to remove leafs that have had their tips removed but the rest is dangling
        if (idIt != substrVars.end()) {
            /*auto varIt = std::find(potentialValues.begin(), potentialValues.end(),
               *idIt);*/
            
            auto varIt = std::find_if(potentialValues.begin(), potentialValues.end(),
                [&idIt](const std::shared_ptr<HsklVar>& var) {
                    return var->value->toString() == (*idIt)->value->toString();
                }
            );
            
            if (varIt != potentialValues.end()) {
                substrVars.erase(idIt);
                int index = std::distance(potentialValues.begin(), varIt);
                
                if (substrVars.size() > 0) {
                    children[index] = children[index]->shallowCopy();
                    children[index]->removeSubstrSetVals(substrVars);
                    
                    if (children[index]->children.size() == 0) {
                        potentialValues.erase(varIt);
                        children.erase(children.begin() + index);
                        if (valuePointer > index) {
                            --valuePointer;
                            // Might need to change to resetValuePointer but im doing this for now but ive switched it now precautionarily
                            children[valuePointer]->resetValuePointer(); // ->valuePointer = 0;
                        }
                    }
                }
                else {
                    potentialValues.erase(varIt);
                    children.erase(children.begin() + index);
                    if (valuePointer > index) {
                        --valuePointer;
                        children[valuePointer]->resetValuePointer();
                    }
                }
            }
        }
        
        else {
            for (int i = 0; i < children.size(); ++i) {
                children[i]->removeSubstrSetVals(substrVars);
            }
        }
        
        cachedSubstr[this] = this;
    }
    
    std::vector<std::vector<std::shared_ptr<HsklVar>>> getSubstrSetVals(std::vector<std::shared_ptr<HsklVar>> substrVars) {
        if (cachedSubstrVars.count(this)) return cachedSubstrVars[this];
        
        // New syntax use this again its good but bit weird but i like it
        auto idIt = std::find_if(substrVars.begin(), substrVars.end(),
            [this](const std::shared_ptr<HsklVar>& var) {
                return var->identifier == this->identifier;
            }
        );
        
        // Add check to remove leafs that have had their tips removed but the rest is dangling
        if (idIt != substrVars.end()) {
            /*auto varIt = std::find(potentialValues.begin(), potentialValues.end(),
               *idIt);*/
            
            auto varIt = std::find_if(potentialValues.begin(), potentialValues.end(),
                [&idIt](const std::shared_ptr<HsklVar>& var) {
                    return var->value->toString() == (*idIt)->value->toString();
                }
            );
            
            if (varIt != potentialValues.end()) {
                substrVars.erase(idIt);
                int index = std::distance(potentialValues.begin(), varIt);
                
                children[index] = children[index]->shallowCopy();
                std::vector<std::vector<std::shared_ptr<HsklVar>>> childrenVals = children[index]->getSubstrSetVals(substrVars);
                
                if (children[index]->children.size() > 0) {
                    for (int i = 0; i < childrenVals.size(); ++i) {
                        childrenVals[i].push_back(*varIt);
                    }
                    
                    cachedSubstrVars[this] = childrenVals;
                    return childrenVals;
                }
                else {
                    cachedSubstrVars[this] = childrenVals;
                    return { {*varIt} };
                }
            }
        }
        else {
            std::vector<std::vector<std::shared_ptr<HsklVar>>> ret;
            for (int i = 0; i < children.size(); ++i) {
                std::vector<std::vector<std::shared_ptr<HsklVar>>> childrenVals = children[i]->getSubstrSetVals(substrVars);
                for (int j = 0; j < childrenVals.size(); ++j) {
                    childrenVals[j].push_back(potentialValues[i]);
                }
                ret.insert(ret.end(), childrenVals.begin(), childrenVals.end());
            }
            
            cachedSubstrVars[this] = ret;
            return ret;
        }

        return {};
    }
    
    LazyListTree* shallowCopy() {
        LazyListTree* copy = new LazyListTree(identifier);
        copy->potentialValues = potentialValues;
        copy->children = children;
        copy->valuePointer = valuePointer;
        return copy;
    }
    
    void setDefiniteTrueSetVals(std::vector<std::pair<std::string, std::shared_ptr<HsklVar>>> substrVars) {
        
    }
    
    int comboEstimate() {
        if (potentialValues.size() == 0) return 1;
        return potentialValues.size() * children[0]->comboEstimate();
    }
    
    std::vector<std::string> idsInTree() {
        if (children.size() > 0) {
            std::vector<std::string> temp = {identifier};
            std::vector<std::string> ret = children[0]->idsInTree();
            ret.insert(ret.end(), temp.begin(), temp.end());
            return ret;
        }
        return {};
        
    }
};

std::map<LazyListTree*, LazyListTree*> LazyListTree::cachedSubstr;
std::map<LazyListTree*, std::vector<std::vector<std::shared_ptr<HsklVar>>>> LazyListTree::cachedSubstrVars;

std::shared_ptr<HsklList> HsklLazyList::toList(std::vector<SyntaxAnalyser::Node*> extraConditions) {
    std::vector<std::map<std::string, std::shared_ptr<HsklSymbol>>> curr_scoped_symbol_table = Executer::scoped_symbol_table;
    Executer::scoped_symbol_table = frozen_scoped_symbol_table;
    
    // This can be fixed it just being stupid right now
    bool savedNoMemoisation = Executer::noMemoisation;
    //Executer::noMemoisation = false;
    
    Executer::enterScope();
    
    std::map<std::shared_ptr<HsklSymbol>, int> combinations;
    std::map<std::string, bool> alreadyChecked;
    
    std::vector<std::shared_ptr<HsklVar>> valueSyms;
    
    for (int i = 0; i < boundedVars.size(); ++i) {
        Executer::scoped_symbol_table.back()[boundedVars[i]->identifier] = boundedVars[i];
    }
    
    LazyListTree* tree = new LazyListTree();
    
    for (int i = 0; i < value.size(); ++i) {
        //combinations[sym] = value[i].second->value.size();
        
        std::shared_ptr<HsklVar> sym = addSymbolVar(value[i].first);
        valueSyms.push_back(sym);
        
        LazyListTree* temp = new LazyListTree(value[i].first);
        for (int j = 0; j < value[i].second->value.size(); ++j) {
            std::shared_ptr<HsklVar> sym = std::make_shared<HsklVar>();
            sym->identifier = value[i].first;
            sym->value = value[i].second->value[j];
            sym->value->fromWhichList.push_back(sym);
            
            temp->potentialValues.push_back(sym);
            temp->children.push_back(tree);
        }
        tree = temp;
    }
    
    // these are for doing the let expressions inside of it but badly named
    for (int i = 0; i < otherNodes.size(); ++i) Executer::execute(otherNodes[i]);
    
    //tree->printTree();
    
    Executer::deconstructFunctions = true;
    
    std::vector<std::pair<std::shared_ptr<HsklVar>, std::vector<HsklType>>> combos;
    
    std::vector<LazyListTree*> treeReductions = {tree};
    
    // This might be removed at a later date
    std::vector<std::vector<SyntaxAnalyser::Node*>> relevantConditions = { conditions };
    
    std::vector<LazyListTree*> addTrees;
    
    // This is horrible fix
    std::map<std::string, bool> checkedTrees;
    
    std::vector<std::shared_ptr<HsklType>> retList;
    
    while (treeReductions.size() > 0) {
        /*if (treeReductions.size() > 1) {
            std::cout << "TREE REDUCTIONS" << std::endl;
            for (int i = 1; i < treeReductions.size(); ++i) {
                treeReductions[i]->printTree();
                std::cout << std::endl;
            }
        }*/
        
        /*for (int i = 0; i < treeReductions.size(); ++i) {
            std::vector<std::string> temp = treeReductions[i]->idsInTree();
            for (int j = 0; j < temp.size(); ++j) std::cout << temp[j] << " ";
            std::cout << std::endl;
        }
        std::cout << std::endl;*/
        
        std::vector<std::shared_ptr<HsklVar>> currentVarVals = treeReductions.back()->getNextValue();
        
        while (currentVarVals.size() == 0 and treeReductions.size() > 0) {
            /*std::cout << "COMPLETED" << std::endl;
            std::vector<std::string> temp = treeReductions.back()->idsInTree();
            for (int j = 0; j < temp.size(); ++j) std::cout << temp[j] << " ";
            std::cout << std::endl << std::endl;*/
            
            treeReductions.pop_back();
            relevantConditions.pop_back();
            if (treeReductions.size() == 0) break;
            currentVarVals = treeReductions.back()->getNextValue();
        }
        if (treeReductions.size() == 0) break;
        
        // Its in case the tree ends up empty but only sort of empty this is to fix it being buggy shouldnt need to be there so something else needs fixing
        if (tree->idsInTree().size() != valueSyms.size()) break;
        
        for (int i = 0; i < valueSyms.size(); ++i) {
            std::string identifier = valueSyms[i]->identifier;
            
            auto it = std::find_if(currentVarVals.begin(), currentVarVals.end(),
                [&identifier](const std::shared_ptr<HsklVar>& var) {
                    return var->identifier == identifier;
                }
            );
            
            if (it != currentVarVals.end()) {
                *valueSyms[i] = **it;
                //std::cout << (valueSyms[i]->identifier) << ": " << (*it)->value->toString() << " ";
            }
        }
        //std::cout << std::endl;
        
        bool endResult = true;
        
        std::vector<std::shared_ptr<HsklVar>> convertedTrue;
        std::vector<std::vector<std::shared_ptr<HsklVar>>> convertedFalse;
        
        for (int i = 0; i < relevantConditions.back().size(); ++i) {
            SyntaxAnalyser::Node* conditionsCopy = relevantConditions.back()[i]->copy();
            std::shared_ptr<HsklType> conditionRet = Executer::execute(conditionsCopy);
            conditionsCopy->propagateDependencies();
            
            if (auto a = std::dynamic_pointer_cast<HsklBool>(conditionRet)) {
                std::vector<std::shared_ptr<HsklVar>> converted;
                for (int j = 0; j < conditionsCopy->dependencies.size(); ++j) {
                    converted.push_back(std::dynamic_pointer_cast<HsklVar>(Executer::getSymbol(conditionsCopy->dependencies[j]->identifier)));
                }
                
                //conditionsCopy->print();
                
                //std::cout << (a->value ? "TRUE" : "FALSE") << std::endl;
                
                /*for (int j = 0; j < converted.size(); ++j) {
                    std::cout << converted[j]->identifier << ":" << converted[j]->value->toString() << " ";
                }
                std::cout << std::endl;*/
                
                endResult &= a->value;
                
                if (a->value) {
                    for (int j = 0; j < converted.size(); ++j) {
                        if (std::find(convertedTrue.begin(), convertedTrue.end(), converted[j]) == convertedTrue.end()) convertedTrue.push_back(converted[j]);
                    }
                }
                else convertedFalse.push_back(converted);
            }
            else {
                Executer::printErrorPositioning();
                throw std::runtime_error("Lazy List return value not a bool");
            }
            
            if (conditionsCopy->dependencies.size() < currentVarVals.size()) {
                std::vector<std::string> substrIds;
                for (int k = 0; k < conditionsCopy->dependencies.size(); ++k) {
                    substrIds.push_back(conditionsCopy->dependencies[k]->identifier);
                    //std::cout << substrIds.back() << " ";
                }
                //std::cout << std::endl;
                
                LazyListTree::cachedSubstr.clear();
                LazyListTree* temp = tree->getSubstrIds(substrIds);
                temp->resetValuePointer();
                
                std::vector<std::string> ids = temp->idsInTree();
                std::string key = "";
                for (int j = 0; j < ids.size(); ++j) key += ids[j] + " ";
                
                // needs to check if this is smaller than the current one
                if (temp->comboEstimate() < treeReductions.back()->comboEstimate() and !checkedTrees.count(key)) {
                    /*std::cout << "NEW TREE" << std::endl;
                     std::cout << "TREE REDS: " << std::endl;
                     for (int i = 0; i < treeReductions.size(); ++i) {
                     std::vector<std::string> temp = treeReductions[i]->idsInTree();
                     for (int j = 0; j < temp.size(); ++j) std::cout << temp[j] << " ";
                     std::cout << std::endl;
                     }
                     std::cout << "ADDED TREE" << std::endl;*/
                    
                    addTrees.push_back(temp); //treeReductions.push_back(temp);
                    relevantConditions.push_back({relevantConditions.back()[i]});
                    
                    /*std::vector<std::string> temp = treeReductions.back()->idsInTree();
                     for (int j = 0; j < temp.size(); ++j) std::cout << temp[j] << " ";
                     std::cout << std::endl << std::endl;*/
                    checkedTrees[key] = true;
                }
            }
        }
        
        if (endResult) {
            // I really dont like doing this converstion i think the whole thing should be symbols instead of weird mismatch between HsklSymbol and HsklVar but fuck it
            
            tree->cachedSubstrVars.clear();
            std::vector<std::vector<std::shared_ptr<HsklVar>>> temp;
            
            // Fixes problem if there is no conditions then it woudln't add anything but could be unexpected side effects that i havent thought of
            if (convertedTrue.size() > 0) temp = tree->getSubstrSetVals(convertedTrue);
            else temp = tree->getSubstrSetVals(currentVarVals);
            
            for (int k = 0; k < temp.size(); ++k) {
                for (int j = 0; j < valueSyms.size(); ++j) {
                    *valueSyms[j] = *temp[k][j];
                }

                retList.push_back(Executer::execute(elemConstrNode));
            }
        }
        else {
            for (int i = 0; i < convertedFalse.size(); ++i) {
                for (int j = 0; j < treeReductions.size(); ++j) {
                    std::vector<std::string> ids = treeReductions[j]->idsInTree();
                    bool isSubset = true;
                    
                    for (int k = 0; k < convertedFalse[i].size(); ++k) {
                        if (std::find(ids.begin(), ids.end(), convertedFalse[i][k]->identifier) == ids.end()) {
                            isSubset = false;
                            break;
                        }
                    }
                    
                    if (isSubset) {
                        LazyListTree::cachedSubstr.clear();
                        treeReductions[j]->removeSubstrSetVals(convertedFalse[i]);
                    }
                }
            }
        }
        
        for (int i = 0; i < addTrees.size(); ++i) treeReductions.push_back(addTrees[i]);
        addTrees.clear();
    }

    Executer::deconstructFunctions = false;
    
    Executer::exitScope();
    
    Executer::noMemoisation = savedNoMemoisation;
    
    Executer::scoped_symbol_table = curr_scoped_symbol_table;
    
    return std::make_shared<HsklList>(retList);
}

std::shared_ptr<HsklList> HsklLazyList::toList() {
    return toList({});
}

std::string HsklLazyList::toString() {
    return toList()->toString();
}

std::shared_ptr<HsklType> HsklLazyList::operator==(HsklType& other){
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on smart list");
}

std::shared_ptr<HsklType> HsklLazyList::operator>(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on smart list");
}

std::shared_ptr<HsklType> HsklLazyList::operator<(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on smart list");
}

std::shared_ptr<HsklType> HsklLazyList::operator>=(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on smart list");
}

std::shared_ptr<HsklType> HsklLazyList::operator<=(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on smart list");
}

std::shared_ptr<HsklType> HsklLazyList::operator!=(HsklType& other){
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on smart list");
}

std::shared_ptr<HsklType> HsklLazyList::operator*(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on smart list");
}

std::shared_ptr<HsklType> HsklLazyList::operator/(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on smart list " + other.toString());
}

std::shared_ptr<HsklType> HsklLazyList::operator+(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on smart list");
}

std::shared_ptr<HsklType> HsklLazyList::operator-(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on smart list");
}

std::shared_ptr<HsklType> HsklLazyList::operator^(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on smart list");
}

std::shared_ptr<HsklType> HsklLazyList::operator%(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on smart list");
}

std::shared_ptr<HsklType> HsklLazyList::listIndex(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on smart list not been implemented yet because tom is laz");
}

std::shared_ptr<HsklType> HsklLazyList::listDifference(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on smart list not been implemented yet because tom is lazy");
}

std::shared_ptr<HsklType> HsklLazyList::listConcat(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on smart list");
}

std::shared_ptr<HsklType> HsklLazyList::singleListConcat(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on smart list");
}

HsklList::HsklList(std::vector<std::shared_ptr<HsklType>> valueIn) {
    type = List;
    value = valueIn;
}

std::shared_ptr<HsklType> HsklList::copy() {
    std::shared_ptr<HsklList> temp = std::make_shared<HsklList>(value);
    temp->fromWhichList = getFromWhichList();
    return temp;
}

std::vector<std::shared_ptr<HsklVar>> HsklList::getFromWhichList() {
    std::vector<std::shared_ptr<HsklVar>> temp;
    
    for (int i = 0; i < value.size(); ++i) {
        std::vector<std::shared_ptr<HsklVar>> temp2 = value[i]->getFromWhichList();
        for (int j = 0; j < temp2.size(); ++j) {
            temp.push_back(temp2[j]);
        }
    }
    
    return temp;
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
            else {
                Executer::printErrorPositioning();
                throw std::runtime_error("Something has gone weird with boolean expressions");
            }
        }
        return std::make_shared<HsklBool>(true);
    }
    Executer::printErrorPositioning();
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklList::operator>(HsklType& other){
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on list");
}

std::shared_ptr<HsklType> HsklList::operator<(HsklType& other){
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on list");
}

std::shared_ptr<HsklType> HsklList::operator>=(HsklType& other){
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on list");
}

std::shared_ptr<HsklType> HsklList::operator<=(HsklType& other){
    Executer::printErrorPositioning();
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
            else {
                Executer::printErrorPositioning();
                throw std::runtime_error("Something has gone weird with boolean expressions");
            }
        }
        return std::make_shared<HsklBool>(false);
    }
    Executer::printErrorPositioning();
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklList::operator*(HsklType& other){
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on list");
}

std::shared_ptr<HsklType> HsklList::operator/(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on list");
}

std::shared_ptr<HsklType> HsklList::operator+(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on list");
}

std::shared_ptr<HsklType> HsklList::operator-(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on list");
}

std::shared_ptr<HsklType> HsklList::operator^(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on list");
}

std::shared_ptr<HsklType> HsklList::operator%(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on list");
}

std::shared_ptr<HsklType> HsklList::listIndex(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklInt*>(&other)){
        return value[otherInt->value];
    }
    if (auto* otherInt = dynamic_cast<HsklInteger*>(&other)){
        return value[otherInt->value];
    }
    Executer::printErrorPositioning();
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklList::listDifference(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
        std::vector<std::shared_ptr<HsklType>> list = value;
        for (int i = 0; i < otherInt->value.size(); ++i) list.push_back(otherInt->value[i]);
        return std::make_shared<HsklList>(list);
    }
    Executer::printErrorPositioning();
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklList::listConcat(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
        std::vector<std::shared_ptr<HsklType>> list = value;
        for (int i = 0; i < otherInt->value.size(); ++i) list.push_back(otherInt->value[i]);
        return std::make_shared<HsklList>(list);
    }
    Executer::printErrorPositioning();
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

std::shared_ptr<HsklType> HsklList::singleListConcat(HsklType& other) {
    if (auto* otherInt = dynamic_cast<HsklList*>(&other)){
        std::vector<std::shared_ptr<HsklType>> list = value;
        for (int i = 0; i < otherInt->value.size(); ++i) list.push_back(otherInt->value[i]);
        return std::make_shared<HsklList>(list);
    }
    Executer::printErrorPositioning();
    throw std::runtime_error("Type mismatch with " + std::string(__func__) + " operator on type " + typeToString[type] + " and " + typeToString[other.type]);
}

HsklVoid::HsklVoid() { }

std::shared_ptr<HsklType> HsklVoid::copy() {
    return std::make_shared<HsklVoid>();
}

std::string HsklVoid::toString() {
    return "";
}

std::shared_ptr<HsklType> HsklVoid::operator==(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on void");
}

std::shared_ptr<HsklType> HsklVoid::operator>(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on void");
}

std::shared_ptr<HsklType> HsklVoid::operator<(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on void");
}

std::shared_ptr<HsklType> HsklVoid::operator>=(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on void");
}

std::shared_ptr<HsklType> HsklVoid::operator<=(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on void");
}

std::shared_ptr<HsklType> HsklVoid::operator!=(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on void");
}

std::shared_ptr<HsklType> HsklVoid::operator*(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on void");
}

std::shared_ptr<HsklType> HsklVoid::operator/(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on void");
}

std::shared_ptr<HsklType> HsklVoid::operator+(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on void");
}

std::shared_ptr<HsklType> HsklVoid::operator-(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on void");
}

std::shared_ptr<HsklType> HsklVoid::operator^(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on void");
}

std::shared_ptr<HsklType> HsklVoid::operator%(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on void");
}

std::shared_ptr<HsklType> HsklVoid::listIndex(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on void");
}

std::shared_ptr<HsklType> HsklVoid::listDifference(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on void");
}

std::shared_ptr<HsklType> HsklVoid::listConcat(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on void");
}

std::shared_ptr<HsklType> HsklVoid::singleListConcat(HsklType& other) {
    Executer::printErrorPositioning();
    throw std::runtime_error("Cannot perform operations on void");
}

std::shared_ptr<HsklType> HsklVar::getValue(std::vector<std::shared_ptr<HsklSymbol>> arguements) {
    return value;
}

std::shared_ptr<HsklType> HsklFunc::getValue(std::vector<std::shared_ptr<HsklSymbol>> arguements) {
    if (Executer::showStackTrace) {
        for (int i = 0; i < Executer::traceDepth; ++i) std::cout << "  ";
        ++Executer::traceDepth;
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
    
    if (declarations.size() == 0) {
        Executer::printErrorPositioning();
        throw std::runtime_error(identifier + " is not defined");
    }
    if (arguements.size() != typeSignature.size() - 1) {
        Executer::printErrorPositioning();
        throw std::runtime_error(identifier + " expects " + std::to_string(typeSignature.size() - 1) + " arguements but got " + std::to_string(arguements.size()));
    }
    
    if (identifier == "show") {
        selectedDec.push_back( declarations[0]->children.back()->copy());
        
        return Executer::getTypeFromString(Lexer::String, "\"" + arguements[0]->getValue({})->toString() + "\"");
    }
    
    else if (identifier == "putStrLn") {
        selectedDec.push_back( declarations[0]->children.back()->copy());
        
        if (auto str = std::dynamic_pointer_cast<HsklList>(arguements[0]->value)) {
            for (int i = 0; i < str->value.size(); ++i) {
                std::cout << str->value[i]->toString();
            }
            std::cout << std::endl;
        }
        else {
            Executer::printErrorPositioning();
            throw std::runtime_error("putStrLn expects a String input");
        }
        return std::shared_ptr<HsklVoid>();
    }
    
    else if (identifier == "print") {
        selectedDec.push_back( declarations[0]->children.back()->copy());
        
        std::cout << arguements[0]->getValue({})->toString() << std::endl;
        return std::shared_ptr<HsklVoid>();
    }
    
    // Dont like this but its better than the weird equation before
    else if (identifier == "mod") {
        selectedDec.push_back( declarations[0]->children.back()->copy());
        
        // You can just get the dependencies directly but cba
        Executer::patternMatch(typeSignature[0], declarations[0]->children[0], arguements[0]);
        Executer::patternMatch(typeSignature[1], declarations[0]->children[1], arguements[1]);
        
        Executer::execute(selectedDec.back());
        
        return *arguements[0]->getValue({}) % *arguements[1]->getValue({});
    }
    
    // And dont like this either
    else if (identifier == "sqrt") {
        selectedDec.push_back( declarations[0]->children.back()->copy());
        Executer::execute(selectedDec.back());

        std::shared_ptr<HsklType> temp = arguements[0]->getValue({});
        
        if (auto a = std::dynamic_pointer_cast<HsklInt>(temp)) {
            return std::make_shared<HsklInt>(std::sqrt(a->value));
        }
        
        if (auto a = std::dynamic_pointer_cast<HsklInteger>(temp)) {
            return std::make_shared<HsklInteger>(std::sqrt(a->value));
        }
        
        if (auto a = std::dynamic_pointer_cast<HsklFloat>(temp)) {
            return std::make_shared<HsklFloat>(std::sqrt(a->value));
        }
        
        if (auto a = std::dynamic_pointer_cast<HsklDouble>(temp)) {
            return std::make_shared<HsklDouble>(std::sqrt(a->value));
        }
    }
    else {
        int selectedDeclaration = 0;
        for (int i = 0; i < declarations.size(); ++i) {
            int count = 0;
            
            for (int j = 0; j < arguements.size(); ++j) {
                if (Executer::patternMatch(typeSignature[j], declarations[i]->children[j], arguements[j])) ++count;
                else break;
            }
            
            if (count == arguements.size()) {
                selectedDeclaration = i;
                break;
            }
        }
        
        selectedDec.push_back( declarations[selectedDeclaration]->children.back()->copy());
        std::shared_ptr<HsklType> ret = Executer::execute(selectedDec.back());
        
        return ret;
    }
}

std::shared_ptr<HsklType> HsklBoundedVar::getValue(std::vector<std::shared_ptr<HsklSymbol>> arguements) {
    return Executer::execute(executionNode->copy());
}

std::shared_ptr<HsklVar> addSymbolVar(std::string identifier) {
    if (Executer::isSymbolDefinedInScope(identifier)) {
        Executer::printErrorPositioning();
        throw std::runtime_error(identifier + " is already declared");
    }
    std::shared_ptr<HsklVar> symbol = std::make_shared<HsklVar>();
    symbol->identifier = identifier;
    Executer::scoped_symbol_table.back()[identifier] = symbol;
    return symbol;
}

std::shared_ptr<HsklBoundedVar> addSymbolBoundedVar(std::string identifier) {
    if (Executer::isSymbolDefinedInScope(identifier)) {
        Executer::printErrorPositioning();
        throw std::runtime_error(identifier + " is already declared");
    }
    std::shared_ptr<HsklBoundedVar> symbol = std::make_shared<HsklBoundedVar>();
    Executer::scoped_symbol_table.back()[identifier] = symbol;
    return symbol;
}

std::shared_ptr<HsklFunc> addSymbolFunc(std::string identifier) {
    if (Executer::isSymbolDefinedInScope(identifier)) {
        Executer::printErrorPositioning();
        throw std::runtime_error(identifier + " is already declared");
    }
    std::shared_ptr<HsklFunc> symbol = std::make_shared<HsklFunc>();
    Executer::scoped_symbol_table.back()[identifier] = symbol;
    return symbol;
}
