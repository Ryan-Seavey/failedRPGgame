//
// Created by ryanseavey on 1/20/25.
//

#ifndef RENDERABLE_HPP
#define RENDERABLE_HPP
#include "Component.hpp"
#include "../Util/RyUtil.hpp"


interface Renderable {
    virtual ~Renderable() = default;
    virtual bool render() = 0;

protected:
    Renderable() = default;

    //All my homies HATE splicing 2
    Renderable(const Renderable&) = default;
    Renderable& operator=(const Renderable&) = default;
};


#endif //RENDERABLE_HPP
