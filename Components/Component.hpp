//
// Created by ryanseavey on 1/16/25.
//

#ifndef COMPONENT_HPP
#define COMPONENT_HPP


class Component {
public:
    virtual ~Component() = default;
    virtual bool update(){return true;};
    

protected:
    Component() = default;

    //All my homies HATE splicing
    Component(const Component&) = default;
    Component& operator=(const Component&) = default;
};



#endif //COMPONENT_HPP
