#include <map>
#include <string>

#include "Comando.cpp"

struct State {
    std::string name;
    std::map<std::string, Comando> commands;
};
