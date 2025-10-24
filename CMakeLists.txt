cmake_minimum_required(VERSION 3.28)
project(mfcRPG)

set(CMAKE_CXX_STANDARD 23)

set(CMAKE_CXX_COMPILER clang++-18)

add_compile_options(-Wall -Wextra -pedantic)

add_executable(mfcRPG main.cpp
        GameHouse/Game.cpp
        GameHouse/Game.hpp
        Actor/Actor.hpp
        Actor/ActorPrototypeDatabase.hpp
        Components/Component.hpp
        GameHouse/HyperLoader.hpp
        Util/RyUtil.hpp
        Util/DatabaseInterface.hpp
        Audio/MusicMan.hpp
        Map/MapMan.hpp
        Components/Renderable.hpp
        Renderer/Renderer9000.cpp
        Renderer/Renderer9000.hpp
        Actor/Actor.cpp
        Util/Convenient_ptr.cpp
        Components/MoreComponents.cpp
        Components/MoreComponents.hpp
        InputHandler/InputHandler.cpp
        InputHandler/InputHandler.hpp
        Console/Console.cpp
        Console/Console.hpp
)
find_package(SDL3 REQUIRED)
find_package(SDL3_image REQUIRED)
find_package(SDL3_mixer REQUIRED)
find_package(yaml-cpp REQUIRED)
find_package(glm REQUIRED)
target_link_libraries(mfcRPG PRIVATE SDL3::SDL3 SDL3_image::SDL3_image SDL3_mixer::SDL3_mixer yaml-cpp)
