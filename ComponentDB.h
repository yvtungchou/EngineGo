//
//  ComponentDB.h
//  game_engine
//
//  Created by Yutong Zhou on 3/2/26.
//

#ifndef COMPONENTDB
#define COMPONENTDB

#include <unordered_map>
#include "lua/lua.hpp"
#include "LuaBridge.h"
#include "Parser.h"
#include <memory>
#include "RigidBody.h"
#include "ParticleSystem.h"

struct ComponentDB{
    inline static std::unordered_map<std::string, std::shared_ptr<luabridge::LuaRef>> map;
    inline static lua_State * lua_state;
//    inline static Parser parser;
    
    static void initialize();
    static void initialize_debug();
    static std::shared_ptr<luabridge::LuaRef> load_component(const std::string & type);
    static std::shared_ptr<luabridge::LuaRef> get_component(const std::string & type);
    static void CppLog(const std::string & message);
    
    static std::shared_ptr<luabridge::LuaRef> make_new(const std::string & type);
    
    static std::shared_ptr<luabridge::LuaRef> make_new_RigidBody();
    
    static std::shared_ptr<luabridge::LuaRef> make_new_ParticleSystem();
    
    static void establish_inheritance(std::shared_ptr<luabridge::LuaRef> instance_table, std::shared_ptr<luabridge::LuaRef> parent_table);
    
//    static void copy_components(const std::map<std::string, std::shared_ptr<luabridge::LuaRef>> & src, std::map<std::string, std::shared_ptr<luabridge::LuaRef>> & dest);
};

# endif
