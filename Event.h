//
//  Event.h
//  game_engine
//
//  Created by Yutong Zhou on 3/22/26.
//

#ifndef EVENT_H
#define EVENT_H
#include <string>
#include "lua/lua.hpp"
#include "LuaBridge.h"
#include <map>
#include "ComponentDB.h"

struct Subscription {
    std::string event_type;
    int sub_id;
    luabridge::LuaRef component = luabridge::LuaRef(ComponentDB::lua_state);
    luabridge::LuaRef function = luabridge::LuaRef(ComponentDB::lua_state);
    Subscription() {}
    Subscription(const std::string & event_type_in, int sub_id_in) : event_type(event_type_in), sub_id(sub_id_in) {}
    Subscription(const std::string & event_type_in, int sub_id_in, luabridge::LuaRef component_in, luabridge::LuaRef function_in) : event_type(event_type_in), sub_id(sub_id_in), component(component_in), function(function_in) {}
};

struct Event {
    static inline int sub_id = 0;
    
    static inline std::vector<Subscription> subscription_to_remove;
    static inline std::vector<Subscription> subscription_to_insert;
    static inline std::map<std::string, std::map<int, std::pair<luabridge::LuaRef, luabridge::LuaRef>>> memo;
    
    static void Publish(const std::string & event_type, luabridge::LuaRef event_object);
    static void Subscribe(const std::string & event_type, luabridge::LuaRef component, luabridge::LuaRef function);
    static void Unsubscribe(const std::string & event_type, luabridge::LuaRef component, luabridge::LuaRef function);
    
    static void process_subscription();
    static void process_unsubscription();
    
};

#endif
