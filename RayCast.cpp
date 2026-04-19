//
//  RayCast.cpp
//  game_engine
//
//  Created by Yutong Zhou on 3/21/26.
//

#include "RayCast.h"
#include "RigidBody.h"
#include "ComponentDB.h"
#include "RigidBody.h"

bool b2RayCastCallbackSingle::is_hit = false;

float b2RayCastCallbackSingle::ReportFixture(b2Fixture* fixture, const b2Vec2& point, const b2Vec2& normal, float fraction) {
    // ignore phantom fixture
    if (reinterpret_cast<Actor *>(fixture->GetUserData().pointer) == nullptr) return -1;
    if (fixture->GetFilterData().categoryBits != 0x0001 && fixture->GetFilterData().categoryBits != 0x0010) return -1;
    prev_hit = HitResult(reinterpret_cast<Actor *>(fixture->GetUserData().pointer), point, normal, fixture->IsSensor());
    is_hit = true;
    return fraction;
}

float b2RayCastCallbackAll::ReportFixture(b2Fixture* fixture, const b2Vec2& point, const b2Vec2& normal, float fraction) {
    if (reinterpret_cast<Actor *>(fixture->GetUserData().pointer) == nullptr) return -1;
    if (fixture->GetFilterData().categoryBits != 0x0001 && fixture->GetFilterData().categoryBits != 0x0010) return -1;
    all_hits.emplace_back(reinterpret_cast<Actor *>(fixture->GetUserData().pointer), point, normal, fixture->IsSensor());
    return 1;
}

luabridge::LuaRef RayCastHelper::Raycast(const b2Vec2 & pos, b2Vec2 dir, float dist) {
    dir.Normalize();
    RigidBody::physics_world->RayCast(&rc_single, pos, pos + dist * dir);
    if (!rc_single.is_hit) return luabridge::LuaRef(ComponentDB::lua_state);
    rc_single.is_hit = false;
    return luabridge::LuaRef(ComponentDB::lua_state, rc_single.prev_hit);
}

luabridge::LuaRef RayCastHelper::RaycastAll(const b2Vec2 & pos, b2Vec2 dir, float dist) {
    dir.Normalize();
    rc_all.all_hits.clear();
    RigidBody::physics_world->RayCast(&rc_all, pos, pos + dist * dir);
    return vec_to_luaTable(pos, rc_all.all_hits);
}

luabridge::LuaRef RayCastHelper::vec_to_luaTable(const b2Vec2 & pos, std::vector<HitResult> & all_hits) {
//    if (all_hits.empty()) return luabridge::LuaRef(ComponentDB::lua_state);
    
    std::sort(all_hits.begin(), all_hits.end(), HitLess(pos));
    luabridge::LuaRef hitTable = luabridge::newTable(ComponentDB::lua_state);
    
    for (int ii = 0; ii < all_hits.size(); ii++) {
        hitTable[ii + 1] = luabridge::LuaRef(ComponentDB::lua_state, all_hits[ii]);
    }
    return hitTable;
}



