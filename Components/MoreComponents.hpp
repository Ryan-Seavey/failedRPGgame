//
// Created by ryanseavey on 1/23/25.
//

#ifndef MORECOMPONENTS_HPP
#define MORECOMPONENTS_HPP
#include <cmath>

#include "Component.hpp"
#include "../Util/RyUtil.hpp"
#include <SDL3/SDL.h>

#include "Renderable.hpp"


class SpriteComponent implements Component, Renderable{
    std::string texture_;
    SDL_FRect dstRect;
public:
    SpriteComponent(ryutil::str_cr tex, SDL_FRect xywh);
    void updatePosition(float x, float y);
    bool render() override;
    bool update() override;
};

    class MoveComponent implements Component{
        float x_, y_;
        struct {
            float x{}, y{};
            void reset(){x = y = 0;}
            bool zeroed(){return x == 0 && y == 0;}
            void normalize() {
                float length = std::sqrt(x * x + y * y);
                length > 0 ? (y /= length, x/= length)  : (x = 0, y =0);
            }
        } velocity_, intent_;
        float speed_;
    public:
        MoveComponent(float x, float y, float z);
        void addMovementInent(float x, float y);
        void move(float dx, float dy);
        std::pair<int,int> getPos() const;
        bool update() override;
    };

class AudioComponent implements Component{
    public:
};

class CollisionComponent implements Component{
    public:
};

class InputComponent implements Component{
    public:
};

class AI_Component implements Component{


};


#endif //MORECOMPONENTS_HPP
