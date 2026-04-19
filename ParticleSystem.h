//
//  ParticleSystem.h
//  game_engine
//
//  Created by Yutong Zhou on 3/27/26.
//

#ifndef PARTICLESYS_H
#define PARTICLESYS_H

#include "lua/lua.hpp"
#include "LuaBridge.h"
#include "glm/glm.hpp"
#include "Helper.h"
#include <set>
#include <optional>
#include <algorithm>

class Actor;

struct Particle{
    std::deque<glm::vec2> pos;
    std::deque<float> rotation_degrees;
    std::deque<float> initial_scale;
    std::deque<float> scale;
//    std::deque<float> initial_r;
    std::deque<float> r;
//    std::deque<float> initial_g;
    std::deque<float> g;
//    std::deque<float> initial_b;
    std::deque<float> b;
//    std::deque<float> initial_a;
    std::deque<float> a;
    std::deque<glm::vec2> velocity;
    std::deque<float> rotation_speed;
    std::deque<bool> is_active;
    std::deque<int> start_frame;
//    int sorting_order = 9999;
    
    Particle() {};
};

struct ParticleSystem {
    Particle particle;
    std::string type = "ParticleSystem";
    std::string key;
    Actor * actor;
    bool enabled = true;
    
    float emit_angle_min = 0.0f;
    float emit_angle_max = 360.0f;
    float emit_radius_min = 0.0f;
    float emit_radius_max = 0.5f;
    float start_scale_min = 1.0f;
    float start_scale_max = 1.0f;
    float rotation_min = 0.0f;
    float rotation_max = 0.0f;
    float start_speed_min = 0.0f;
    float start_speed_max = 0.0f;
    float rotation_speed_min = 0.0f;
    float rotation_speed_max = 0.0f;
    float gravity_scale_x = 0.0f;
    float gravity_scale_y = 0.0f;
    float drag_factor = 1.0f;
    float angular_drag_factor = 1.0f;
    float end_scale = -1.0f;
    int end_color_r = -1;
    int end_color_g = -1;
    int end_color_b = -1;
    int end_color_a = -1;
    Uint8 start_color_r = 255;
    Uint8 start_color_g = 255;
    Uint8 start_color_b = 255;
    Uint8 start_color_a = 255;
    int sorting_order = 9999;
    
    int local_frame_number = 0;
    int frames_between_bursts = 1;
//    int num_bursts = 0;
    int burst_quantity = 1;
    int duration_frames = 300;
    
    float x = 0.0f;
    float y = 0.0f;
    
    bool emission_allowed = true;
    
    std::string image = "";
//    SDL_Texture * particle_texture = nullptr;
    
    RandomEngine emit_angle_distribution;
    RandomEngine emit_radius_distribution;
    RandomEngine rotation_distribution;
    RandomEngine scale_distribution;
    RandomEngine speed_distribution;
    RandomEngine rotation_speed_distribution;
    
//    std::vector<Particle> particle_list;
    std::set<int> free_list;
    
//    ParticleSystem();
    void check_active();
    void generate_burst();
    void update_particles();
    void render_particles();
    
    void OnStart();
    void OnUpdate();
    void OnLateUpdate();
    void OnDestroy();
    
    void Burst();
    void Stop();
    void Play();
    
};

#endif
