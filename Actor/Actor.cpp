//
// Created by ryanseavey on 1/23/25.
//
#include "Actor.hpp"
#include "../Components/MoreComponents.hpp"
void Actor::addComponent(ryutil::sp<Component>x) {
    components_.push_back(std::move(x));
}

bool Actor::update() {
    bool success{true};
    for (auto & comp : components_) {
        if (not comp->update()) success = false;
    }
    return success;
}

bool RenderActor::render() {
    auto moveComponent = getComponent<MoveComponent>();
    auto spriteComponent = getComponent<SpriteComponent>();
    if (not spriteComponent) return false;
    if (moveComponent) {
        auto [x, y] = moveComponent->getPos();
        spriteComponent->updatePosition(x, y);
    }
    spriteComponent->render();

    return true;
}
