#include <fstream>
#include "Machine.cpp"

int main() {
    std::fstream arquivo_fita("fita.txt", std::ios::in);
    std::fstream arquivo_instrucoes("instructions.txt", std::ios::in);
    Machine maquina(arquivo_fita, arquivo_instrucoes);
    maquina.run();
}