#pragma once

#include <map>
#include <string>

#include "Comando.h"

struct State {
    std::string name;
    std::map<std::string, Comando> commands;
};
