//
// Created by ryanseavey on 1/2/25.
//

#ifndef GAME_HPP
#define GAME_HPP

#include <deque>
#include <memory>
#include <string>
#include <SDL3/SDL.h>
#include "../Actor/Actor.hpp"
#include "../Util/RyUtil.hpp"

template<class T> using up = std::unique_ptr<T>;


class Game {
public:
    //Yummy constructor that uses RAII
    Game();
private:
    //Helper functions in the constructor
    bool initializeSDL() noexcept;
    bool initializeYAML() noexcept;
    bool puttingItAllTogether() noexcept;


    enum GameState {
        JustStarting = -2,
        Loading,
        PauseMenuless, //for Loss of Focus... and maybe something else?
        PauseMenu,
        MainMenu,
        Game_overworld,
        Game_battle,
    } gameState_;

public:


    //Starts the game
    void letsRock();

private:
    void processInput();
    void updateGame();
    void generateOutput();

    SDL_Texture *loadTexture(const std::string &filePath);
    void __cocksuckingDebug();

//variables
private:
    bool isRunning_;
    //the goat of goats, the head honcho, nothing goes unseen by the master list
    std::deque<ryutil::sp<Actor>> actors_master_list_;

    ryutil::sp<RenderActor> playerActor_;



};



#endif //GAME_HPP
