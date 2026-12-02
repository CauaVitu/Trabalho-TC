#include <cctype>
#include <fstream>
#include <iostream>
#include <cstddef>
#include <string>
#include <vector>


std::vector<std::string> createTape(std::fstream& arquivo) {
    std::vector<std::string> fita;

    if (arquivo.is_open()) {
        std::string symbol;
        char character;
        while (arquivo.get(character)) {
            if (character == '#') {
                if (!symbol.empty()) {
                    fita.push_back(symbol);
                    symbol.clear();
                }
                fita.push_back("#");
            } else if (!std::isspace(static_cast<unsigned char>(character))) {
                symbol += character;
            }
        }
        if (!symbol.empty()) {
            fita.push_back(symbol);
        }
    }

    return fita;
}

void printTape(const std::vector<std::string>& fita, std::size_t headPosition) {
    for (std::size_t i = 0; i < fita.size(); ++i) {
        if (i == headPosition) {
            std::cout << "->";
        }
        std::cout << fita[i];
    }
    std::cout << "\n";
}

