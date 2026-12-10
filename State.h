#pragma once

#include <map>
#include <string>

#include "Comando.h"

struct State {
    // Simplão, tem nome e um mapa de comandos <Nome, Comando>
    std::string name;
    std::map<std::string, Comando> commands;
};
