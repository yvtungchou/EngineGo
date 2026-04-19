//
//  RigidBody.cpp
//  game_engine
//
//  Created by Yutong Zhou on 3/20/26.
//

#include "RigidBody.h"

b2Vec2 RigidBody::GetPosition() {
//    std::cout << "Hello from get position" << std::endl;
//    std::cout << body->GetPosition().x <<  body->GetPosition().y << std::endl;
//    std::cout << body->GetPosition().x << ", " << body->GetPosition().y << std::endl;
    if (body == nullptr) return b2Vec2(x, y);
    return b2Vec2(body->GetPosition().x, body->GetPosition().y);
}

float RigidBody::to_degrees(float radians) {
    return radians * (180.0f / b2_pi);
}

float RigidBody::to_radians(float degrees) {
    return degrees * (b2_pi / 180.0f);
}

float RigidBody::GetRotation() {
    if (body == nullptr) return rotation;
    return to_degrees(body->GetAngle());
}

void RigidBody::initialize_world() {
    physics_world = std::make_shared<b2World>(b2Vec2(0.0f, 9.8f));
    physics_world->SetContactListener(&detector);
    world_initialized = true;
}

void RigidBody::create_body() {
    b2BodyDef body_def;
    if (body_type == "dynamic") body_def.type = b2_dynamicBody;
    else if (body_type == "kinematic") body_def.type = b2_kinematicBody;
    else if (body_type == "static") body_def.type = b2_staticBody;
    else {
        std::cout << "RigidBody::create_body :: body_type unkonwn" << std::endl;
        assert(false);
    }
    
    body_def.position = b2Vec2(x, y);
    body_def.linearVelocity = b2Vec2(0.0f, 0.0f);
    
    body_def.bullet = precise;
    body_def.angularDamping = angular_friction;
    body_def.gravityScale = gravity_scale;
    
    body_def.angle = to_radians(rotation);
    
    body = physics_world->CreateBody(&body_def);
}

void RigidBody::OnStart() {
    if (!world_initialized) {
        initialize_world();
    }
    
    create_body();
    
    
    if (has_collider) create_collider_fixture();
//
    if (has_trigger) create_trigger_fixture();
//    has_trigger = false;
    
    if (!has_trigger && !has_collider) create_default_fixture();
}

void RigidBody::create_default_fixture() {
    b2PolygonShape my_shape;
    my_shape.SetAsBox(width / 2.0f, height / 2.0f);
    
    b2FixtureDef fixture;
    fixture.filter.categoryBits = 0x0100;
    fixture.filter.maskBits = 0x0100;
    fixture.shape = &my_shape;
    fixture.density = density;
    fixture.isSensor = true;
    fixture.userData.pointer = reinterpret_cast<uintptr_t>(actor);
    
    body->CreateFixture(&fixture);
}

void RigidBody::AddForce(const b2Vec2 & force) {
    if (body == nullptr) return;
    body->ApplyForceToCenter(force, true);
}
void RigidBody::SetVelocity(const b2Vec2 & vel) {
    if (body == nullptr) return;
    body->SetLinearVelocity(vel);
}
void RigidBody::SetPosition(const b2Vec2 & pos) {
    if (body == nullptr) {
        x = pos.x;
        y = pos.y;
        return;
    }
    body->SetTransform(pos, body->GetAngle());
}
void RigidBody::SetRotation(float degrees_clockwise) {
    if (body == nullptr) {
        rotation = degrees_clockwise;
        return;
    }
    body->SetTransform(body->GetPosition(), to_radians(degrees_clockwise));
}
void RigidBody::SetAngularVelocity(float degrees_clockwise) {
    if (body == nullptr) return;
    body->SetAngularVelocity(to_radians(degrees_clockwise));
}
void RigidBody::SetGravityScale(float gravity_scale) {
    if (body == nullptr) {
        this->gravity_scale = gravity_scale;
        return;
    }
    body->SetGravityScale(gravity_scale);
}
void RigidBody::SetUpDirection(b2Vec2 direction) {
    direction.Normalize();
    float new_angles_radians = glm::atan(direction.x, -direction.y);
    if (body == nullptr) {
        rotation = to_degrees(new_angles_radians);
        return;
    }
    body->SetTransform(body->GetPosition(), new_angles_radians);
}
void RigidBody::SetRightDirection(b2Vec2 direction) {
    direction.Normalize();
    float new_angles_radians = glm::atan(direction.x, -direction.y) - b2_pi / 2.0f;
    if (body == nullptr) {
        rotation = to_degrees(new_angles_radians);
        return;
    }
    body->SetTransform(body->GetPosition(), new_angles_radians);
}
b2Vec2 RigidBody::GetVelocity() {
    if (body == nullptr) return b2Vec2(0.0f, 0.0f);
    return body->GetLinearVelocity();
}
float RigidBody::GetAngularVelocity() {
    if (body == nullptr) return 0.0f;
    return to_degrees(body->GetAngularVelocity());
}
float RigidBody::GetGravityScale() {
    if (body == nullptr) {
        return gravity_scale;
    }
    return body->GetGravityScale();
}

