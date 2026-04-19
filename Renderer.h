//
//  Renderer.h
//  game_engine
//
//  Created by Yutong Zhou on 2/6/26.
//

#ifndef RENDERER_H
#define RENDERER_H

#include "SDL2/SDL.h"
//#include "rapidjson/document.h"
#include "Helper.h"
#include "SDL2_ttf/SDL_ttf.h"

#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"

struct Renderer {
    inline static SDL_Window * window;
    inline static SDL_Renderer * ptr;
    inline static int x_resolution;
    inline static int y_resolution;
    inline static int clear_color_r;
    inline static int clear_color_g;
    inline static int clear_color_b;
    
    inline static float zoom_factor = 1.0f;
    inline static float center_pos;
//    TTF_Font * font_ptr;
    
    
//    Renderer() {};
    static void set_renderer(const std::string & game_title, int x_resolution_in, int y_resolution_in, int clear_color_r_in, int clear_color_g_in, int clear_color_b_in) {
        x_resolution = x_resolution_in;
        y_resolution = y_resolution_in;
        clear_color_r = clear_color_r_in;
        clear_color_g = clear_color_g_in;
        clear_color_b = clear_color_b_in;
        window = Helper::SDL_CreateWindow(game_title.c_str(), 100, 100, x_resolution, y_resolution, SDL_WINDOW_SHOWN);
        ptr = Helper::SDL_CreateRenderer(window, -1, SDL_RENDERER_PRESENTVSYNC);
//        font_ptr = nullptr;
        clear_render();
    }
    
    
//    void render_text(const std::string & text, TTF_Font * font_ptr, int font_size, SDL_Color font_color, int x, int y) {
//        if (text == "") return;
//        TTF_SetFontSize(font_ptr, font_size);
//        SDL_Surface * surface = TTF_RenderText_Solid(font_ptr, text.c_str(), font_color);
//        SDL_Texture * texture = SDL_CreateTextureFromSurface(ptr, surface);
//        SDL_FRect dest_frect = {float(x), float(y), float(surface->w), float(surface->h)};
//        SDL_FreeSurface(surface);
//        Helper::SDL_RenderCopy(ptr, texture, NULL, &dest_frect);
//        SDL_DestroyTexture(texture);
//    }
//    
//    void render_surface(SDL_Surface * surface, int x, int y) {
//        SDL_Texture * texture = SDL_CreateTextureFromSurface(ptr, surface);
//        SDL_FRect dest_frect = {float(x), float(y), float(surface->w), float(surface->h)};
//        SDL_FreeSurface(surface);
//        Helper::SDL_RenderCopy(ptr, texture, NULL, &dest_frect);
//        SDL_DestroyTexture(texture);
//    }
    
    static void clear_render() {
        SDL_SetRenderDrawColor(ptr, clear_color_r, clear_color_g, clear_color_b, 1);
        SDL_RenderClear(ptr);
    }
    
};

#endif
