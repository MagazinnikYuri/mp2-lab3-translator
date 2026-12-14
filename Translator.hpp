#pragma once

#include <string>
#include <vector>
#include "Stack.hpp"

class Translator{
private:
    enum class Type{
        NUM,
        OP,
        OPEN,
        CLOSE
    };

    struct Token{
        Type type;
        double value;
        char sym;
    };

    std::vector<Token> parse(const std::string& str);
    void check(const std::vector<Token>& tokens);
    std::vector<Token> fixMinus(const std::vector<Token>& tokens);
    std::vector<Token> toRPN(const std::vector<Token>& tokens);
    double calc(const std::vector<Token>& rpn);
    int priority(char op);

public:
    double translate(const std::string& str);    
};