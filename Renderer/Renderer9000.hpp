//
// Created by ryanseavey on 1/22/25.
//

#ifndef RENDERER9000_HPP
#define RENDERER9000_HPP
#include <map>
#include <SDL3/SDL.h>

#include "../Util/DatabaseInterface.hpp"

//it took 8999 previous iterations to get this renderer right
class Renderer9000 implements DatabaseInterface<SDL_Texture *>{
    DATABASE_AUTOFILL

    enum : char {
        BACKGROUND = -128,
        HIGH_PRIORITY = -127,
        MED_PRIORITY = -64,
        LOW_PRIORITY = -32,
        GENERIC = 0,

    };

    struct RenderDetails {
        SDL_Texture* texture;   // The texture to render
        SDL_FRect* srcRect = nullptr;      // Source rectangle (nullptr for full texture)
        SDL_FRect* dstRect;      // Destination rectangle
        double angle = 0.0;     // Rotation angle in degrees
        SDL_Point* center = nullptr; // Rotation center (nullptr for default)
        SDL_FlipMode flip = SDL_FLIP_NONE; // Flip mode
    };

    static bool initialize() noexcept;


    //draws everything in the buffer according to its z buffer
    static void draw();

    //Request to render this given sprite by adding it to the buffer where it will be rendered when render is called.
    //Put - 1 if you don't give a shit about order.

    static void render(char layer, ryutil::str_cr spriteName, SDL_FRect * xywh);

    static inline SDL_Renderer * renderma_;

    static inline SDL_Window * window_;

private:
    using z_buffer = char;
    static inline std::multimap<z_buffer, RenderDetails> buffer_;

};



#endif //RENDERER9000_HPP
