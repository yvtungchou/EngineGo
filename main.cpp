//
//  main.cpp
//  game_engine
//
//  Created by Yutong Zhou on 1/23/26.
//
#include <iostream>
#include <string>
#include "glm/glm.hpp"
#include "Player.h"
#include "glm/gtx/string_cast.hpp"
#include "MapHelper.h"
#include "Game.h"
#include "Renderer.h"
#include "test.h"
#include "SDL2/SDL.h"
#include "Region.h"
#include "ComponentDB.h"
#include "box2d/box2d.h"
#include "RigidBody.h"
#include "b2ContactListener_beta.h"
#include "RayCast.h"

#include "lua/lua.hpp"
#include "LuaBridge.h"
#include "Event.h"

#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"

#include "GUI.h"

int main(int argc, char* argv[]) {
    Game game;
    game.run();
    
//    ImGui::CreateContext();
    
//    std::shared_ptr<luabridge::LuaRef> rigid_body_instance = ComponentDB::make_new_RigidBody();
//    std::cout << (*rigid_body_instance)["x"] << std::endl;
//    (*rigid_body_instance)["actor"] = new Actor();
//    luabridge::LuaRef actor_ref = (*rigid_body_instance)["actor"];
//    Actor * actor_ptr = static_cast<Actor *>(actor_ref);
//    actor_ptr->actor_name = "Yutong Zhou";
//    std::cout << actor_ptr->actor_name << std::endl;
//    
//    luabridge::LuaRef getpos = (*rigid_body_instance)["GetPosition"];
//    getpos(*rigid_body_instance);
    
//    b2Vec2 a = b2Vec2(1.0f, 2.0f);
    
//    std::cout << "hello world" << std::endl;
//    lua_State * lua_state = luaL_newstate();
//    luaL_openlibs(lua_state);
//    
//    luaL_dostring(lua_state, "print('hello from lua!')");
    
//    ComponentDB::initialize();
//    std::shared_ptr<luabridge::LuaRef> outputMessage = ComponentDB::get_component("OutputMessage");
//    
//    
//    std::shared_ptr<luabridge::LuaRef> outputMessage_new = ComponentDB::make_new("OutputMessage");
//    std::string override_string = "what about now?";
//    (*outputMessage_new)["message"] = override_string;
//    (*outputMessage_new)["OnStart"](*outputMessage_new);
//    (*outputMessage)["OnStart"](*outputMessage);
    return 0;
}
