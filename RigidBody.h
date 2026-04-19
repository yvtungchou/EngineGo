//
//  RigidBody.h
//  game_engine
//
//  Created by Yutong Zhou on 3/20/26.
//

#ifndef RIGIDBODY_H
#define RIGIDBODY_H

#include <string>
#include "box2d/box2d.h"
#include "iostream"
#include <memory>
#include "glm/glm.hpp"
#include "b2ContactListener_beta.h"

//class b2ContactListenerBeta;
//#include "Actor.h"
struct Actor;

struct RigidBody {
    inline static std::shared_ptr<b2World> physics_world;
    inline static bool world_initialized = false;
    inline static b2ContactListenerBeta detector;
    
    static void initialize_world();
    void create_body();
    void create_default_fixture();
    void create_collider_fixture();
    void create_trigger_fixture();
    
    float x = 0.0f;
    float y = 0.0f;
    std::string body_type = "dynamic";
    std::string type = "Rigidbody";
    std::string key;
    Actor * actor;
    bool enabled = true;
    bool precise = true;
    float gravity_scale = 1.0f;
    float density = 1.0f;
    float angular_friction = 0.3f;
    float rotation = 0.0f;
    bool has_collider = true;
    bool has_trigger = true;
    std::string collider_type = "box";
    float width = 1.0f;
    float height = 1.0f;
    float radius = 0.5f;
    float friction = 0.3f;
    float bounciness = 0.3f;
    
    std::string trigger_type = "box";
    float trigger_width = 1.0f;
    float trigger_height = 1.0f;
    float trigger_radius = 0.5f;
    
    b2Body* body;
    
    b2Vec2 GetPosition();
    float GetRotation();
    
    void OnStart();
    void OnUpdate();
    void OnLateUpdate();
    
    static float to_degrees(float radians);
    static float to_radians(float degrees);
    
    void AddForce(const b2Vec2 & force);
    void SetVelocity(const b2Vec2 & vel);
    void SetPosition(const b2Vec2 & pos);
    void SetRotation(float degrees_clockwise);
    void SetAngularVelocity(float degrees_clockwise);
    void SetGravityScale(float gravity_scale);
    void SetUpDirection(b2Vec2 direction);
    void SetRightDirection(b2Vec2 direction);
    b2Vec2 GetVelocity();
    float GetAngularVelocity();
    float GetGravityScale();
    b2Vec2 GetUpDirection();
    b2Vec2 GetRightDirection();
    void OnDestroy();
};

#endif
