#include "Translator.hpp"
#include <stdexcept>

std::vector<Translator::Token> Translator::parse(const std::string& str){
    std::vector<Token> tokens;
    size_t i = 0;

    while (i<str.size()){
        char c = str[i];

        if(c==' '){
            i++;
        }
        else if(c>='0' && c<='9'){
            size_t start = i;

            if(c=='0' && i+1 < str.size() && str[i+1]>='0' && str[i+1]<='9'){
                throw std::runtime_error("Leading zero");
            }
            while(i<str.size() && str[i]>='0' && str[i]<='9'){
                i++;
            }
            if(i<str.size() && str[i] == '.'){
                i++;

                if(i==str.size() || str[i]<'0' || str[i]>'9'){
                    throw std::runtime_error("Invalid number");
                }
                while(i<str.size() && str[i] >= '0' && str[i] <= '9'){
                    i++;
                }
            }

            double num = std::stod(str.substr(start, i-start));
            tokens.push_back({Type::NUM, num, '\0'});
        }
        else if(c=='+' || c=='-' || c=='*' || c=='/'){
            tokens.push_back({Type::OP, 0, c});
            i++;
        }
        else if(c=='('){
            tokens.push_back({Type::OPEN, 0, c});
            i++;
        }
        else if(c==')'){
            tokens.push_back({Type::CLOSE, 0, c});
            i++;
        }
        else{
            throw std::runtime_error("Invalid symbol");
        }
    }
    return tokens;
}

void Translator::check(const std::vector<Token>& tokens){
    if(tokens.empty()){
        throw std::runtime_error("Empty expression");
    }

    int brackets = 0;
    bool needNum = true;

    for (size_t i = 0; i < tokens.size(); i++){
        Token t = tokens[i];

        if(t.type == Type::NUM){
            if(!needNum){
                throw std::runtime_error("Unexpected number");
            }

            needNum=false;
        }
        else if(t.type == Type::OPEN){
            if(!needNum){
                throw std::runtime_error("Unexpected bracket");
            }
            brackets++;
        }
        else if(t.type == Type::CLOSE){
            if(needNum||brackets==0){
                throw std::runtime_error("Unexpected bracket");
            }
            brackets--;
        }
        else if(t.type == Type::OP){
            if (needNum){
                if(t.sym != '-' || (i != 0 && tokens[i-1].type != Type::OPEN)){
                    throw std::runtime_error("Unexpected operator");
                }
            }
            needNum = true;
        }
    }
    if(brackets != 0){
        throw std::runtime_error("Unclosed bracket");
    }
    if(needNum){
        throw std::runtime_error("Incomplete expression");
    }
}


std::vector<Translator::Token> Translator::fixMinus(const std::vector<Token>& tokens){
    std::vector<Token> result;

    for(size_t i=0;i<tokens.size();i++){
        Token t = tokens[i];

        if(t.type == Type::OP && t.sym=='-'){
            if(i==0 || tokens[i-1].type==Type::OPEN){
                result.push_back({Type::NUM,0,'\0'});
            }
        }
        result.push_back(t);
    }
    return result;
}

int Translator::priority(char op){
    if(op=='+' || op == '-'){
        return 1;
    }
    if(op=='*' || op == '/'){
        return 2;
    }

    return 0;
}

std::vector<Translator::Token> Translator::toRPN(const std::vector<Token>& tokens){
    std::vector<Token> rpn;
    Stack<char> ops(tokens.size());

    for (size_t i=0; i<tokens.size(); i++){
        Token t = tokens[i];

        if(t.type == Type::NUM){
            rpn.push_back(t);
        }
        else if(t.type == Type::OPEN){
            ops.push(t.sym);
        }
        else if(t.type == Type::CLOSE){
            while(!ops.empty() && ops.top() != '('){
                rpn.push_back({Type::OP,0,ops.top()});
                ops.pop();
            }
            ops.pop();
        }
        else if(t.type==Type::OP){
            while(!ops.empty() && ops.top() != '(' && priority(ops.top())>=priority(t.sym)){
                rpn.push_back({Type::OP,0,ops.top()});
                ops.pop();
            }
            ops.push(t.sym);
        }
    }
    while(!ops.empty()){
        rpn.push_back({Type::OP,0,ops.top()});
        ops.pop();
    }
    return rpn;
}


double Translator::calc(const std::vector<Token>& rpn){
    Stack<double> nums(rpn.size());

    for (size_t i = 0; i<rpn.size();i++){
        Token t = rpn[i];

        if(t.type==Type::NUM){
            nums.push(t.value);
        }
        else if(t.type==Type::OP){
            if(nums.size()<2){
                throw std::runtime_error("Not enough operands");
            }

            double b = nums.top();
            nums.pop();

            double a = nums.top();
            nums.pop();

            switch (t.sym){
                case '+':
                    nums.push(a+b);
                    break;
                case '-':
                    nums.push(a-b);
                    break;
                case '*':
                    nums.push(a*b);
                    break;
                case '/':
                    if (b==0){
                        throw std::runtime_error("Division by zero");
                    }

                    nums.push(a/b);
                    break;

                default:
                    throw std::runtime_error("Invalid operator");
            }
        }
        else{
            throw std::runtime_error("Invalid token");
        }
    }
    if(nums.size()!=1){
        throw std::runtime_error("Invalid expression");
    }

    return nums.top();
}

double Translator::translate(const std::string& str){
    std::vector<Token> tokens = parse(str);
    check(tokens);
    tokens = fixMinus(tokens);
    std::vector<Token> rpn = toRPN(tokens);
    return calc(rpn);
}