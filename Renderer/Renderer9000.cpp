//
// Created by ryanseavey on 1/22/25.
//

#include "Renderer9000.hpp"

bool Renderer9000::initialize() noexcept{
    bool itAllWentRight{true};
    if (not SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        SDL_Log("Oh boy, SDL couldn't even start that there audiovisual!\n%s", SDL_GetError());
        itAllWentRight = false;
    }
    window_ = SDL_CreateWindow(
        "Goat Game",
        854,
        480,
        0
        );

    if (not window_) {
        SDL_Log("Alas, the window was ne'er born...\n%s", SDL_GetError());
        itAllWentRight = false;
    }

    renderma_ = SDL_CreateRenderer(
        window_,
        nullptr
    );

    if (not renderma_) {
        SDL_Log("No... not renderma...\n%s", SDL_GetError());
        itAllWentRight = false;
    }

    return itAllWentRight;
}

void Renderer9000::draw() {
    for (const auto &thePair : buffer_) {
        RenderDetails renderMe = thePair.second;
        SDL_RenderTexture(
            renderma_,
            renderMe.texture,
            renderMe.srcRect,
            renderMe.dstRect);
    }
    SDL_RenderPresent(renderma_);
    buffer_.clear();
}

void Renderer9000::render(z_buffer layer, ryutil::str_cr spriteName, SDL_FRect * xywh) {
    buffer_.emplace(layer,
        RenderDetails{
            .texture = inventory_[spriteName],
            .dstRect = xywh,
            .angle = 0.0f,
        });

}
