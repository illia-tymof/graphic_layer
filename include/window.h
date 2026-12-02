#ifndef WINDOW_H
#define WINDOW_H

#include <string>

#include <SDL2/SDL.h>

namespace Graphic
{
    class Image;

    class Window
    {
    public:
        Window();

        ~Window()
        {
            free();
        }

        bool create(const std::string& title = "?",
            int w = 300, int h = 200, Uint32 flags = SDL_WINDOW_SHOWN,
            int x = SDL_WINDOWPOS_UNDEFINED, int y = SDL_WINDOWPOS_UNDEFINED);
        bool createSurface();
        bool blit(const Image& image, int x = 0, int y = 0, int w = 0, int h = 0) const;
        void update() const;

        void focus();
        void setTitle(const std::string& title);
        void handleEvents(SDL_Event& e);
        bool pollRepaint();
    
        void free()
        {
            if (m_surface != nullptr) { SDL_FreeSurface(m_surface); m_surface = nullptr; }
            if (m_window != nullptr) { SDL_DestroyWindow(m_window); m_window = nullptr; }
        }

        int getWidth() { SDL_GetWindowSize(m_window, &m_w, &m_h); return m_w; }
        int getHeight() { SDL_GetWindowSize(m_window, &m_w, &m_h); return m_h; }

        bool hasMouseFocus() const { return m_mouseFocus; }
        bool hasKeyboardFocus() const { return m_keyboardFocus; }
        bool isMinimized() const { return m_minimized; }
        bool isShown() const { return m_shown; }
        bool isClosed() const { return m_closed; }

        SDL_Window* getWindow() const { return m_window; }
        SDL_Surface* getSurface() const { return m_surface; }

        Window(const Window&) = delete;
        Window operator=(const Window&) = delete;

    private:
        SDL_Window* m_window { nullptr };
        SDL_Surface* m_surface { nullptr };
        int m_id {};

        std::string m_title {};
        int m_x {};
        int m_y {};
        int m_w {};
        int m_h {};
        Uint32 m_flags {};

        bool m_needsRepaint {};
        bool m_closed {};
        bool m_mouseFocus {};
        bool m_keyboardFocus {};
        bool m_fullScreen {};
        bool m_minimized {};
        bool m_shown {};
    };
}

#endif