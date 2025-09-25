#include "Leitores.hpp"

constexpr std::string_view OPERATIONS = "+-/x";

void printHelp(){ //Função que pega o texto de ajuda e printa ele.
    std::fstream ifs("./TextoDeAjuda.txt");
    std::string temp;

    while(getline(ifs, temp)){
        std::cout << temp << std::endl;
    }

    ifs.close();

}

bool rd::Reader::verify(int argc, char* argv[]){ //verifica a escolha do usuário de rodar 
                                                 //por linha de programa (false) ou input padrão (true)
    if(argc == 1)return true;                    //além de tratar erros e verificar se a ajuda é necessária

    for(int i = 1; i < argc; i++){
        if(map.count(argv[i])){
            map[argv[i]] = true;
            continue;
        }

        if(!isInteger(argv[i]) && OPERATIONS.find(argv[i]) == std::string::npos){
            erro = true;
            std::cout << "Argumento inválido: " << argv[i] << std::endl;
            std::cout << "Use './<nomeDoExecutável> -h' para receber ajuda" << std::endl;
            return false;
        }
    }
    if(map["-h"] == true){
            printHelp();
            erro = true;
            return false;
        }

    return false;
}

bool rd::Reader::isInteger(std::string s){  
    try {
        size_t pos;
        std::stoi(s, &pos);
        return pos == s.length(); 
    } catch (...) {
        return false;
    }
}


