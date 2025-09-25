#include <stack>
#include <sstream>
#include <vector>

#include "Arvore.hpp"
#include "Leitores.hpp"

constexpr std::string_view OPERATIONS = "+-/x";

using namespace nd;
using namespace rd;


int main(int argc, char* argv[]){

    Reader reader;
    
    bool inputChoice = reader.verify(argc, argv);

    if(reader.erro)return 0;

    std::stack<Node*> stack;    //pilha que armazena os valores recebidos
    
    if(!inputChoice){

            for(int i = 1; i < argc; i++){
                if(OPERATIONS.find(argv[i]) == std::string::npos && !reader.isInteger(argv[i])){
                    continue;               //garante que os valores apenas são inteiros e operações
                }
                Node* no = new Node(argv[i]);

                if(OPERATIONS.find(argv[i]) == std::string::npos){
                                            //caso seja um número, coloca na pilha
                    if(stack.size() >= 2){
                        std::cout << "Erro: " << argv[i] << " não é um operador!!" << std::endl;
                        return 0;
                    }
                    stack.push(no);
                    continue;
                    
                }     
                if (stack.size() < 2) {
                    std::cout << "Erro: operador '" << argv[i] << "' com menos de dois operandos!" << std::endl;
                    return 0;
                }
              
                                            //caso não seja um número, pega os ultimos 2 valores da pilha e realiza a operação.
                Node* right = stack.top();  stack.pop();
                Node* left = stack.top(); stack.pop();
                no->right = right;
                no->left = left;

                stack.push(no); //devolve o nó com a operação feita para a pilha
            }
            if(stack.size() != 1){
            
            std::cout << "Expressão algébrica inválida! Tente novamente!" << std::endl;
            return 0;
        }
            }

    else { 
        while(true){
        
            bool erro = false;
        while(!stack.empty()) stack.pop();
        std::cout << "Digite >Q< para sair" << std::endl;
        std::cout << "Escreva abaixo a espressão algébrica: " << std::endl;
        std::cout << "calc ";
        
    
        std::string line, temp;

        std::getline(std::cin, line);

        if(line == "q" or line == "Q")return 0;

        std::istringstream iss(line);
        std::vector<std::string> elements;

        while(iss >> temp){     //transforma a string em um vetor de substrings que tem os elementos digitados.
            elements.push_back(temp);
        }

        for(int i = 0; i < elements.size(); i++){       //mesma coisa que a última.
                if(OPERATIONS.find(elements[i]) == std::string::npos && !reader.isInteger(elements[i])){
                    continue;
                }
                Node* no = new Node(elements[i]);

                if(OPERATIONS.find(elements[i]) == std::string::npos){

                    if(stack.size() >= 2){
                        std::cout << "Erro: " << elements[i] << " não é um operador!!" << std::endl;
                        erro = true;
                        break;
                    }

                    stack.push(no);
                    continue;
                    
                }
                
                if (stack.size() < 2) {
                    std::cout << "Erro: operador '" << elements[i] << "' com menos de dois operandos! Tente novamente!" << std::endl;
                    erro = true;
                    break;
                }
                Node* right = stack.top();  stack.pop();
                Node* left = stack.top(); stack.pop();
                no->right = right;
                no->left = left;
                stack.push(no);
            }

        if(stack.size() != 1 or erro){
            
            std::cout << "Expressão algébrica inválida! Tente novamente!" << std::endl;
            std::cout << std::endl;
            continue;
        }
        break;
    }}
        
    
    //printa o valor da expressão algébrica.

    std::cout <<  "O resultado da operação é: " << stack.top()->operation() << std::endl;
    

    return 0;
}