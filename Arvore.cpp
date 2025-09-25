#include "Arvore.hpp"


constexpr std::string_view OPERATIONS = "+-/x";


nd::Node::Node(){                 //não usei, mas caso eu precisasse, teria um construtor padrão
    arg = "";
    left = nullptr;
    right = nullptr;
}
nd::Node::Node(std::string arg){    //outro construtor
    this->arg = arg;
    left = nullptr;
    right = nullptr;
}
nd::Node::~Node(){                   //destrutor padrão
    delete left;
    delete right;
} 


int nd::Node::operation(){           //função recursiva que retorna o resultado das operações na árvore.
    if(OPERATIONS.find(arg) == std::string::npos){
        return std::stoi(arg);
    }

    if(arg == "+"){
        return left->operation() + right->operation();
    }
    if(arg == "-"){
        return left->operation() - right->operation();
    }
    if(arg == "x"){
        return left->operation() * right->operation();
    }
    if(arg == "/"){
        return left->operation() / right->operation();
    }


return 0;
}