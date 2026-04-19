//
//  Actor.h
//  game_engine
//
//  Created by Yutong Zhou on 1/30/26.
//

#ifndef ACTOR_H
#define ACTOR_H

#include <string>
#include <vector>
#include "glm/glm.hpp"
#include "SDL2_image/SDL_image.h"
#include "SDL2_mixer/SDL_mixer.h"
#include "AudioHelper.h"
#include "AudioDB.h"
#include <rapidjson/document.h>
#include <optional>
#include "Helper.h"
#include <string>
#include <map>
#include <set>
#include <unordered_set>
#include "lua/lua.hpp"
#include "LuaBridge.h"
#include "ComponentDB.h"
#include "Collision.h"

struct Actor;



struct Actor
{
    inline static int add_comp_counter = 0;
    std::map<std::string, std::shared_ptr<luabridge::LuaRef>> components_to_add;
    std::set<std::string> components_to_remove;
    std::map<std::string, std::shared_ptr<luabridge::LuaRef>> components;
//    std::shared_ptr<luabridge::LuaRef> collision_responder;
    std::string actor_name;
    bool destroied = false;
    bool dont_destroy = false;
////    std::string view_image; // need to change it here
//    SDL_Texture * view_image = nullptr;
//    SDL_Texture * view_image_back = nullptr;
//    SDL_Texture * view_image_damage = nullptr;
//    SDL_Texture * view_image_attack = nullptr;
////    SDL_Texture * view_image_before_damage;
////    SDL_Texture * view_image_before_attack;
//    SDL_Texture * curr_texture = nullptr;
//    float curr_texture_image_width;
//    float curr_texture_image_height;
//    float view_image_width;
//    float view_image_height;
//    float view_image_back_width;
//    float view_image_back_height;
//    float view_image_attack_width;
//    float view_image_attack_height;
//    float view_image_damage_width;
//    float view_image_damage_height;
//    float view_image_max_width = 0.0f;
//    float view_image_max_height = 0.0f;
////    float view_image_before_damage_width;
////    float view_image_before_damage_height;
////    float view_image_before_attack_width;
////    float view_image_before_attack_height;
////    glm::vec2 transform_position_prev;
//    glm::vec2 transform_position;
//    glm::vec2 velocity;
//    float transform_rotation_degrees;
//    glm::vec2 dynamic_transform_scale;
//    glm::vec2 transform_scale;
//    glm::vec2 transform_pivot_offset;
//    bool blocking;
//    bool movement_bounce_enabled = false;
//    std::string nearby_dialogue;
//    std::string contact_dialogue;
    int unique_id;
//    std::optional<int> order;
//    std::optional<float> box_collider_width;
//    std::optional<float> box_collider_height;
//    std::vector<std::shared_ptr<Actor>> colliding_actors_this_frame;
//    
//    std::optional<float> box_trigger_width;
//    std::optional<float> box_trigger_height;
//    // in unit of pixel
//    float collider_top;
//    float collider_bottom;
//    float collider_left;
//    float collider_right;
//    
//    float trigger_top;
//    float trigger_bottom;
//    float trigger_left;
//    float trigger_right;
    
//    bool has_collision = false;
//    
//    int recent_attack_frame = -50;
//    int recent_damage_frame = -50;
//    
//    Mix_Chunk * damage_sfx_audio = nullptr;
//    Mix_Chunk * step_sfx_audio = nullptr;
//    bool nearby_dialogue_sfx_audio_is_played = false;
//    Mix_Chunk * nearby_dialogue_sfx_audio = nullptr;

//    Actor(std::string actor_name, char view, glm::ivec2 position, glm::ivec2 initial_velocity,
//        bool blocking, std::string nearby_dialogue, std::string contact_dialogue)
//        : actor_name(actor_name), view(view), position(position), velocity(initial_velocity), blocking(blocking), nearby_dialogue(nearby_dialogue), contact_dialogue(contact_dialogue), unique_id(id_counter++) {}
    
//    bool is_colliding() {
//        return box_collider_width != std::nullopt && box_collider_height != std::nullopt;
//    }
//    
//    bool is_trigger() {
//        return box_trigger_width != std::nullopt && box_trigger_height != std::nullopt;
//    }
    
