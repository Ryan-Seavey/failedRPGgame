//
// Created by ryanseavey on 1/16/25.
//

#ifndef ACTORPROTODATABASE_HPP
#define ACTORPROTODATABASE_HPP
#include <unordered_map>
#include <string>

#include "Actor.hpp"
#include "../Util/DatabaseInterface.hpp"


class ActorPrototypeDatabase : DatabaseInterface<ryutil::sp<Actor>> {DATABASE_AUTOFILL};

#endif //ACTORPROTODATABASE_HPP
