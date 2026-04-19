//
//  ImageDB.cpp
//  game_engine
//
//  Created by Yutong Zhou on 2/6/26.
//

#include "ImageDB.h"

//ImageDB::ImageDB() : intro_img_tracker(0) {}

//void ImageDB::set_renderer(std::shared_ptr<Renderer> renderer_in) {
//    renderer = renderer_in;
//}
//
//void ImageDB::config(const rapidjson::Value & img_list) {
//    for (rapidjson::SizeType ii = 0; ii < img_list.Size(); ii++) {
//        std::string img_name = img_list[ii].GetString();
//        SDL_Texture * img_ptr = load_img(img_name);
//        img_map[img_name] = img_ptr;
////        intro_img.push_back(img_ptr);
//    }
//}

SDL_Texture * ImageDB::load_img(const std::string & img_name) {
    std::string img_path = "resources/images/" + img_name + ".png";
    if(!Parser::check_file(img_path)) {
        std::cout << "error: missing image " << img_name;
        exit(0);
    }
    return IMG_LoadTexture(Renderer::ptr, img_path.c_str());
}

SDL_Texture * ImageDB::get_img(const std::string & img_name) {
    if (img_map.find(img_name) != img_map.end()) return img_map[img_name];
    return img_map[img_name] = load_img(img_name);
}

//ImageDB::~ImageDB() {
//    for (auto [key, img_texture_ptr] : img_map) {
//        SDL_DestroyTexture(img_texture_ptr);
//    }
//}
//
//SDL_Texture * ImageDB::intro_img_get_next() {
//    if (intro_img_tracker < intro_img.size()) return intro_img[intro_img_tracker++];
//    else return intro_img.back();
//}
//
//bool ImageDB::intro_img_reach_end() {
//    return intro_img_tracker >= intro_img.size();
//}

void ImageDB::DrawUI(const std::string & image_name, float x, float y) {
    ui_requests.emplace_back(image_name, x, y);
}

void ImageDB::DrawUIEx(const std::string & image_name, float x, float y, float r, float g, float b, float a, int sorting_order) {
    ui_requests.emplace_back(image_name, x, y, r, g, b, a, sorting_order);
}

void ImageDB::Draw(const std::string & image_name, float x, float y) {
    img_requests.emplace_back(image_name, x, y);
}

void ImageDB::DrawEx(const std::string & image_name, float x, float y, float rotation_degrees, float scale_x, float scale_y, float pivot_x, float pivot_y, float r, float g, float b, float a, int sortig_order) {
    img_requests.emplace_back(image_name, x, y, rotation_degrees, scale_x, scale_y, pivot_x, pivot_y, r, g, b, a, sortig_order);
}

void ImageDB::DrawPixel(float x, float y, float r, float g, float b, float a) {
    pix_requests.emplace_back(x, y, r, g, b, a);
}

