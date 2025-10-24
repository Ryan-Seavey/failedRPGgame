//
// Created by ryanseavey on 1/16/25.
//

#ifndef ACTOR_HPP
#define ACTOR_HPP

#include <deque>
#include <string>

#include "../Components/Component.hpp"
#include "../Util/RyUtil.hpp"
#include "../Components/Renderable.hpp"

struct Actor {
    virtual ~Actor() = default;
    Actor() = default;
    Actor(ryutil::str_cr name) : name_(name){}

    std::string name_;

    std::deque<ryutil::sp<Component>> components_;

    void addComponent(ryutil::sp<Component>);

    template<class subType, class ... Args>
    void emplaceComponent(Args &&... args);

    template<class request>
    ryutil::sp<request>  getComponent();

    bool update();
};


template<class subType, class ... Args>
void Actor::emplaceComponent(Args &&... args) {
    components_.emplace_back(std::make_shared<subType>(std::forward<Args>(args)...));
}

template<class request>
ryutil::sp<request> Actor::getComponent() {
    for (auto & c : components_) {
        auto d = std::dynamic_pointer_cast<request>(c);
        if (d) return d;
    }
    return nullptr;
}

struct RenderActor implements Renderable, Actor{
    using Actor::Actor;
    bool render() override;

    ~RenderActor() override = default;


};


#endif //ACTOR_HPP