b2Vec2 RigidBody::GetUpDirection() {
    float angle;
    if (body == nullptr) {
        angle = to_radians(rotation);
    }
    else {
        angle = body->GetAngle();
    }
//    std::cout << "current angle : " << angle << " curr angular damping : " << body->GetAngularDamping() << std::endl;
    b2Vec2 result = b2Vec2(glm::sin(angle), -glm::cos(angle));
//    std::cout << result.x << ", " << result.y << std::endl;
    result.Normalize();
    return result;
}

b2Vec2 RigidBody::GetRightDirection() {
    float angle;
    if (body == nullptr) {
        angle = to_radians(rotation) + b2_pi / 2.0f;
    }
    else {
        angle = body->GetAngle() + b2_pi / 2.0f;
    }
//    float angle = body->GetAngle() + b2_pi / 2.0f;
    b2Vec2 result = b2Vec2(glm::sin(angle), -glm::cos(angle));
    result.Normalize();
    return result;
}

void RigidBody::create_collider_fixture() {
    b2FixtureDef fixture;
    fixture.userData.pointer = reinterpret_cast<uintptr_t>(actor);
    fixture.filter.categoryBits = 0x0001;
    fixture.filter.maskBits = 0x0001;
    if (collider_type == "box") {
        b2PolygonShape my_shape;
        my_shape.SetAsBox(width / 2.0f, height / 2.0f);
        fixture.shape = &my_shape;
        fixture.friction = friction;
        fixture.restitution = bounciness;
        fixture.density = density;
        
        fixture.isSensor = false;
        
        body->CreateFixture(&fixture);
    }
    else {
        b2CircleShape my_shape;
        my_shape.m_radius = radius;
        fixture.shape = &my_shape;
        fixture.friction = friction;
        fixture.restitution = bounciness;
        fixture.density = density;
        fixture.isSensor = false;
        body->CreateFixture(&fixture);
    }
    
   
}

void RigidBody::create_trigger_fixture() {
    b2FixtureDef fixture;
    fixture.userData.pointer = reinterpret_cast<uintptr_t>(actor);
    fixture.filter.categoryBits = 0x0010;
    fixture.filter.maskBits = 0x0010;
    if (trigger_type == "box") {
        b2PolygonShape my_shape;
        my_shape.SetAsBox(trigger_width / 2.0f, trigger_height / 2.0f);
        fixture.shape = &my_shape;
        fixture.friction = friction;
        fixture.restitution = bounciness;
        fixture.density = density;
        
        fixture.isSensor = true;
        
        body->CreateFixture(&fixture);
    }
    else {
        b2CircleShape my_shape;
        my_shape.m_radius = trigger_radius;
        fixture.shape = &my_shape;
        fixture.friction = friction;
        fixture.restitution = bounciness;
        fixture.density = density;
        fixture.isSensor = true;
        body->CreateFixture(&fixture);
    }
}

void RigidBody::OnDestroy() {
    physics_world->DestroyBody(body);
}

void RigidBody::OnUpdate() {
    
}

void RigidBody::OnLateUpdate() {
    
}
