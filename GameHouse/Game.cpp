//
// Created by ryanseavey on 1/2/25.
//

#include "Game.hpp"

#include <exception>
#include <iostream>
#include <thread>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>

#include "HyperLoader.hpp"
#include "../Audio/MusicMan.hpp"
#include "../Console/Console.hpp"


static float spriteX{50}, spriteY{50};

Game::Game() {
    if (not (
        initializeSDL() &&
        initializeYAML()
        )) {
        std::cerr << "Fatal Error, the game died whilst constructing :(\n";
        std::terminate();
    }
    puttingItAllTogether();
    __cocksuckingDebug();
    isRunning_ = false;
}

bool Game::initializeSDL() noexcept {
    bool itAllWentRight{Renderer9000::initialize()};

    if (Mix_Init(MIX_INIT_MP3) == 0) {
        SDL_Log("Mix_Init failed: %s\n", SDL_GetError());
        return false;
    }


    SDL_AudioSpec desiredSpec = {};
    desiredSpec.freq = 44100;
    desiredSpec.format = SDL_AUDIO_S16LE;
    desiredSpec.channels = 0;

    if (Mix_OpenAudio(0, &desiredSpec) == 0) {
        SDL_Log("Mix_OpenAudioDevice failed: %s\n", SDL_GetError());
        return false;
    }




    return itAllWentRight;
}

bool Game::initializeYAML() noexcept {
    HyperLoader::loadActors();
    HyperLoader::loadMusic();
    HyperLoader::loadTextures(Renderer9000::renderma_);
    HyperLoader::loadMaps();
    HyperLoader::loadKeybinds();
    return true;
}

bool Game::puttingItAllTogether() noexcept {
    playerActor_ = std::dynamic_pointer_cast<RenderActor>(ActorPrototypeDatabase::request("Venom Snake"));
    actors_master_list_.push_back(playerActor_);
    static const std::function moveMaker = [this](float x, float y, int time)
    {
        return Command{[this, x, y]{
            playerActor_->getComponent<MoveComponent>()->addMovementInent(x, y);
        }};
    };
    const Command stop_func = moveMaker(0,0, released);
    InputHandler::bindActionToCommand(up_action, stop_func, moveMaker(0, -1, pressed | held));
    InputHandler::bindActionToCommand(down_action, stop_func, moveMaker(0, 1, pressed | held));
    InputHandler::bindActionToCommand(left_action, stop_func, moveMaker(-1, 0, pressed | held));
    InputHandler::bindActionToCommand(right_action, stop_func,moveMaker(1, 0, pressed | held));
    return true;
}

static constexpr short TICKS_PER_SECOND{60}; //I wonder why North America chose 60hz...
static constexpr short TICK_DURATION{1000/TICKS_PER_SECOND}; //Why is 1000 getting divided by tps? The world wonders. (It's because we gotta get this into milliseconds)

void Game::letsRock() {
    std::thread t{Console::awaitInput};
    t.detach();
    Uint32 lastTick = SDL_GetTicks();

    isRunning_ = true;
    while (isRunning_) {
        Uint32 currentTime = SDL_GetTicks();
        while (currentTime - lastTick >= TICK_DURATION){
            processInput();
            updateGame();
            lastTick += TICK_DURATION;
        }
        generateOutput();
    }
}

void Game::processInput() {
    InputHandler::processInput();
}

void Game::updateGame() {

    for (auto &actor : actors_master_list_) {
        actor->update();
    }

}

void Game::generateOutput() {
    int x, y;
    SDL_GetWindowSize(Renderer9000::window_, &x, &y);
    float w{static_cast<float>(x)}, h{static_cast<float>(y)};
    SDL_FRect backgroundRect{0, 0,  w,h};

    Renderer9000::render(Renderer9000::BACKGROUND, "mb.jpg", &backgroundRect);
    //SDL_RenderTexture(renderma_, backgroundTexture_, nullptr, &backgroundRect);

    // Render sprite
    // SDL_FRect spriteRect = {spriteX, spriteY, 50, 50};
    // Renderer9000::render(0, "vs.webp", &spriteRect);
    //SDL_RenderTexture(renderma_, spriteTexture_, nullptr, &spriteRect);

    for (auto &z : actors_master_list_) {
        auto ready =std::dynamic_pointer_cast<RenderActor>(z).get();
        if (ready) ready->render();
    }


    //ALWAYS THE LAST STEP
    Renderer9000::draw();
}




void Game::__cocksuckingDebug() {
    MusicMan::play("INVISIBLE.wav");
}