    std::string GetName() {
        return actor_name;
    }
    
    int GetID() {
        return unique_id;
    }
    
    luabridge::LuaRef GetComponentByKey(const std::string & key) {
        auto it_comp_to_add = components_to_add.find(key);
        if (it_comp_to_add != components_to_add.end() && (*components_to_add[key])["enabled"] == true) {
            return *components_to_add[key];
        }
        
        /*auto it_comp = components.find(key)*/
        if (components.find(key) != components.end() && (*components[key])["enabled"] == true) {
            return *components[key];
        }
        return luabridge::LuaRef(ComponentDB::lua_state);
    }
    
    void report_error(const std::string & actor_name, const luabridge::LuaException & e) {
        std::string error_message = e.what();
        std::replace(error_message.begin(), error_message.end(), '\\', '/');
        std::cout << "\033[31m" << actor_name << " : " << error_message << "\033[0m" << std::endl;
    }
    
    void self_destroy() {
        destroied = true;
        for (auto it = components_to_add.begin(); it != components_to_add.end(); it++) {
            RemoveComponent(*it->second);
        }
        for (auto it = components.begin(); it != components.end(); it++) {
            RemoveComponent(*it->second);
        }
    }
    
    luabridge::LuaRef GetComponent(const std::string & type) {
        for (auto it = components.begin(); it != components.end(); it++) {
            
           
            if ((*(it->second))["type"] == type && (*(it->second))["enabled"] == true) {
                return *(it->second);
            }
        }
        return luabridge::LuaRef(ComponentDB::lua_state);
    }
    
    luabridge::LuaRef AddComponent(const std::string & type) {
        std::shared_ptr<luabridge::LuaRef> new_comp;
        if (type == "Rigidbody") {
            new_comp = ComponentDB::make_new_RigidBody();
        }
        else {
            new_comp = ComponentDB::make_new(type);
        }
        std::string comp_key = "r" + std::to_string(add_comp_counter++);
        (*new_comp)["key"] = comp_key;
        (*new_comp)["actor"] = this;
        components_to_add.insert({comp_key, new_comp});
        return *new_comp;
    }
    
    luabridge::LuaRef vec_to_lua_table(const std::vector<std::shared_ptr<luabridge::LuaRef>> & component_list) {
        luabridge::LuaRef componentTable = luabridge::newTable(ComponentDB::lua_state);
        
        if (component_list.empty()) return luabridge::LuaRef(ComponentDB::lua_state);
        
        for (int ii = 0; ii < component_list.size(); ii++) {
            componentTable[ii + 1] = *component_list[ii];
        }
        return componentTable;
    }
    
    void RemoveComponent(luabridge::LuaRef comp_ref) {
        comp_ref["enabled"] = false;
        components_to_remove.insert(comp_ref["key"].cast<std::string>());
    }
    
    void clear_components_to_remove() {
        for (const auto & key : components_to_remove) {
            std::shared_ptr<luabridge::LuaRef> comp = components[key];
            luabridge::LuaRef onDestroy = (*comp)["OnDestroy"];
            if (onDestroy.isFunction()) {
                try{
                    onDestroy(*comp);
                }
                catch (luabridge::LuaException e) {
                    report_error(actor_name, e);
                }
            }
            components.erase(key);
        }
        components_to_remove.clear();
    }
    
