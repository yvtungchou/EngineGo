//
//  collision.h
//  game_engine
//
//  Created by Yutong Zhou on 3/21/26.
//

#ifndef COLLISION_H
#define COLLISION_H

#include "box2d/box2d.h"

struct Actor;

struct Collision {
    Actor * other;
    b2Vec2 point;
    b2Vec2 relative_velocity;
    b2Vec2 normal;
};


#endif
