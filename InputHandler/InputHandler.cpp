//
// Created by ryanseavey on 1/23/25.
//

#include "InputHandler.hpp"

#include <iostream>
#include <ranges>
#include <span>
#include <unordered_set>


//She looked at me with big, brown eyes, and said "You ain't seen nothin' yet."
   const std::unordered_map<std::string, SDL_Keycode> InputHandler::keyMap = {
    {"a", SDL_SCANCODE_A}, {"b", SDL_SCANCODE_B}, {"c", SDL_SCANCODE_C}, {"d", SDL_SCANCODE_D},
    {"e", SDL_SCANCODE_E}, {"f", SDL_SCANCODE_F}, {"g", SDL_SCANCODE_G}, {"h", SDL_SCANCODE_H},
    {"i", SDL_SCANCODE_I}, {"j", SDL_SCANCODE_J}, {"k", SDL_SCANCODE_K}, {"l", SDL_SCANCODE_L},
    {"m", SDL_SCANCODE_M}, {"n", SDL_SCANCODE_N}, {"o", SDL_SCANCODE_O}, {"p", SDL_SCANCODE_P},
    {"q", SDL_SCANCODE_Q}, {"r", SDL_SCANCODE_R}, {"s", SDL_SCANCODE_S}, {"t", SDL_SCANCODE_T},
    {"u", SDL_SCANCODE_U}, {"v", SDL_SCANCODE_V}, {"w", SDL_SCANCODE_W}, {"x", SDL_SCANCODE_X},
    {"y", SDL_SCANCODE_Y}, {"z", SDL_SCANCODE_Z}, {"space", SDL_SCANCODE_SPACE},
    {"up", SDL_SCANCODE_UP}, {"down", SDL_SCANCODE_DOWN}, {"left", SDL_SCANCODE_LEFT},
    {"right", SDL_SCANCODE_RIGHT}, {"escape", SDL_SCANCODE_ESCAPE}, {"return", SDL_SCANCODE_RETURN}
};


void InputHandler::processInput()
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
        switch (event.type)
        {
        case SDL_EVENT_QUIT: exit(0);
        case SDL_EVENT_MOUSE_MOTION: case SDL_EVENT_MOUSE_BUTTON_DOWN:
            //todo: Handle the mouse input
            break;
        case SDL_EVENT_KEY_UP:
            //todo: handleKeyRelease();
            break;
        case SDL_EVENT_KEY_DOWN:
            handleKeyPress();
            break;
        default: break;
        }
}

void InputHandler::bindKeyToAction(SDL_Keycode k, Actions a) {
    keyActionBindings_[k] = a;
}

void InputHandler::addCommand(Actions a, const Command &c) {
    actionPressedCommandBindings_[a] = c;
}

SDL_Keycode InputHandler::string_to_SDLK(ryutil::str_cr baby) {
    auto well = keyMap.find(ryutil::toLower(baby));
    return well != keyMap.end() ? well->second : SDL_SCANCODE_UNKNOWN;
}


void InputHandler::handleKeyPress() {
    int keyLen{};
    const bool * keyboard = SDL_GetKeyboardState(&keyLen);

    std::cerr << "Active keys\n";
    for (const auto [keyCode, action] : keyActionBindings_)
    {

        if (keyboard[keyCode])
        {
            std::cerr << "Keycode: " << keyCode << '\n';
            auto iter = actionPressedCommandBindings_.find(action);
            if (iter == actionPressedCommandBindings_.end()) continue;
            iter->second.execute();
        }
    }
}

void InputHandler::handleKeyRelease(){

}