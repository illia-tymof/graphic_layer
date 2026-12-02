#include "font.h"

bool Graphic::Font::load(const std::string& path, int size)
{
    free();

    m_font = TTF_OpenFont(path.c_str(), size);

    if (m_font == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Can't open font. TTF error: %s", TTF_GetError());
        return false;
    }

    return true;
}