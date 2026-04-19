//
//  b2ContactListener_beta.h
//  game_engine
//
//  Created by Yutong Zhou on 3/21/26.
//

#ifndef B2CONTACTLISTENERBETA
#define B2CONTACTLISTENERBETA

#include "box2d/box2d.h"
//#include "Actor.h"
#include <string>
#include <iostream>
#include "Collision.h"
#include "lua/lua.hpp"
#include "LuaBridge.h"

struct Actor;

class b2ContactListenerBeta : public b2ContactListener {
    void BeginContact(b2Contact * contact) override;
    void EndContact(b2Contact * contact) override;
    
    void report_error(const std::string & actor_name, const luabridge::LuaException & e);
};

#endif

