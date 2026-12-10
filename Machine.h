#pragma once

#include <fstream>
#include <cstddef>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

#include "State.h"
#include "utils.h"

class Machine {
    public:
        std::map<std::string, State> states;
        std::set<std::string> alphabet;
        std::vector<std::string> tape;
        std::string currentState;
        std::size_t headPosition = 0;
        bool isRunning = false;

        Machine(std::fstream& tapeFile, std::fstream& instructionsFile) {
            tape = createTape(tapeFile);
            if (tape.empty()) {
                tape.push_back(blankSymbol);
            }

            std::string stateName;
            std::string readSymbol;
            std::string operation;
            std::string nextState;
            while (instructionsFile >> stateName) {
                if (!(instructionsFile >> readSymbol >> operation >> nextState)) {
                    throw std::runtime_error("Instrucao incompleta");
                }

                auto result = states.emplace(stateName, State{stateName, {}});
                states.emplace(nextState, State{nextState, {}});
                if (currentState.empty()) {
                    currentState = stateName;
                }
                alphabet.insert(readSymbol);
                if (operation != "R" && operation != "L") {
                    alphabet.insert(operation);
                }
                result.first->second.commands[readSymbol] = Comando{operation, nextState};
            }
        }

        void run() {
            isRunning = true;

            while (isRunning) {
                auto state = states.find(currentState);
                if (state == states.end()) {
                    isRunning = false;
                    break;
                }

                const std::string readSymbol = tape[headPosition];
                auto command = state->second.commands.find(readSymbol);
                if (command == state->second.commands.end()) {
                    isRunning = false;
                    break;
                }

                const Comando instruction = command->second;
                printStep(
                    "Instrucao: " + currentState + " " + readSymbol + " "
                    + instruction.operation + " " + instruction.nextState
                );

                if (instruction.operation == "R") {
                    ++headPosition;
                    // Se chegou no final da fita, adiciona o símbolo em branco (infinita à direita)
                    if (headPosition == tape.size()) {
                        tape.push_back(blankSymbol);
                    }
                } else if (instruction.operation == "L") {
                    // Se der pra ir para a esquerda, move o cabeçote, caso contrário, permanece na posição atual
                    if (headPosition > 0) {
                        --headPosition;
                    }
                // Se a operação não for R ou L, escreve o símbolo na fita
                } else {
                    tape[headPosition] = instruction.operation;
                }
                // Atualiza o estado atual para o próximo estado
                currentState = instruction.nextState;
            }
            printStep(
                "Parada: sem instrucao para " + currentState + " " + tape[headPosition],
                "Fita final:"
            );
        }

    private:
        const std::string blankSymbol = "#";

        void printStep(const std::string& message, const std::string& tapeLabel = "Fita:") const {
            std::cout << message << "\n";
            std::cout << "Cabecote: " << headPosition << "\n";
            std::cout << tapeLabel << " ";
            printTape(tape, headPosition);
        }
};
