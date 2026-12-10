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
        std::map<std::string, State> states; // Mapa de estados, onde a chave é o nome do estado e o valor é o objeto State correspondente
        std::string currentState; // Nome do estado atual
        std::set<std::string> alphabet;
        std::vector<std::string> tape; // Garante a propriedade de que a fita é infinita à direita
        std::size_t headPosition = 0; // Cabeçote
        bool isRunning = false;

        Machine(std::fstream& tapeFile, std::fstream& instructionsFile) {
            tape = createTape(tapeFile);
            // Se a fita estiver vazia, adiciona o símbolo em branco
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

                // Adiciona o estado atual e o próximo estado ao mapa de estados, se ainda não existirem
                auto result = states.emplace(stateName, State{stateName, {}});
                states.emplace(nextState, State{nextState, {}});
                if (currentState.empty()) {
                    currentState = stateName;
                }
                // Adiciona os símbolos lidos e escritos ao alfabeto
                alphabet.insert(readSymbol);
                if (operation != "R" && operation != "L") {
                    alphabet.insert(operation);
                }
                // Oh coisa fea, mas adiciona uma instrução ao mapa de instruções do estado atual.
                // Chave é o simbolo lido, valor é o comando.
                result.first->second.commands[readSymbol] = Comando{operation, nextState};
            }
        }

        void run() {
            isRunning = true;

            // Loop principal da máquina de Turing
            while (isRunning) {
                auto state = states.find(currentState);
                // Se o estado atual não existir, a máquina para.
                if (state == states.end()) {
                    isRunning = false;
                    break;
                }
                // Lê o símbolo na posição atual do cabeçote
                const std::string readSymbol = tape[headPosition];
                // Procura a instrução no estado atual
                auto command = state->second.commands.find(readSymbol);
                // Se não achar a maquina para.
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
            printStep();
        }

    private:
        const std::string blankSymbol = "#";

        void printStep(const std::string& message = "") const {
            if (message.empty()) {
                std::cout << "Parada: sem instrucao para " << currentState << " "
                          << tape[headPosition] << "\n";
            } else {
                std::cout << message << "\n";
            }
            std::cout << "Cabecote: " << headPosition << "\n";
            std::cout << (message.empty() ? "Fita final:" : "Fita:") << " ";
            printTape(tape, headPosition);
        
        }
};