    luabridge::LuaRef GetComponents(const std::string & type) {
        std::vector<std::shared_ptr<luabridge::LuaRef>> component_list;
        for (auto it = components.begin(); it != components.end(); it++) {
            if ((*it->second)["type"] == type) component_list.push_back(it->second);
        }
        return vec_to_lua_table(component_list);
    }
    
//    void compute_collider(const glm::vec2 & collider_pos) {
//        if (is_colliding()) {
//            collider_top = collider_pos.y - glm::abs(transform_scale.y) * box_collider_height.value() / 2;
//            collider_bottom = collider_pos.y + glm::abs(transform_scale.y) * box_collider_height.value() / 2;
//            collider_left = collider_pos.x - glm::abs(transform_scale.x) * box_collider_width.value() / 2;
//            collider_right = collider_pos.x + glm::abs(transform_scale.x) * box_collider_width.value() / 2;
//        }
//    }
//    
//    void compute_trigger(const glm::vec2 & trigger_pos) {
//        if (is_trigger()) {
//            trigger_top = trigger_pos.y - glm::abs(transform_scale.y) * box_trigger_height.value() / 2;
//            trigger_bottom = trigger_pos.y + glm::abs(transform_scale.y) * box_trigger_height.value() / 2;
//            trigger_left = trigger_pos.x - glm::abs(transform_scale.x) * box_trigger_width.value() / 2;
//            trigger_right = trigger_pos.x + glm::abs(transform_scale.x) * box_trigger_width.value() / 2;
//        }
//    }
    
    
    
    void load_components(const rapidjson::Value & components_val) {
        for (const auto & member : components_val.GetObject()) {
            std::string component_key = member.name.GetString();
            
            std::shared_ptr<luabridge::LuaRef> component_ptr;
            
            // if the component is already loaded from template, then only need to override
            if (components.find(component_key) != components.end()) {
                component_ptr = components[component_key];
            }
            // else it's the first time load the component with the key
            else {
                const rapidjson::Value & component_val = member.value;
                if (!component_val.HasMember("type")) {
                    std::cout << "wrong actor json" << std::endl;
                }
                std::string component_filename = component_val["type"].GetString();
                if (component_filename == "Rigidbody") component_ptr = ComponentDB::make_new_RigidBody();
                else if (component_filename == "ParticleSystem") component_ptr = ComponentDB::make_new_ParticleSystem();
                else component_ptr = ComponentDB::make_new(component_filename);
                (*component_ptr)["key"] = component_key;
                components[component_key] = component_ptr;
            }
            
            // inject actor reference into components
            (*component_ptr)["actor"] = this;
            
//            std::string collision_responder_name = ;
//            if ((*component_ptr)["type"]  == std::string("CollisionResponder")) {
//                collision_responder = component_ptr;
//            }
            
            
            // overload components
            for (auto property_iter = member.value.MemberBegin(); property_iter != member.value.MemberEnd(); property_iter++) {
                std::string propertyName = property_iter->name.GetString();
                
                if (property_iter->value.IsString()) {
                    std::string value = property_iter->value.GetString();
                    (*component_ptr)[propertyName] = value;
                }
                else if (property_iter->value.IsInt()) {
                    int value = property_iter->value.GetInt();
                    (*component_ptr)[propertyName] = value;
                }
                else if (property_iter->value.IsFloat()) {
                    float value = property_iter->value.GetFloat();
                    (*component_ptr)[propertyName] = value;
                }
                else if (property_iter->value.IsBool()) {
                    bool value = property_iter->value.GetBool();
                    (*component_ptr)[propertyName] = value;
                }
            }
            
        }
    }
    
    void Start() {
        if (destroied) return;
        for (auto it = components.begin(); it != components.end(); it++) {
            std::shared_ptr<luabridge::LuaRef> comp = it->second;
            luabridge::LuaRef onStart = (*comp)["OnStart"];
            if (onStart.isFunction() && (*comp)["enabled"] == true) {
                try{
                    onStart(*comp);
                }
                catch (luabridge::LuaException e){
                    report_error(actor_name, e);
                }
                
            }
        }
    }
    