void ImageDB::render_clear_ui_requests() {
    std::stable_sort(ui_requests.begin(), ui_requests.end(), UIRequestLess);
    SDL_RenderSetScale(Renderer::ptr, 1.0f, 1.0f);
    for (auto & request : ui_requests) {
        SDL_Texture * img_ptr = get_img(request.image_name);
        float img_width, img_height;
        Helper::SDL_QueryTexture(img_ptr, &img_width, &img_height);
        
        SDL_FRect destrect = {(float)request.x, (float)request.y, img_width, img_height};
        
        SDL_SetTextureColorMod(img_ptr, request.r, request.g, request.b);
        SDL_SetTextureAlphaMod(img_ptr, request.a);
        
        Helper::SDL_RenderCopy(Renderer::ptr, img_ptr, NULL, &destrect);
        
        SDL_SetTextureColorMod(img_ptr, 255, 255, 255);
        SDL_SetTextureAlphaMod(img_ptr, 255);
    }
    ui_requests.clear();
}
void ImageDB::render_clear_img_requests() {
    std::stable_sort(img_requests.begin(), img_requests.end(), ImageRequestLess);
    SDL_RenderSetScale(Renderer::ptr, Camera::zoom_factor, Camera::zoom_factor);
    
    for (auto & request : img_requests) {
        const int pixels_per_meter = 100;
        glm::vec2 final_rendering_pos = glm::vec2(request.x, request.y) - Camera::center_pos;
        
        SDL_Texture * img_ptr = get_img(request.image_name);
        SDL_FRect img_rect;
        Helper::SDL_QueryTexture(img_ptr, &img_rect.w, &img_rect.h);
        
        int flip_mode = SDL_FLIP_NONE;
        if (request.scale_x < 0) flip_mode |= SDL_FLIP_HORIZONTAL;
        if (request.scale_y < 0) flip_mode |= SDL_FLIP_VERTICAL;
        
        float x_scale = glm::abs(request.scale_x);
        float y_scale = glm::abs(request.scale_y);
        
        img_rect.w *= x_scale;
        img_rect.h *= y_scale;
        
        SDL_FPoint pivot_point = {request.pivot_x * img_rect.w, request.pivot_y * img_rect.h};
        
        glm::ivec2 cam_dimension = {Camera::CANVAS_WIDTH, Camera::CANVAS_HEIGHT};
        
        img_rect.x = final_rendering_pos.x * pixels_per_meter + cam_dimension.x * 0.5f * (1.0f / Camera::zoom_factor) - pivot_point.x;
        img_rect.y = final_rendering_pos.y * pixels_per_meter + cam_dimension.y * 0.5f * (1.0f / Camera::zoom_factor) - pivot_point.y;
        
        SDL_SetTextureColorMod(img_ptr, request.r, request.g, request.b);
        SDL_SetTextureAlphaMod(img_ptr, request.a);
        
        Helper::SDL_RenderCopyEx(0, "dummy",Renderer::ptr, img_ptr, NULL, &img_rect, request.rotation_degrees, &pivot_point, static_cast<SDL_RendererFlip>(flip_mode));
        
//        Helper::SDL_RenderCopyEx(0, 0, );
        
        SDL_RenderSetScale(Renderer::ptr, Camera::zoom_factor, Camera::zoom_factor);
        
        SDL_SetTextureColorMod(img_ptr, 255, 255, 255);
        SDL_SetTextureAlphaMod(img_ptr, 255);
    }
    SDL_RenderSetScale(Renderer::ptr, 1.0f, 1.0f);
    img_requests.clear();
}

void ImageDB::render_clear_pix_requests() {
    SDL_SetRenderDrawBlendMode(Renderer::ptr, SDL_BLENDMODE_BLEND);
    for (auto & request : pix_requests) {
        SDL_SetRenderDrawColor(Renderer::ptr, request.r, request.g, request.b, request.a);
        SDL_RenderDrawPoint(Renderer::ptr, request.x, request.y);
    }
    SDL_SetRenderDrawBlendMode(Renderer::ptr, SDL_BLENDMODE_NONE);
    pix_requests.clear();
}

void ImageDB::clear_render_info() {
    ui_requests.clear();
    img_requests.clear();
    pix_requests.clear();
}

void ImageDB::create_default_particle_texture_with_name(const std::string & name) {
    if (name != "") {
        get_img(name);
        return;
    }
    
    SDL_Surface * surface = SDL_CreateRGBSurfaceWithFormat(0, 8, 8, 32, SDL_PIXELFORMAT_RGBA8888);
    
    Uint32 white_color = SDL_MapRGBA(surface->format, 255, 255, 255, 255);
    SDL_FillRect(surface, NULL, white_color);
    
    SDL_Texture * texture = SDL_CreateTextureFromSurface(Renderer::ptr, surface);
    
    SDL_FreeSurface(surface);
    img_map[name]  = texture;
}
