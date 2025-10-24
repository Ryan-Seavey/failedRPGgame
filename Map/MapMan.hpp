//
// Created by ryanseavey on 1/18/25.
//

#ifndef MAPMAN_HPP
#define MAPMAN_HPP
#include "../Util/DatabaseInterface.hpp"

struct Map {
  std::string name;
  std::string background;
  std::string BGM;
};

class MapMan extends DatabaseInterface<Map> {
    DATABASE_AUTOFILL

    static inline Map &currentMap;
};

#endif //MAPMAN_HPP
