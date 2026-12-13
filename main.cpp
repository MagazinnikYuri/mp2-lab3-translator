#include <iostream>
#include <string>
#include <exception>
#include "Translator.hpp"

int main(){
    Translator translator;
    std::string str;

    while(std::getline(std::cin, str)){
        try{
            std::cout << translator.translate(str) << std::endl;
        }
        catch(const std::exception& e){
            std::cout<<"Error: "<<e.what()<<std::endl;
        }
    }
    return 0;
}
