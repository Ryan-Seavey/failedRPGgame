//
// Created by ryanseavey on 1/17/25.
//

#ifndef DATABASEINTERFACE_HPP
#define DATABASEINTERFACE_HPP
#include "RyUtil.hpp"

#define DATABASE_AUTOFILL public: using DatabaseInterface::add; using DatabaseInterface::request;

template <class Stored>
struct DatabaseInterface {
protected:
    static inline ryutil::database<Stored> inventory_;
public:

    static void add(ryutil::str_cr name, Stored storee) {
        inventory_[name] = storee;
    }

    static Stored & request(ryutil::str_cr name) {
        return inventory_[name];
    }

};



#endif //DATABASEINTERFACE_HPP