    void process_components_to_add() {
        if (destroied) return;
        for (auto it = components_to_add.begin(); it != components_to_add.end(); it++) {
            std::shared_ptr<luabridge::LuaRef> comp = it->second;
            luabridge::LuaRef onStart = (*comp)["OnStart"];
            if (onStart.isFunction() && (*comp)["enabled"] == true) {
                try{
                    onStart(*comp);
                }
                catch (luabridge::LuaException e){
                    report_error(actor_name, e);
                }
                
            }
        }
        // transfer processed comp_to_add to comp
        for (auto it = components_to_add.begin(); it != components_to_add.end(); it++) {
            components.insert({it->first, it->second});
        }
        components_to_add.clear();
    }
    
    void Update() {
        if (destroied) return;
        for (auto it = components.begin(); it != components.end(); it++) {
            std::shared_ptr<luabridge::LuaRef> comp = it->second;
            luabridge::LuaRef onUpdate = (*comp)["OnUpdate"];
            if (onUpdate.isFunction() && (*comp)["enabled"] == true) {
                try{
                    onUpdate(*comp);
                }
                catch (luabridge::LuaException e) {
                    report_error(actor_name, e);
                }
            }
        }
    }
    
    void LateUpdate() {
        if (destroied) return;
        for (auto it = components.begin(); it != components.end(); it++) {
            std::shared_ptr<luabridge::LuaRef> comp = it->second;
            luabridge::LuaRef onLateUpdate = (*comp)["OnLateUpdate"];
            if (onLateUpdate.isFunction() && (*comp)["enabled"] == true) {
                try{
                    onLateUpdate(*comp);
                }
                catch (luabridge::LuaException e) {
                    report_error(actor_name, e);
                }
            }
        }
    }
    
    void OnCollisionEnter(Collision & collision) {
        for (auto it : components) {
            std::shared_ptr<luabridge::LuaRef> curr_comp = it.second;
            luabridge::LuaRef onCollisionEnter = (*curr_comp)["OnCollisionEnter"];
            if (onCollisionEnter.isFunction() && (*curr_comp)["enabled"] == true) {
                try{
                    onCollisionEnter(*curr_comp, collision);
                }
                catch (luabridge::LuaException e) {
                    report_error(actor_name, e);
                }
            }
        }
        
    }
    
    void OnCollisionExit(Collision & collision) {
        for (auto it : components) {
            std::shared_ptr<luabridge::LuaRef> curr_comp = it.second;
            luabridge::LuaRef onCollisionExit = (*curr_comp)["OnCollisionExit"];
            if (onCollisionExit.isFunction() && (*curr_comp)["enabled"] == true) {
                try{
                    onCollisionExit(*curr_comp, collision);
                }
                catch (luabridge::LuaException e) {
                    report_error(actor_name, e);
                }
            }
        }
        
    }
    
    void OnTriggerEnter(Collision & collision) {
        for (auto it : components) {
            std::shared_ptr<luabridge::LuaRef> curr_comp = it.second;
            luabridge::LuaRef onTriggerEnter = (*curr_comp)["OnTriggerEnter"];
            if (onTriggerEnter.isFunction() && (*curr_comp)["enabled"] == true) {
                try{
                    onTriggerEnter(*curr_comp, collision);
                }
                catch (luabridge::LuaException e) {
                    report_error(actor_name, e);
                }
            }
        }
    }
    
