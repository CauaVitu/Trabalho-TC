#pragma once

#include <cctype>
#include <fstream>
#include <iostream>
#include <cstddef>
#include <string>
#include <vector>


inline std::vector<std::string> createTape(std::fstream& arquivo) {
    std::vector<std::string> fita;

    if (arquivo.is_open()) {
        char character;
        while (arquivo.get(character)) {
            // Cada caractere que não é espaço vira um símbolo da fita
            if (!std::isspace(static_cast<unsigned char>(character))) {
                fita.push_back(std::string(1, character));
            }
        }
    }

    return fita;
}

inline void printTape(const std::vector<std::string>& fita, std::size_t headPosition) {
    for (std::size_t i = 0; i < fita.size(); ++i) {
        if (i == headPosition) {
            std::cout << "->";
        }
        std::cout << fita[i];
    }
    std::cout << "\n\n";
}
