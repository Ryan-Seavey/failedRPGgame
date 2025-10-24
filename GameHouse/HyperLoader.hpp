//
// Created by ryanseavey on 1/17/25.
//

#ifndef LEVELLOADER_HPP
#define LEVELLOADER_HPP

#include <filesystem>
#include <iostream>
#include <yaml-cpp/yaml.h>
#include "../Actor/ActorPrototypeDatabase.hpp"
#include "../Audio/MusicMan.hpp"
#include "../Components/MoreComponents.hpp"
#include "../InputHandler/InputHandler.hpp"
#include "../Renderer/Renderer9000.hpp"

namespace HyperLoader {

    static void loadActors() {
        try {
            for (auto &file : std::filesystem::directory_iterator("../MFCRPG/Actors")) {
                if (not file.is_regular_file()){continue;}
                std::ostringstream log;
                YAML::Node fileData = YAML::LoadFile(file.path());

                if (not fileData["actor"]) return;
                fileData = fileData["actor"];
                bool hasSprite{fileData["sprite"]};
                ryutil::sp<Actor> newbie = hasSprite ? std::make_shared<RenderActor>(fileData["name"].as<std::string>()) : std::make_shared<Actor>(fileData["name"].as<std::string>());
                if (hasSprite) {
                    newbie->emplaceComponent<SpriteComponent>(fileData["sprite"].as<std::string>(), SDL_FRect{50,50,50,50});
                    log << " with Sprite named " << fileData["sprite"].as<std::string>();
                }
                if (fileData["isPlayer"] && fileData["isPlayer"].as<bool>()) {
                    newbie->emplaceComponent<MoveComponent>(50, 50, 5);
                    newbie->emplaceComponent<InputComponent>();
                    log << " as a player entity";
                }
                ActorPrototypeDatabase::add(newbie->name_, newbie);
                std::clog << "ACTOR: Added actor prototype: " << newbie->name_ << (log.str().length() > 0 ? log.str() : " with nothing") << ".\n";

            }





        } catch (const std::exception &e) {
            std::cerr << e.what() << '\n';
        }

    }


    static void loadMusic() {

        for (auto &entry : std::filesystem::directory_iterator("../MFCRPG/Sound/Music")) {
            Mix_Music *temp = Mix_LoadMUS(entry.path().c_str());
            if (not temp) {
                SDL_Log("MUSIC: Could not load music file: %s", entry.path().c_str());
                continue;
            }
            std::clog << "MUSIC: Added " << entry.path().filename() << '\n';
            MusicMan::add(entry.path().filename(), temp);
        }
    }

    static void loadTextures(SDL_Renderer * renderma) {
        for (auto &entry : std::filesystem::directory_iterator("../MFCRPG/Textures")) {
            SDL_Surface* surface = IMG_Load(entry.path().c_str());
            if (!surface) {
                std::cerr << "TEXTURE: IMG_Load Error: " << SDL_GetError() << "\n";
                std::abort();
            }
            SDL_Texture* texture = SDL_CreateTextureFromSurface(renderma, surface);
            if (not texture) {
                SDL_Log("TEXTURE: Could not load texture file: %s", entry.path().c_str());
                continue;
            }
            SDL_DestroySurface(surface);
            Renderer9000::add(entry.path().filename(), texture);
            std::clog << "TEXTURE: Added " << entry.path().filename() << '\n';
        }
    }

    static void loadMaps() {
        try {
            for (auto &file : std::filesystem::directory_iterator("../MFCRPG/Maps")) {
                if (not file.is_regular_file()){continue;}

                YAML::Node fileData = YAML::LoadFile(file.path());

                if (not fileData["map"]) return;
                else fileData = fileData["map"];


            }

        } catch (const std::exception &e) {
            std::cerr << e.what();
        }
    }

    static void loadKeybinds() {
        YAML::Node fileData = YAML::LoadFile("../MFCRPG/config.yaml");
        std::ostringstream log;
        log << "Loading keybinds...\n";

        if (not fileData["controls"]) {
            std::cerr << "Invalid config.yaml!\n";
            std::exit(-1);
        }

        fileData = fileData["controls"];
        static constexpr std::pair<const char *, Actions> keyWords[] = {
            {"MoveUp", up_action}, {"MoveDown", down_action},
            {"MoveLeft", left_action}, {"MoveRight", right_action},
            {"Pause", pause_action}
        };
        for (const auto& i : keyWords) {
            const YAML::Node& actionKeys = fileData[i.first];
            if (!actionKeys) {
                log << "Warning: No keys defined for " << i.first << ", idiot!\n";
                continue;
            }

            for (const auto &keyNode : actionKeys){
                std::string keyStr = keyNode.as<std::string>();
                SDL_Keycode sdlKey = InputHandler::string_to_SDLK(keyStr);
                log << "Assigning " << keyStr << " to " << sdlKey << '\n';
                InputHandler::bindKeyToAction(sdlKey, i.second);
            }
        }
        std::clog << log.str();
    }


}


#endif //LEVELLOADER_HPP