    void OnTriggerExit(Collision & collision) {
        for (auto it : components) {
            std::shared_ptr<luabridge::LuaRef> curr_comp = it.second;
            luabridge::LuaRef onTriggerExit = (*curr_comp)["OnTriggerExit"];
            if (onTriggerExit.isFunction() && (*curr_comp)["enabled"] == true) {
                try{
                    onTriggerExit(*curr_comp, collision);
                }
                catch (luabridge::LuaException e) {
                    report_error(actor_name, e);
                }
            }
        }
    }
    
//    void customize(const rapidjson::Value & actor_val) {
//        if (actor_val.HasMember("name")) actor_name = actor_val["name"].GetString();
//        
//        
//        float x = transform_position.x, y = transform_position.y;
//        if (actor_val.HasMember("transform_position_x")) x = actor_val["transform_position_x"].GetFloat();
//        if (actor_val.HasMember("transform_position_y")) y = actor_val["transform_position_y"].GetFloat();
////        transform_position_prev= glm::vec2(x, y);
//        transform_position = glm::vec2(x, y);
//        
//        float vel_x = velocity.x, vel_y = velocity.y;
//        if (actor_val.HasMember("vel_x")) vel_x = actor_val["vel_x"].GetFloat();
//        if (actor_val.HasMember("vel_y")) vel_y = actor_val["vel_y"].GetFloat();
//        velocity = glm::vec2(vel_x, vel_y);
//        
//        if (actor_val.HasMember("transform_rotation_degrees")) transform_rotation_degrees = actor_val["transform_rotation_degrees"].GetFloat();
//        
//        float scale_x = transform_scale.x, scale_y = transform_scale.y;
//        if (actor_val.HasMember("transform_scale_x")) scale_x = actor_val["transform_scale_x"].GetFloat();
//        if (actor_val.HasMember("transform_scale_y")) scale_y = actor_val["transform_scale_y"].GetFloat();
//        transform_scale = glm::vec2(scale_x, scale_y);
//        dynamic_transform_scale = transform_scale;
//        
//        float pivot_offset_x = transform_pivot_offset.x, pivot_offset_y = transform_pivot_offset.y;
//        if (actor_val.HasMember("view_pivot_offset_x")) pivot_offset_x = actor_val["view_pivot_offset_x"].GetFloat();
//        if (actor_val.HasMember("view_pivot_offset_y")) pivot_offset_y = actor_val["view_pivot_offset_y"].GetFloat();
//        transform_pivot_offset = glm::vec2(pivot_offset_x, pivot_offset_y);
//        
////        if (actor_val.HasMember("blocking")) blocking = actor_val["blocking"].GetBool();
//        if (actor_val.HasMember("nearby_dialogue")) nearby_dialogue = actor_val["nearby_dialogue"].GetString();
//        if (actor_val.HasMember("contact_dialogue")) contact_dialogue = actor_val["contact_dialogue"].GetString();
//        
//        if (actor_val.HasMember("render_order")) order = actor_val["render_order"].GetInt();
//        
//        if (actor_val.HasMember("movement_bounce_enabled")) movement_bounce_enabled = actor_val["movement_bounce_enabled"].GetBool();
//        
//        if (actor_val.HasMember("box_collider_width")) box_collider_width = actor_val["box_collider_width"].GetFloat();
//        if (actor_val.HasMember("box_collider_height")) box_collider_height = actor_val["box_collider_height"].GetFloat();
//        compute_collider(transform_position);
//        
//        if (actor_val.HasMember("box_trigger_width")) box_trigger_width = actor_val["box_trigger_width"].GetFloat();
//        if (actor_val.HasMember("box_trigger_height")) box_trigger_height = actor_val["box_trigger_height"].GetFloat();
//        
////        if (actor_val.HasMember("damage_sfx")) {
////            std::string damage_sfx_name = actor_val["damage_sfx"].GetString();
////            damage_sfx_audio = audioDB->get_audio(damage_sfx_name);
////        }
////        
////        if (actor_val.HasMember("step_sfx")) {
////            std::string step_sfx_name = actor_val["step_sfx"].GetString();
////            step_sfx_audio = audioDB->get_audio(step_sfx_name);
////        }
////        
////        if (actor_val.HasMember("nearby_dialogue_sfx")) {
////            std::string nearby_dialogue_sfx_name = actor_val["nearby_dialogue_sfx"].GetString();
////            nearby_dialogue_sfx_audio = audioDB->get_audio(nearby_dialogue_sfx_name);
////        }
//        
//        
//        
//    }
    
//    bool is_attack() {
//        return Helper::GetFrameNumber() - recent_attack_frame < 30;
//    }
//    
//    bool is_damage() {
//        return Helper::GetFrameNumber() - recent_damage_frame < 30;
//    }
//    
//    void attack() {
//        recent_attack_frame = Helper::GetFrameNumber();
//    }
//    
//   
//    void take_damage() {
//        recent_damage_frame = Helper::GetFrameNumber();
//    }
    
//    void get_current_texture(SDL_Texture ** texture_ptr, float * texture_width, float * texture_height) {
//        update_texture_image();
//        if (view_image_attack != nullptr && is_attack()) {
//            *texture_ptr = view_image_attack;
//            *texture_width = view_image_attack_width;
//            *texture_height = view_image_attack_height;
//            return;
//        }
//        if (view_image_damage != nullptr && is_damage()) {
//            *texture_ptr = view_image_damage;
//            *texture_width = view_image_damage_width;
//            *texture_height = view_image_damage_height;
//            return;
//        }
//        *texture_ptr = curr_texture;
//        *texture_width = curr_texture_image_width;
//        *texture_height = curr_texture_image_height;
//    }
//    
//    void play_nearby_dialogue_sfx() {
//        if (nearby_dialogue_sfx_audio != nullptr && !nearby_dialogue_sfx_audio_is_played) {
//            nearby_dialogue_sfx_audio_is_played = true;
//            AudioHelper::Mix_PlayChannel((Helper::GetFrameNumber()) % 48 + 2, nearby_dialogue_sfx_audio, 0);
//        }
//    }

//    Actor()
//    : actor_name(""), view_image(nullptr), transform_position(glm::vec2(0, 0)),  velocity(glm::vec2(0, 0)), transform_scale(glm::vec2(1.0f, 1.0f)), transform_rotation_degrees(0.0f), transform_pivot_offset(glm::vec2(0.0f, 0.0f)), nearby_dialogue(""), contact_dialogue(""), unique_id(id_counter++), order(std::nullopt) {}
    
