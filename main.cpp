#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include "Machine.h"

int main(int argc, char* argv[]) {
    std::string nome_instrucoes = "instructions.txt";
    std::string nome_fita = "fita.txt";
    if (argc > 1) {
        nome_instrucoes = argv[1];
    }
    if (argc > 2) {
        nome_fita = argv[2];
    }

    std::fstream arquivo_fita(nome_fita, std::ios::in);
    std::fstream arquivo_instrucoes(nome_instrucoes, std::ios::in);
    if (!arquivo_fita.is_open()) {
        std::cout << "Erro: nao foi possivel abrir " << nome_fita << "\n";
        return 1;
    }
    if (!arquivo_instrucoes.is_open()) {
        std::cout << "Erro: nao foi possivel abrir " << nome_instrucoes << "\n";
        return 1;
    }

    try {
        Machine maquina(arquivo_fita, arquivo_instrucoes);
        maquina.run();
    } catch (const std::runtime_error& erro) {
        std::cout << "Erro: " << erro.what() << "\n";
        return 1;
    }
}
