//
//  b2ContactListener_beta.cpp
//  game_engine
//
//  Created by Yutong Zhou on 3/21/26.
//

#include "b2ContactListener_beta.h"
#include "Actor.h"

void b2ContactListenerBeta::report_error(const std::string & actor_name, const luabridge::LuaException & e) {
    std::string error_message = e.what();
    std::replace(error_message.begin(), error_message.end(), '\\', '/');
    std::cout << "\033[31m" << actor_name << " : " << error_message << "\033[0m" << std::endl;
}

void b2ContactListenerBeta::BeginContact(b2Contact * contact) {
    b2Fixture* fixtureA = contact->GetFixtureA();
    b2Fixture* fixtureB = contact->GetFixtureB();
    
    Actor * actorA = reinterpret_cast<Actor *>(fixtureA->GetUserData().pointer);
    Actor * actorB = reinterpret_cast<Actor *>(fixtureB->GetUserData().pointer);
    
    if (fixtureA->IsSensor() && fixtureB->IsSensor()) {
        Collision collision;
        collision.other = actorB;
        b2WorldManifold world_manifold;
        collision.point = b2Vec2(-999.0f, -999.0f);
        collision.relative_velocity = fixtureA->GetBody()->GetLinearVelocity() - fixtureB->GetBody()->GetLinearVelocity();
        collision.normal = b2Vec2(-999.0f, -999.0f);
        actorA->OnTriggerEnter(collision);
        collision.other = actorA;
        actorB->OnTriggerEnter(collision);
    }
    
    if (!fixtureA->IsSensor() && !fixtureB->IsSensor()) {
        Collision collision;
        collision.other = actorB;
        b2WorldManifold world_manifold;
        contact->GetWorldManifold(&world_manifold);
        collision.point = world_manifold.points[0];
        collision.relative_velocity = fixtureA->GetBody()->GetLinearVelocity() - fixtureB->GetBody()->GetLinearVelocity();
        collision.normal = world_manifold.normal;
        
        actorA->OnCollisionEnter(collision);
        collision.other= actorA;
//        collision.relative_velocity = fixtureB->GetBody()->GetLinearVelocity() - fixtureA->GetBody()->GetLinearVelocity();
        actorB->OnCollisionEnter(collision);
    } 
    
}

void b2ContactListenerBeta::EndContact(b2Contact * contact) {
    b2Fixture* fixtureA = contact->GetFixtureA();
    b2Fixture* fixtureB = contact->GetFixtureB();
    
    Actor * actorA = reinterpret_cast<Actor *>(fixtureA->GetUserData().pointer);
    Actor * actorB = reinterpret_cast<Actor *>(fixtureB->GetUserData().pointer);
    
    if (fixtureA->IsSensor() && fixtureB->IsSensor()) {
        Collision collision;
        collision.other = actorB;
        b2WorldManifold world_manifold;
        collision.point = b2Vec2(-999.0f, -999.0f);
        collision.relative_velocity = fixtureA->GetBody()->GetLinearVelocity() - fixtureB->GetBody()->GetLinearVelocity();
        collision.normal = b2Vec2(-999.0f, -999.0f);
        actorA->OnTriggerExit(collision);
        collision.other = actorA;
        actorB->OnTriggerExit(collision);
    }
    
    if (!fixtureA->IsSensor() && !fixtureB->IsSensor()) {
        Collision collision;
        collision.other = actorB;
        b2WorldManifold world_manifold;
        collision.point = b2Vec2(-999.0f, -999.0f);
        collision.relative_velocity = fixtureA->GetBody()->GetLinearVelocity() - fixtureB->GetBody()->GetLinearVelocity();
        collision.normal = b2Vec2(-999.0f, -999.0f);
        
        actorA->OnCollisionExit(collision);
        collision.other= actorA;
//        collision.relative_velocity = fixtureB->GetBody()->GetLinearVelocity() - fixtureA->GetBody()->GetLinearVelocity();
        actorB->OnCollisionExit(collision);
    }
}