    Actor()
    : actor_name(""), unique_id(id_counter++) {}
    
    Actor(const Actor & other) {
        destroied = other.destroied;
        actor_name = other.actor_name;
        dont_destroy = other.dont_destroy;
//        view_image = other.view_image;
//        view_image_back = other.view_image_back;
//        view_image_damage = other.view_image_damage;
//        view_image_attack = other.view_image_attack;
//        curr_texture = other.curr_texture;
//        curr_texture_image_width = other.curr_texture_image_width;
//        curr_texture_image_height = other.curr_texture_image_height;
//        view_image_width = other.view_image_width;
//        view_image_height = other.view_image_height;
//        view_image_back_width = other.view_image_back_width;
//        view_image_back_height = other.view_image_back_height;
//        view_image_attack_width = other.view_image_attack_width;
//        view_image_attack_height = other.view_image_attack_height;
//        view_image_damage_width = other.view_image_damage_width;
//        view_image_damage_height = other.view_image_damage_height;
//        view_image_max_width = other.view_image_max_width;
//        view_image_max_height = other.view_image_max_height;
//        transform_position = other.transform_position;
////        transform_position_prev = other.transform_position_prev;
//        velocity = other.velocity;
//        transform_rotation_degrees = other.transform_rotation_degrees;
//        dynamic_transform_scale = other.dynamic_transform_scale;
//        transform_scale = other.transform_scale;
//        transform_pivot_offset = other.transform_pivot_offset;
//        movement_bounce_enabled = other.movement_bounce_enabled;
////        blocking = other.blocking;
//        nearby_dialogue = other.nearby_dialogue;
//        contact_dialogue = other.contact_dialogue;
//        order = other.order;
        unique_id = id_counter++;
//        box_collider_width = other.box_collider_width;
//        box_collider_height = other.box_collider_height;
//        colliding_actors_this_frame = other.colliding_actors_this_frame;
//        box_trigger_width = other.box_trigger_width;
//        box_trigger_height = other.box_trigger_height;
//        collider_top = other.collider_top;
//        collider_bottom = other.collider_bottom;
//        collider_left = other.collider_left;
//        collider_right = other.collider_right;
//        trigger_top = other.trigger_top;
//        trigger_bottom = other.trigger_bottom;
//        trigger_left = other.trigger_left;
//        trigger_right = other.trigger_right;
//        recent_attack_frame = other.recent_attack_frame;
//        recent_damage_frame = other.recent_damage_frame;
//        damage_sfx_audio = other.damage_sfx_audio;
//        step_sfx_audio = other.step_sfx_audio;
//        nearby_dialogue_sfx_audio = other.nearby_dialogue_sfx_audio;
        copy_components(other);
        
    }
    
