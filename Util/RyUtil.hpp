//
// Created by ryanseavey on 1/17/25.
//

#ifndef RYUTIL_HPP
#define RYUTIL_HPP
#include <algorithm>
#include <memory>
#include <unordered_map>

namespace ryutil {

    // I HATE STD::UNIQUE PTR!!! I HATE STD::UNIQUE PTR!!!
#include "Convenient_ptr.cpp"

    template <class T> using cp = convenient_ptr<T>;
    template <class T> using sp = std::shared_ptr<T>;
    template <class T> using wp = std::weak_ptr<T>;
    template <class T> using up = std::unique_ptr<T>;

    using str_cr = const std::string &;

    template <class T> using database = std::unordered_map<std::string, T>;

#define extends : public
#define implements : public
#define interface struct

    [[nodiscard]] static std::string toLower(str_cr str)  {
        std::string result = str;
        std::ranges::transform(result, result.begin(), ::tolower);
        return result;
    }

    static void toLower(std::string * str) {
        *str = toLower(*str);
    }


}


#endif //RYUTIL_HPP
