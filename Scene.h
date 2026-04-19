//
//  Scene.h
//  game_engine
//
//  Created by Yutong Zhou on 1/30/26.
//
#ifndef SCENE_H
#define SCENE_H

#include "Actor.h"
#include "Player.h"
#include "Parser.h"
#include <vector>
#include <unordered_set>
#include <glm/glm.hpp>
#include <glm/gtx/hash.hpp>
//#include <sstream>
#include <string>
#include "Renderer.h"
#include "Input.h"
#include <iostream>
#include "Region.h"
#include "Event.h"

enum class GameEnd {
    QUIT,
    BADEND,
    GOODEND
};

struct Scene {
    std::string scene_name;
    std::vector<std::shared_ptr<Actor>> actors;
//    std::vector<std::shared_ptr<Actor>> moving_actors;
//    std::unordered_set<std::shared_ptr<Actor>> used_score_up;
    
    std::vector<std::shared_ptr<Actor>> actors_to_add;
    std::vector<std::shared_ptr<Actor>> actors_to_add_processing;
    std::vector<Actor *> actors_to_remove;
//    std::dialogue;
//    Region collision_region;
//    Region trigger_region;
//    Region view_image_region;
//    
//    struct {
//        bool operator()(std::shared_ptr<Actor> a, std::shared_ptr<Actor> b) {
//            float val_a = a->order.has_value() ? a->order.value() : a->transform_position.y;
//            float val_b = b->order.has_value() ? b->order.value() : b->transform_position.y;
//            if (val_a < val_b) return true;
//            else if (val_a == val_b) return a->unique_id < b->unique_id;
//            else return false;
//        }
//    }ActorPtrLess;
    
    struct {
        bool operator()(std::shared_ptr<Actor> a, std::shared_ptr<Actor> b) {
            return a->unique_id < b->unique_id;
        }
    }ActorIdLess;
    
//    std::shared_ptr<Player> player_ptr;
//    Parser parser;
    Input inputHelper;
//    std::vector<std::shared_ptr<Actor>> dialogue_list;
    Scene();
    uint64_t convert(const glm::ivec2 & pos);
//    std::shared_ptr<Renderer> renderer;
//    void set_renderer(std::shared_ptr<Renderer> renderer_in);
//    bool in_collision(std::shared_ptr<Actor> a1, const glm::vec2 & a1_pos, std::shared_ptr<Actor> a2, const glm::vec2 & a2_pos);
//    bool in_trigger(std::shared_ptr<Actor> a1, std::shared_ptr<Actor> a2);
    void update_actors();
    void clear_actors_to_remove();
//    void update_player();
//    void update_dialogue(bool & runnning, GameEnd & ending, bool & is_load_scene, std::string & scene_filename);
//    void dialogue_command(std::shared_ptr<Actor> actor_ptr, const std::string & dialogue_in, bool & running, GameEnd & ending, bool & is_load_scene, std::string & scene_filename);
    
    void insert_dont_detory_actors(const std::vector<std::shared_ptr<Actor>> & prev_actors);
    
    void self_destroy();
};

#endif