    void copy_components(const Actor & other) {
        copy_components_helper(other.components, components);
//        for (auto it = components.begin(); it != components.end(); it++) {
//            (*it->second)["actor"] = this;
//        }
    }
    
    void copy_components_helper(const std::map<std::string, std::shared_ptr<luabridge::LuaRef>> & src, std::map<std::string, std::shared_ptr<luabridge::LuaRef>> & dest) {
        for (auto it = src.begin(); it != src.end(); it++) {
            std::string comp_name = it->first;
            std::shared_ptr<luabridge::LuaRef> parent_table = it->second;
            std::shared_ptr<luabridge::LuaRef> instance_table;
            if ((*parent_table)["type"] == std::string("Rigidbody")) {
                RigidBody * rigidbody_ptr_other = (*parent_table).cast<RigidBody *>();
                RigidBody * rigidbody_ptr_new = new RigidBody(*rigidbody_ptr_other);
                instance_table = std::make_shared<luabridge::LuaRef>(ComponentDB::lua_state, rigidbody_ptr_new);
            }
            else if ((*parent_table)["type"] == std::string("ParticleSystem")) {
                ParticleSystem * particlesystem_ptr_other = (*parent_table).cast<ParticleSystem *>();
                ParticleSystem * particlesystem_ptr_new = new ParticleSystem(*particlesystem_ptr_other);
                instance_table = std::make_shared<luabridge::LuaRef>(ComponentDB::lua_state, particlesystem_ptr_new);
            }
            else {
                instance_table = std::make_shared<luabridge::LuaRef>(luabridge::newTable(ComponentDB::lua_state));
                ComponentDB::establish_inheritance(instance_table, parent_table);
            }
            
            (*instance_table)["actor"] = this;
            
//            if ((*instance_table)["type"] == std::string("CollisionResponder")) collision_responder = instance_table;
            
            dest.insert({comp_name, instance_table});
        }
    }
    
//    void update_texture_image() {
//        assert(view_image != nullptr);
////        glm::vec2 diff = transform_position - transform_position_prev;
//        if (velocity.x < 0) dynamic_transform_scale.x = -glm::abs(transform_scale.x);
//        if (velocity.x > 0) dynamic_transform_scale.x = glm::abs(transform_scale.x);
//        if (view_image_back != nullptr) {
//            if (velocity.y < 0) {
//                curr_texture = view_image_back;
//                curr_texture_image_width = view_image_back_width;
//                curr_texture_image_height = view_image_back_height;
//            }
//            if (velocity.y > 0) {
//                curr_texture = view_image;
//                curr_texture_image_width = view_image_width;
//                curr_texture_image_height = view_image_height;
//            }
//        }
////        if (view_image_damage != nullptr) {
////            int curr_frame = Helper::GetFrameNumber();
////            if (curr_frame - recent_damage_frame < 30) {
////                curr_texture = view_image_damage;
////                curr_texture_image_width = view_image_damage_width;
////                curr_texture_image_height = view_image_damage_height;
////            }
////            else if (velocity == glm::vec2(0.0f, 0.0f)) {
////                curr_texture = view_image_before_damage;
////                curr_texture_image_width = view_image_before_damage_width;
////                curr_texture_image_height = view_image_before_damage_height;
////            }
////        }
////        if (view_image_attack != nullptr) {
////            int curr_frame = Helper::GetFrameNumber();
////            if (curr_frame - recent_attack_frame < 30) {
////                curr_texture = view_image_attack;
////                curr_texture_image_width = view_image_attack_width;
////                curr_texture_image_height = view_image_attack_height;
////            }
////            else if (velocity == glm::vec2(0.0f, 0.0f)) {
////                curr_texture = view_image_before_attack;
////                curr_texture_image_width = view_image_before_attack_width;
////                curr_texture_image_height = view_image_before_attack_height;
////            }
////        }
//    }
    
