//
//  Game.h
//  game_engine
//
//  Created by Yutong Zhou on 1/23/26.
//

#ifndef GAME_H
#define GAME_H

#include <glm/glm.hpp>
#include <glm/gtx/hash.hpp>
#include <rapidjson/rapidjson.h>
#include "Player.h"
#include "Helper.h"
//#include "MapHelper.h"
#include "Camera.h"
#include "Parser.h"
#include "SceneDB.h"
#include "TemplateDB.h"
#include <string>
#include <sstream>
#include <iostream>
#include <unordered_set>
#include "ImageDB.h"
#include "TextDB.h"
#include "AudioDB.h"
#include "Input.h"
#include <algorithm>
#include "Application.h"
#include "box2d/box2d.h"
#include "Collision.h"
#include "RayCast.h"
#include "Event.h"
#include "ParticleSystem.h"

#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"

#include "GUI.h"
//
//enum class GameEnd {
//    QUIT,
//    BADEND,
//    GOODEND
//};

struct Game {
//    std::shared_ptr<Player> player_ptr;
    Camera camera;
//    Parser parser;
    inline static SceneDB sceneDB;
    Input inputHelper;
    std::string game_title;
    inline static std::string load_scene_name;
    inline static bool is_load_scene = false;
//    std::string user_input; // should replace this with SDL::event
//    std::string game_start_message;
//    std::string game_over_bad_message;
//    std::string game_over_good_message;
//    SDL_Texture * game_over_good_image;
//    SDL_Texture * game_over_bad_image;
    
//    std::shared_ptr<ImageDB> imageDB;
//    std::shared_ptr<TextDB> textDB;
    inline static std::shared_ptr<Scene> curr_scene;
    
    
//    std::shared_ptr<AudioDB> audioDB;
    bool running;
//    GameEnd ending;
    Game();
    void initialize_class();
    void config();
//    void intro();
    void input();
    void process();
    void render();
    void conclude();
    void run();
    
    static inline const float TIME_STEP = 1.0f / 60.0f;
    static inline const int VELOCITY_ITERATIONS = 8;
    static inline const int POSITION_ITERATIONS = 3;
    
    static void physics_step();
    
    static void Load(const std::string & scene_name);
    static std::string GetCurrent();
    static void DontDestroy(Actor * actor);
    
    
    static luabridge::LuaRef Find(const std::string & name);
    static luabridge::LuaRef vec_to_luaTable(const std::vector<std::shared_ptr<Actor>> & actor_list);
    static luabridge::LuaRef FindAll(const std::string & name);
    static luabridge::LuaRef Instantiate(const std::string & actor_template_name);
    static void Destroy(luabridge::LuaRef actor);
    
 
//    bool in_collision(const glm::ivec2 & pos_in); // moved to Scene class
//    void initialize_tracker(); // moved to SceneDB class
//    void update_tracker(Actor * actor_ptr, const glm::ivec2 & old_pos, const glm::ivec2 & curr_pos); // this should now be moved to scene class
//    void remove_old_pos(Actor * actor_ptr, const glm::ivec2 & old_pos); // this should be now moved to scene class
//    void update_new_pos(Actor * actor_ptr, const glm::ivec2 & curr_pos); // this should be now moved to scene class
//    void update_actors(); // moved to Scene class
//    void update_player(); // moved to Scene class
//    void dialogue_command(Actor * actor_ptr, const std::string dialogue_in); // moved to scene class
//    void print_dialogue(); // moved to scene class
//    void update_dialogue(); // moved to scene class
//    bool is_contact(const glm::ivec2 & pos_in); // moved to scene
//    bool is_in_cell(const glm::ivec2 & pos_in); // moved to scene
    
};
#endif
