#include "graphic_layer.h"
#include <SDL2/SDL.h>

#include <array>
int main([[maybe_unused]] int argc, [[maybe_unused]] char* args[])
{
    if (Graphic::init(Graphic::Init::init_sdl | Graphic::Init::init_img | Graphic::Init::init_mix))
    {
        std::array<bool, 5*5> mono {
            1, 0, 1, 0, 0,
            0, 1, 1, 0, 0,
            0, 0, 1, 0, 0,
            0, 0, 1, 1, 0,
            0, 0, 1, 0, 1
        };

        std::array<Graphic::Window, 3> win {};
        win[0].create("GRaphic LaYeR");
        win[1].create("win2");
        win[2].create("win3");

        win[1].setTitle("bonus window");

        std::array<Graphic::Renderer, 3> rend {};
        for (std::size_t i {}; i < rend.size(); ++i)
        {
            rend[i].create(win[i], -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
        }

        Graphic::Texture texture {};
        texture.create(rend[0], SDL_PIXELFORMAT_RGB888, SDL_TEXTUREACCESS_STREAMING, 5, 5);
        
        std::array<Uint32, 5*5> newTexture {};
        for (std::size_t i {}; i < newTexture.size(); ++i)
        {
            newTexture[i] = (mono[i]) ? 0x00FFB000 : 0x000A0600;
        }

        texture.update(&newTexture);

        SDL_Event event;
        bool running { true };
        while (running)
        {
            while (SDL_PollEvent(&event))
            {
                if (event.type == SDL_QUIT)
                {
                    running = false;
                }

                for (std::size_t i {}; i < win.size(); ++i)
                {
                    win[i].handleEvents(event);
                }

                bool anyOpenWindow { false };
                for (std::size_t i {}; i < win.size(); ++i)
                {
                    if (!win[i].isClosed())
                    {
                        anyOpenWindow = true;
                    }
                }

                if (!anyOpenWindow)
                {
                    running = false;
                }
            }

            for (std::size_t i {}; i < rend.size(); ++i)
            {
                rend[i].setColor(0, 0, 0);
                rend[i].clear();
            }
            rend[1].setColor(43, 54, 98);

            /* for layer-undefined functionality: */
            SDL_Rect rect { 69, 23, 245, 181 };
            SDL_RenderFillRect(rend[1].getRenderer(), &rect);

            rend[2].setColor(200, 0, 200, 255);
            SDL_RenderDrawLine(rend[2].getRenderer(), 0, 0, win[2].getWidth(), win[2].getHeight());

            rend[0].copy(texture, 0, 0, 100, 100);

            for (std::size_t i {}; i < win.size(); ++i)
            {
                if (win[i].isShown())
                    rend[i].present();
            }
        }
    }
    Graphic::quit();
    return 0;
}