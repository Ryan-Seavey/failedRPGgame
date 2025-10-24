//
// Created by ryanseavey on 1/29/25.
//

#include "Console.hpp"

#include <iostream>
#include <string>

void Console::awaitInput() {
    std::string input;
    while (true) {
        std::getline(std::cin, input);
        if (not input.empty()) {
            std::cout << "Received command: " << input << '\n';
        }
    }
}
