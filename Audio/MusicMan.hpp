//
// Created by ryanseavey on 1/17/25.
//

#ifndef MUSICMAN_HPP
#define MUSICMAN_HPP
#include <SDL3_mixer/SDL_mixer.h>

#include "../Util/DatabaseInterface.hpp"

class MusicMan : DatabaseInterface<Mix_Music *> {
    DATABASE_AUTOFILL

    static bool play(ryutil::str_cr song) {
        bool allIsWell = Mix_PlayMusic(request(song), -1);
        if (not allIsWell) { // -1 = loop indefinitely
            std::cerr << "Mix_PlayMusic Error: " << SDL_GetError() << "\n";
        }
        return allIsWell;
    }
};

class SFXMan : DatabaseInterface<Mix_Chunk *> {
    DATABASE_AUTOFILL

    static bool play(ryutil::str_cr song) {
        bool allIsWell = Mix_PlayChannel(-1, request(song), 0);
        if (not allIsWell) { // -1 = loop indefinitely
            std::cerr << "Mix_PlayChannel Error: " << SDL_GetError() << "\n";
        }
        return allIsWell;
    }
};

#endif //MUSICMAN_HPP