    Actor & operator=(const Actor & other) {
        if (this == &other) return *this;
        destroied = other.destroied;
        dont_destroy = other.dont_destroy;
        actor_name = other.actor_name;
//        view_image = other.view_image;
//        view_image_back = other.view_image_back;
//        view_image_damage = other.view_image_damage;
//        view_image_attack = other.view_image_attack;
//        curr_texture = other.curr_texture;
//        curr_texture_image_width = other.curr_texture_image_width;
//        curr_texture_image_height = other.curr_texture_image_height;
//        view_image_width = other.view_image_width;
//        view_image_height = other.view_image_height;
//        view_image_back_width = other.view_image_back_width;
//        view_image_back_height = other.view_image_back_height;
//        view_image_attack_width = other.view_image_attack_width;
//        view_image_attack_height = other.view_image_attack_height;
//        view_image_damage_width = other.view_image_damage_width;
//        view_image_damage_height = other.view_image_damage_height;
//        view_image_max_width = other.view_image_max_width;
//        view_image_max_height = other.view_image_max_height;
//        transform_position = other.transform_position;
////        transform_position_prev = other.transform_position_prev;
//        velocity = other.velocity;
//        transform_rotation_degrees = other.transform_rotation_degrees;
//        dynamic_transform_scale = other.dynamic_transform_scale;
//        transform_scale = other.transform_scale;
//        transform_pivot_offset = other.transform_pivot_offset;
//        movement_bounce_enabled = other.movement_bounce_enabled;
////        blocking = other.blocking;
//        nearby_dialogue = other.nearby_dialogue;
//        contact_dialogue = other.contact_dialogue;
//        order = other.order;
        unique_id = id_counter++;
//        box_collider_width = other.box_collider_width;
//        box_collider_height = other.box_collider_height;
//        colliding_actors_this_frame = other.colliding_actors_this_frame;
//        box_trigger_width = other.box_trigger_width;
//        box_trigger_height = other.box_trigger_height;
//        collider_top = other.collider_top;
//        collider_bottom = other.collider_bottom;
//        collider_left = other.collider_left;
//        collider_right = other.collider_right;
//        trigger_top = other.trigger_top;
//        trigger_bottom = other.trigger_bottom;
//        trigger_left = other.trigger_left;
//        trigger_right = other.trigger_right;
//        recent_attack_frame = other.recent_attack_frame;
//        recent_damage_frame = other.recent_damage_frame;
//        damage_sfx_audio = other.damage_sfx_audio;
//        step_sfx_audio = other.step_sfx_audio;
//        nearby_dialogue_sfx_audio = other.nearby_dialogue_sfx_audio;
        copy_components(other);
        return *this;
    }
    
    ~Actor() = default;
    
    inline static int id_counter = 0;
};

#endif
