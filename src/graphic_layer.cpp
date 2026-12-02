#include "graphic_layer.h"

bool Graphic::init(int subsystem)
{
    bool succeed { true };

    initedSubsystems |= subsystem;

    if (subsystem & Init::init_sdl)
    {
        if (SDL_Init(SDL_INIT_EVERYTHING))
        {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Can't init SDL. SDL error: %s", SDL_GetError());
            succeed = false;
        }
    }

    if (subsystem & Init::init_img)
    {
        if ((IMG_Init(imgFlags) & imgFlags) != imgFlags)
        {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Can't init IMG. IMG error: %s", IMG_GetError());
            succeed = false;
        }
    }

    if (subsystem & Init::init_ttf)
    {
        if (TTF_Init())
        {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Can't init TTF. TTF error: %s", TTF_GetError());
            succeed = false;
        }
    }

    if (subsystem & Init::init_mix)
    {
        if ((Mix_Init(mixerFlags) & mixerFlags) != mixerFlags)
        {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Can't init Mixer. Mixer error: %s", Mix_GetError());
            succeed = false;
        }

        if (Mix_OpenAudio(soundFrequency, soundFormat, soundChannels, soundChunkSize) < 0)
        {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Can't init Mixer. Mixer error: %s", Mix_GetError());
            succeed = false;
        }
    }

    return succeed;
}

void Graphic::quit()
{
    Mix_CloseAudio();
    Mix_Quit();
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
}