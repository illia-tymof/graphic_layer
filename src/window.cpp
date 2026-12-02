#include "window.h"

#include "image.h"

Graphic::Window::Window()
        : m_window { nullptr }
        , m_surface { nullptr }
    {
    }


bool Graphic::Window::create(const std::string& title,
        int w, int h, Uint32 flags,
        int x, int y)
    {
        free();
        m_title = title;
        m_w = w;
        m_h = h;
        m_flags = flags;
        m_x = x;
        m_y = y;
        m_mouseFocus = true;
        m_keyboardFocus = true;
        m_window = SDL_CreateWindow(m_title.c_str(), m_x, m_y, m_w, m_h, m_flags);
        m_surface = nullptr;
    
        if (m_window == nullptr)
        {
            SDL_LogError(SDL_LOG_CATEGORY_VIDEO, "Can't create '%s' window. SDL error: %s", m_title.c_str(), SDL_GetError());
            return false;
        }

        else
        {
            m_id = SDL_GetWindowID(m_window);
            m_shown = true;
        }

        return true;
    }


bool Graphic::Window::createSurface()
    {
        m_surface = SDL_GetWindowSurface(m_window);
        if (m_surface == nullptr)
        {
            SDL_LogError(SDL_LOG_CATEGORY_VIDEO, "Can't create surface for '%s' window. SDL error: %s", m_title.c_str(), SDL_GetError());
            return false;
        }

        return true;
    }

bool Graphic::Window::blit(const Image& image, int x, int y, int w, int h) const
{
    if (image.getSurface() == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_VIDEO, "Can't blit null surface.");
        return false;
    }

    SDL_Rect pasteRect { x, y, w, h };

    if (w == 0 || h == 0)
    {
        SDL_BlitSurface(image.getSurface(), nullptr, m_surface, &pasteRect);
    }

    else
    {
        SDL_BlitScaled(image.getSurface(), NULL, m_surface, &pasteRect);
    }

    return true;
}

void Graphic::Window::update() const
{
    if (m_window != nullptr)
    {
        SDL_UpdateWindowSurface(m_window);
    }
}

void Graphic::Window::focus()
{
    if (!m_shown)
    {
        SDL_ShowWindow(m_window);
    }
    SDL_RaiseWindow(m_window);
}

void Graphic::Window::setTitle(const std::string& title)
{
    m_title = title;
    SDL_SetWindowTitle(m_window, title.c_str());
}

void Graphic::Window::handleEvents(SDL_Event& e)
{
    if (e.type == SDL_WINDOWEVENT && e.window.windowID == static_cast<Uint32>(m_id))
    {
        switch (e.window.event)
        {
        case SDL_WINDOWEVENT_SHOWN:
            m_shown = true;
            break;

        case SDL_WINDOWEVENT_HIDDEN:
            m_shown = false;
            break;

        case SDL_WINDOWEVENT_SIZE_CHANGED:
            m_w = e.window.data1;
            m_h = e.window.data2;
            m_needsRepaint = true;
            break;

        case SDL_WINDOWEVENT_EXPOSED:
            m_needsRepaint = true;
            break;

        case SDL_WINDOWEVENT_ENTER:
            m_mouseFocus = true;
            break;

        case SDL_WINDOWEVENT_LEAVE:
            m_mouseFocus = false;
            break;

        case SDL_WINDOWEVENT_FOCUS_GAINED:
            m_keyboardFocus = true;
            break;

        case SDL_WINDOWEVENT_FOCUS_LOST:
            m_keyboardFocus = false;
            break;

        case SDL_WINDOWEVENT_MINIMIZED:
            m_minimized = true;
            break;

        case SDL_WINDOWEVENT_MAXIMIZED:
            m_minimized = false;
            break;

        case SDL_WINDOWEVENT_RESTORED:
            m_minimized = false;
            break;

        case SDL_WINDOWEVENT_CLOSE:
            m_closed = true;
            SDL_HideWindow(m_window);
            break;
        }
    }
}

bool Graphic::Window::pollRepaint()
{
    bool result = m_needsRepaint;
    m_needsRepaint = false;
    return result;
}