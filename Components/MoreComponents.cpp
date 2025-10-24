//
// Created by ryanseavey on 1/23/25.
//

#include "MoreComponents.hpp"

#include "../Renderer/Renderer9000.hpp"

SpriteComponent::SpriteComponent(ryutil::str_cr tex, SDL_FRect xywh) : texture_{tex}, dstRect(xywh){}

void SpriteComponent::updatePosition(float x, float y) {
    dstRect.x = x;
    dstRect.y = y;
}

bool SpriteComponent::render() {
    Renderer9000::render(0, texture_, &dstRect);
    return true;
}

bool SpriteComponent::update() {
    return true;
}

MoveComponent::MoveComponent(float x, float y, float z) : x_{x}, y_{y}, speed_{z} {}

void MoveComponent::addMovementInent(float x, float y) {
    intent_.x += x;
    intent_.y += y;
}

void MoveComponent::move(float dx, float dy) {
    velocity_.x += dx * speed_;
    velocity_.y += dy * speed_;
}

std::pair<int, int> MoveComponent::getPos() const {
    return {x_, y_};
}

bool MoveComponent::update() {
    if (not intent_.zeroed()) {
        float targetX = intent_.x * speed_;
        float targetY = intent_.y * speed_;

        velocity_.x = std::lerp(velocity_.x, targetX, 0.2f);
        velocity_.y = std::lerp(velocity_.y, targetY, 0.2f);

        intent_.reset();
    }

    x_ += velocity_.x;
    y_ += velocity_.y;

    static constexpr double friction = 0.95; // Choose a value < 1.0 (closer to 1.0 means less friction)
    velocity_.x *= friction;
    velocity_.y *= friction;
    return true;
}

