//
//  RayCast.h
//  game_engine
//
//  Created by Yutong Zhou on 3/21/26.
//

#ifndef RAYCAST_H
#define RAYCAST_H

#include "box2d/box2d.h"
#include "lua/lua.hpp"
#include "LuaBridge.h"

struct Actor;

struct HitResult {
    Actor * actor;
    b2Vec2 point;
    b2Vec2 normal;
    bool is_trigger;
    
    HitResult() : actor(nullptr) {}
    
    HitResult(Actor * actor_in, const b2Vec2 & point_in, const b2Vec2 & normal_in, bool is_trigger_in)
    : actor(actor_in), point(point_in), normal(normal_in), is_trigger(is_trigger_in) {}
};

struct HitLess {
    b2Vec2 pos;
    HitLess() {};
    HitLess(const b2Vec2 & pos_in) : pos(pos_in) {};
    
    float distance(const b2Vec2 & a, const b2Vec2 & b) {
        float dx = a.x - b.x;
        float dy = a.y - b.y;
        return sqrtf(dx * dx + dy * dy);
    }
    bool operator()(const HitResult & a, const HitResult & b) {
        float dist_a = distance(pos, a.point);
        float dist_b = distance(pos, b.point);
        return dist_a < dist_b;
    }
};

class b2RayCastCallbackSingle : public b2RayCastCallback {
public:
    static inline HitResult prev_hit;
    static bool is_hit;
    float ReportFixture(b2Fixture* fixture, const b2Vec2& point, const b2Vec2& normal, float fraction) override;
    
};

class b2RayCastCallbackAll : public b2RayCastCallback {
public:
    static inline std::vector<HitResult> all_hits;
    float ReportFixture(b2Fixture* fixture, const b2Vec2& point, const b2Vec2& normal, float fraction) override;
};

struct RayCastHelper {
    
    static inline b2RayCastCallbackSingle rc_single;
    static inline b2RayCastCallbackAll rc_all;
    
    static luabridge::LuaRef Raycast(const b2Vec2 & pos, b2Vec2 dir, float dist);
    
    static luabridge::LuaRef RaycastAll(const b2Vec2 & pos, b2Vec2 dir, float dist);
    
    static luabridge::LuaRef vec_to_luaTable(const b2Vec2 & pos, std::vector<HitResult> & all_hits);
};



#endif
