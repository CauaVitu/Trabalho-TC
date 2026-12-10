#pragma once

#include <string>

struct Comando {
    // Um comando tem uma operação (R,L ou escrever simbolo) e pra onde transita
    std::string operation;
    std::string nextState;
};
