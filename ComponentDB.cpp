//
//  ComponentDB.cpp
//  game_engine
//
//  Created by Yutong Zhou on 3/2/26.
//
#include "ComponentDB.h"

void ComponentDB::initialize() {
    lua_state = luaL_newstate();
    luaL_openlibs(lua_state);
}

void ComponentDB::CppLog(const std::string & message) {
    std::cout << message << std::endl;
}

void ComponentDB::initialize_debug()  {
    luabridge::getGlobalNamespace(lua_state)
    .beginNamespace("Debug")
    .addFunction("Log", ComponentDB::CppLog)
    .endNamespace();
}


std::shared_ptr<luabridge::LuaRef> ComponentDB::load_component(const std::string & type) {
    std::string file_path = "resources/component_types/" + type + ".lua";
    if (!Parser::check_file(file_path)) {
        std::cout << "error: failed to locate component " << type;
//        assert(false);
        exit(0);
    }
    if (luaL_dofile(lua_state, file_path.c_str()) != LUA_OK) {
        std::cout << "problem with lua file " << type;
        exit(0);
    }
    
    std::shared_ptr<luabridge::LuaRef> comp_ptr = std::make_shared<luabridge::LuaRef>(luabridge::getGlobal(lua_state, type.c_str()));
     
    // inject enable property into the component
    (*comp_ptr)["enabled"] = true;
    (*comp_ptr)["type"] = type;
    
    return map[type] = comp_ptr;
    
}

std::shared_ptr<luabridge::LuaRef> ComponentDB::get_component(const std::string & type) {
    if (map.find(type) != map.end()) return map[type];
    return load_component(type);
}

std::shared_ptr<luabridge::LuaRef> ComponentDB::make_new(const std::string & type) {
    if (map.find(type) == map.end()) {
        get_component(type);
    }
    std::shared_ptr<luabridge::LuaRef> parent_table = map[type];
    std::shared_ptr<luabridge::LuaRef> instance_table = std::make_shared<luabridge::LuaRef>(luabridge::newTable(lua_state));
    establish_inheritance(instance_table, parent_table);
    return instance_table;
}

std::shared_ptr<luabridge::LuaRef> ComponentDB::make_new_RigidBody() {
    RigidBody * rigid_body_ptr = new RigidBody();
    std::shared_ptr<luabridge::LuaRef> instance_table = std::make_shared<luabridge::LuaRef>(ComponentDB::lua_state, rigid_body_ptr);
    return instance_table;
}

std::shared_ptr<luabridge::LuaRef> ComponentDB::make_new_ParticleSystem() {
    ParticleSystem * particle_system_ptr = new ParticleSystem();
    std::shared_ptr<luabridge::LuaRef> instance_table = std::make_shared<luabridge::LuaRef>(ComponentDB::lua_state, particle_system_ptr);
    return instance_table;
}

void ComponentDB::establish_inheritance(std::shared_ptr<luabridge::LuaRef> instance_table, std::shared_ptr<luabridge::LuaRef> parent_table) {
    luabridge::LuaRef new_metatable = luabridge::newTable(lua_state);
    new_metatable["__index"] = *parent_table;
    
    instance_table->push(lua_state);
    new_metatable.push(lua_state);
    lua_setmetatable(lua_state, -2);
    lua_pop(lua_state, 1);
}

//void ComponentDB::copy_components(const std::map<std::string, std::shared_ptr<luabridge::LuaRef>> & src, std::map<std::string, std::shared_ptr<luabridge::LuaRef>> & dest) {
//    for (auto it = src.begin(); it != src.end(); it++) {
//        std::string comp_name = it->first;
//        std::shared_ptr<luabridge::LuaRef> parent_table = it->second;
//        std::shared_ptr<luabridge::LuaRef> instance_table;
//        if ((*parent_table)["type"] == std::string("Rigidbody")) {
//            RigidBody * rigidbody_ptr_other = (*parent_table).cast<RigidBody *>();
//            RigidBody * rigidbody_ptr_new = new RigidBody(*rigidbody_ptr_other);
//            instance_table = std::make_shared<luabridge::LuaRef>(ComponentDB::lua_state, rigidbody_ptr_new);
//        }
//        else {
//            
//            instance_table = std::make_shared<luabridge::LuaRef>(luabridge::newTable(lua_state));
//            establish_inheritance(instance_table, parent_table);
//        }
//        
//        dest.insert({comp_name, instance_table});
//    }
//}
