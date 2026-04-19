//
//  ImageDB.h
//  game_engine
//
//  Created by Yutong Zhou on 2/6/26.
//

#ifndef IMAGEDB_H
#define IMAGEDB_H

#include <unordered_map>
#include "SDL2/SDL.h"
#include "SDL2_image/SDL_image.h"
#include <rapidjson/document.h>
#include <string>
#include <vector>
#include "Parser.h"
#include "Renderer.h"
#include "Camera.h"



struct UIRequest {
    std::string image_name;
    int x;
    int y;
    Uint8 r = 255;
    Uint8 g = 255;
    Uint8 b = 255;
    Uint8 a = 255;
    int sorting_order;
    
    UIRequest() {}
    UIRequest(const std::string & image_name_in, int x_in, int y_in)
    : image_name(image_name_in), x(x_in), y(y_in), sorting_order(0) {};
    UIRequest(const std::string & image_name, int x, int y, Uint8 r, Uint8 g, Uint8 b, Uint8 a, int sorting_order)
    : image_name(image_name), x(x), y(y), r(r), g(g), b(b), a(a), sorting_order(sorting_order) {}
};

struct {
    bool operator()(const UIRequest & a, const UIRequest & b) {
        return a.sorting_order < b.sorting_order;
    }
}UIRequestLess;

struct ImageRequest {
    std::string image_name;
    float x;
    float y;
    int rotation_degrees = 0;
    float scale_x = 1.0f;
    float scale_y = 1.0f;
    float pivot_x = 0.5f;
    float pivot_y = 0.5f;
    Uint8 r = 255;
    Uint8 g = 255;
    Uint8 b = 255;
    Uint8 a = 255;
    int sorting_order = 0;
    
    ImageRequest() {}
    ImageRequest(const std::string & image_name_in, float x_in, float y_in)
    : image_name(image_name_in), x(x_in), y(y_in), sorting_order(0), r(255), g(255), b(255), a(255) {}
    ImageRequest(const std::string & image_name, float x, float y, int rotation_degrees, float scale_x, float scale_y, float pivot_x, float pivot_y, Uint8 r, Uint8 g, Uint8 b, Uint8 a, int sorting_order)
    : image_name(image_name), x(x), y(y), rotation_degrees(rotation_degrees), scale_x(scale_x), scale_y(scale_y), pivot_x(pivot_x), pivot_y(pivot_y), r(r), g(g), b(b), a(a), sorting_order(sorting_order) {}
};

struct {
    bool operator()(const ImageRequest & a, const ImageRequest & b) {
        return a.sorting_order < b.sorting_order;
    }
}ImageRequestLess;

struct PixelRequest {
    int x;
    int y;
    Uint8 r;
    Uint8 g;
    Uint8 b;
    Uint8 a;
    PixelRequest() {}
    PixelRequest(int x, int y, Uint8 r, Uint8 g, Uint8 b, Uint8 a)
    : x(x), y(y), r(r), g(g), b(b), a(a) {}
};

struct ImageDB {
//    std::vector<SDL_Texture *> intro_img;
    inline static std::unordered_map<std::string, SDL_Texture *> img_map;
    
    inline static std::vector<UIRequest> ui_requests;
    inline static std::vector<ImageRequest> img_requests;
    inline static std::vector<PixelRequest> pix_requests;
//    Parser parser;
//    std::shared_ptr<Renderer> renderer;
//    void config(const rapidjson::Value & img_list);
    
//    ImageDB();
//    void set_renderer(std::shared_ptr<Renderer> renderer_in);
    static SDL_Texture * get_img(const std::string & img_name);
    static SDL_Texture * load_img(const std::string & img_name);
    
    static void DrawUI(const std::string & image_name, float x, float y);
    static void DrawUIEx(const std::string & image_name, float x, float y, float r, float g, float b, float a, int sorting_order);
    static void Draw(const std::string & image_name, float x, float y);
    static void DrawEx(const std::string & image_name, float x, float y, float rotation_degrees, float scale_x, float scale_y, float pivot_x, float pivot_y, float r, float g, float b, float a, int sortig_order);
    static void DrawPixel(float x, float y, float r, float g, float b, float a);
    
    static void clear_render_info();
    
    static void render_clear_ui_requests();
    static void render_clear_img_requests();
    static void render_clear_pix_requests();
    
    static void create_default_particle_texture_with_name(const std::string & name);
    
//    int intro_img_tracker;
//    SDL_Texture * intro_img_get_next();
//    bool intro_img_reach_end();
//    ~ImageDB(); // need this destructor to destory all SDL_Texture *
};

#endif
