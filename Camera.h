//
//  Camera.h
//  game_engine
//
//  Created by Yutong Zhou on 1/23/26.
//

#ifndef CAMERA_H
#define CAMERA_H

#include "glm/glm.hpp"
//#include "MapHelper.h"
#include "Parser.h"
#include "Actor.h"
#include "Renderer.h"
//#include "ImageDB.h"
#include "TextDB.h"
#include "SDL2/SDL.h"
#include "Scene.h"
#include <iostream>
#include <vector>
#include <memory>
#include <cmath>

struct Camera {
    inline static glm::vec2 center_pos;
    glm::vec2 offset;
//    glm::ivec2 top_left_corner_pos;
//    Parser parser;
//    std::shared_ptr<Renderer> renderer;
    std::shared_ptr<Scene> curr_scene;
//    std::shared_ptr<ImageDB> imageDB;
//    std::shared_ptr<TextDB> textDB;
    std::string game_title;
    inline static int CANVAS_WIDTH = 360;
    inline static int CANVAS_HEIGHT = 640;
    int clear_color_r;
    int clear_color_g;
    int clear_color_b;
    
    glm::vec2 cam_top_left_offset;
    inline static float zoom_factor = 1.0f;
    float cam_ease_factor = 1.0f;
    bool x_scale_actor_flipping_on_movement = false;
    
//    std::vector<std::vector<char>> canvas;
    Camera() = default;
    Camera(const std::string & game_title, std::shared_ptr<Scene> curr_scene_in);
    Camera(const std::string & game_title);
//    void set_imageDB(std::shared_ptr<ImageDB> imageDB_in);
//    void set_textDB(std::shared_ptr<TextDB> textDB_in);
    void set_offset(int offset_x, int offset_y);
    uint64_t convert(const glm::ivec2 & pos);
    void config();
//    void set_center_pos();
//    SDL_FRect get_actor_rect(std::shared_ptr<Actor> actor_ptr, float curr_texture_width, float curr_texture_height);
//    char get_pixel(const glm::ivec2 & pos_in);
//    void render_health();
//    void render();
//    void set_curr_scene(std::shared_ptr<Scene> curr_scene_in);
//    void compute_cam_coordinate(glm::ivec2 & cam_start_coordinate, glm::ivec2 & cam_end_coordinate);
    static bool out_of_scope(const SDL_FRect & destrect);
    static void DrawText(const std::string & str_content, float x, float y, const std::string & font_name, float font_size, float r, float g, float b, float a);
    static void render_text(const TextRequest & r);
    static void render_clear_txt_requests();
    
    static void SetPosition(float x, float y);
    static float GetPositionX();
    static float GetPositionY();
    static void SetZoom(float zoom_factor_in);
    static float GetZoom();
//    void draw_actor(const Actor & actor);
//    void render_actors();
//    void render_player();
    void display();
    glm::vec2 to_cam_coordinate(glm::vec2 world_coordinate);
    
//    void draw_collision_region();
    static void render_surface(SDL_Surface * surface, int x, int y);
//    void render_text(const std::string & text, int ii, int num_dialogues);
//    void render_dialogue(std::vector<std::shared_ptr<Actor>> & dialogue_list);
    
};
#endif
