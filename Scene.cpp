//
//  Scene.cpp
//  game_engine
//
//  Created by Yutong Zhou on 1/30/26.
//

#include "Scene.h"

//std::vector<glm::ivec2> cell_offset = {
//    glm::ivec2(0, 1),
//    glm::ivec2(0, -1),
//    glm::ivec2(1, 0),
//    glm::ivec2(-1, 0),
//    glm::ivec2(1, 1),
//    glm::ivec2(1, -1),
//    glm::ivec2(-1, 1),
//    glm::ivec2(-1, -1)
//};

Scene::Scene() {};
//: player_ptr(player_ptr_in) {}

uint64_t Scene::convert(const glm::ivec2 & pos) {
    return ((int64_t)pos.x << 32) | (uint32_t)pos.y;
}

//bool Scene::in_collision(std::shared_ptr<Actor> a1, const glm::vec2 & a1_pos, std::shared_ptr<Actor> a2, const glm::vec2 & a2_pos) {
//    if (a1->is_colliding() && a2->is_colliding()) { // this if can be avoided
//        a1->compute_collider(a1_pos);
//        a2->compute_collider(a2_pos);
//        return a1->collider_left < a2->collider_right && a1->collider_right > a2->collider_left && a1->collider_top < a2->collider_bottom && a1->collider_bottom > a2->collider_top;
//    }
//    return false;
//}
//
//bool Scene::in_trigger(std::shared_ptr<Actor> a1, std::shared_ptr<Actor> a2) {
//    if (a1->is_trigger() && a2->is_trigger()) { // this if can be avoided
//        a1->compute_trigger(a1->transform_position);
//        a2->compute_trigger(a2->transform_position);
//        return a1->trigger_left < a2->trigger_right && a1->trigger_right > a2->trigger_left && a1->trigger_top < a2->trigger_bottom && a1->trigger_bottom > a2->trigger_top;
//    }
//    return false;
//}

void Scene::update_actors() {
    actors_to_add_processing = actors_to_add;
    actors_to_add.clear();
    for (int ii = 0; ii < actors_to_add_processing.size(); ii++) {
        std::shared_ptr<Actor> curr_actor = actors_to_add_processing[ii];
        curr_actor->Start();
        actors.push_back(curr_actor);
    }
//    actors_to_add.clear();
    
    for (int ii = 0; ii < actors.size(); ii++) {
        std::shared_ptr<Actor> curr_actor = actors[ii];
        curr_actor->process_components_to_add();
    }
    
    for (int ii = 0; ii < actors.size(); ii++) {
        std::shared_ptr<Actor> curr_actor = actors[ii];
        curr_actor->Update();
    }
    
    for (int ii = 0; ii < actors.size(); ii++) {
        std::shared_ptr<Actor> curr_actor = actors[ii];
        curr_actor->LateUpdate();
    }
    
    Event::process_subscription();
    Event::process_unsubscription();
    
    for (int ii = 0; ii < actors.size(); ii++) {
        std::shared_ptr<Actor> curr_actor = actors[ii];
        curr_actor->clear_components_to_remove();
    }
    
    clear_actors_to_remove();  
    
    
    
    
//    if (Helper::GetFrameNumber() % 60 != 0) return;
//    for (auto actor_ptr : moving_actors) {
    
//    if (Helper::GetFrameNumber() == 89) {
//        std::cout << "now at frame 89" << std::endl;
//    }
//    for (int ii = 0; ii < moving_actors.size(); ii++) {
//        std::shared_ptr<Actor> actor_ptr = moving_actors[ii];
//        glm::vec2 curr_pos = actor_ptr->transform_position + actor_ptr->velocity;
//        if (actor_ptr->is_colliding()) {
////            for (int jj = 0; jj < actors.size(); jj++) { // to optimize here, instead of looping over all actors, loop through actors in adjacent regions
////                std::shared_ptr<Actor> target_actor_ptr = actors[jj];
////                if (target_actor_ptr != actor_ptr && target_actor_ptr->is_colliding()) {
////                    if (in_collision(actor_ptr, curr_pos, target_actor_ptr, target_actor_ptr->transform_position)) {
////                        actor_ptr->colliding_actors_this_frame.push_back(target_actor_ptr);
//////                        if (target_actor_ptr->is_moving()) {
////                        
////                        target_actor_ptr->colliding_actors_this_frame.push_back(actor_ptr);
////                    }
////                }
////            }
//            std::vector<std::shared_ptr<Actor>> adjacent_colliding_actors = collision_region.find_adjacent_actors(actor_ptr, curr_pos); // no need to sort here
//            for (int jj = 0; jj < adjacent_colliding_actors.size(); jj++) { // to optimize here, instead of looping over all actors, loop through actors in adjacent regions
//                std::shared_ptr<Actor> target_actor_ptr = adjacent_colliding_actors[jj];
//                if (target_actor_ptr != actor_ptr) {
//                    if (in_collision(actor_ptr, curr_pos, target_actor_ptr, target_actor_ptr->transform_position)) {
//                        actor_ptr->colliding_actors_this_frame.push_back(target_actor_ptr);
//                        target_actor_ptr->colliding_actors_this_frame.push_back(actor_ptr);
//                    }
//                }
//            }
//        }
//        
////        actor_ptr->transform_position_prev = actor_ptr->transform_position;
////        if (!actor_ptr->colliding_actors_this_frame.empty()) {
////            if (actor_ptr != player_ptr->actor_ptr) actor_ptr->velocity = -actor_ptr->velocity;
////        }
////        else {
////            actor_ptr->transform_position = curr_pos;
////        }
//        
//        if (actor_ptr->colliding_actors_this_frame.empty()) { 
//            actor_ptr->has_collision = false;
//            glm::vec2 old_pos = actor_ptr->transform_position;
//            actor_ptr->transform_position = curr_pos;
//            
//            if (actor_ptr->is_colliding()) {
//                collision_region.update_map(actor_ptr, old_pos, curr_pos);
//            }
//            
//            if (actor_ptr->is_trigger()) {
//                trigger_region.update_map(actor_ptr, old_pos, curr_pos);
//            }
//            
//            if (actor_ptr->view_image != nullptr) {
//                view_image_region.update_map(actor_ptr, old_pos, curr_pos);
//            }
//            
//            if (actor_ptr == player_ptr->actor_ptr && player_ptr->actor_ptr->velocity != glm::vec2(0.0f, 0.0f)) player_ptr->play_step_sfx();
//        }
//        else {
//            actor_ptr->has_collision = true;
//        }
        
        
        
//        glm::vec2 curr_pos = actor_ptr->transform_position + actor_ptr->velocity;
//        glm::vec2 old_pos = actor_ptr->transform_position;
//        if (in_collision(curr_pos)) {
//            actor_ptr->velocity = -actor_ptr->velocity;
//        }
//        else {
//            actor_ptr->transform_position = curr_pos;
//            update_map(actor_ptr, old_pos, actor_ptr->transform_position);
//        }
//        actor_ptr->transform_position = actor_ptr->transform_position + actor_ptr->velocity;
//    }
    
    
}

//void Scene::update_player() {
//    if (player_ptr->actor_ptr != nullptr) {
////        switch (event.key.keysym.scancode) {
////            case SDL_SCANCODE_DOWN:
////                player_ptr->actor_ptr->velocity = glm::ivec2(0, 1);
////                break;
////            case SDL_SCANCODE_UP:
////                player_ptr->actor_ptr->velocity = glm::ivec2(0, -1);
////                break;
////            case SDL_SCANCODE_LEFT:
////                player_ptr->actor_ptr->velocity = glm::ivec2(-1, 0);
////                break;
////            case SDL_SCANCODE_RIGHT:
////                player_ptr->actor_ptr->velocity = glm::ivec2(1, 0);
////                break;
////            default:
////                player_ptr->actor_ptr->velocity = glm::ivec2(0, 0);
////                break;
////        }
////        if (inputHelper.GetKey(SDL_SCANCODE_W) || inputHelper.GetKey(SDL_SCANCODE_UP)) player_ptr->actor_ptr->velocity += glm::vec2(0.0f, -1.0f);
////        if (inputHelper.GetKey(SDL_SCANCODE_S) || inputHelper.GetKey(SDL_SCANCODE_DOWN)) player_ptr->actor_ptr->velocity += glm::vec2(0.0f, 1.0f);
////        if (inputHelper.GetKey(SDL_SCANCODE_A) || inputHelper.GetKey(SDL_SCANCODE_LEFT)) player_ptr->actor_ptr->velocity += glm::vec2(-1.0f, 0.0f);
////        if (inputHelper.GetKey(SDL_SCANCODE_D) || inputHelper.GetKey(SDL_SCANCODE_RIGHT)) player_ptr->actor_ptr->velocity += glm::vec2(1.0f, 0.0f);
////        if (player_ptr->actor_ptr->velocity != glm::vec2(0.0f, 0.0f)) player_ptr->actor_ptr->velocity = player_ptr->player_movement_speed * glm::normalize(player_ptr->actor_ptr->velocity);
////        player_ptr->actor_ptr->transform_position = player_ptr->actor_ptr->transform_position + player_ptr->player_movement_speed * player_ptr->actor_ptr->velocity;
////        player_ptr->actor_ptr->velocity = glm::vec2(0, 0);
////        if (Helper::GetFrameNumber() % 60 != 0) {
////            glm::vec2 curr_pos = player_ptr->actor_ptr->transform_position + player_ptr->actor_ptr->velocity;
////            glm::ivec2 old_pos = player_ptr->actor_ptr->transform_position;
//////            if (!in_collision(curr_pos)) {
//////                player_ptr->actor_ptr->transform_position = curr_pos;
//////                update_map(player_ptr->actor_ptr, old_pos, player_ptr->actor_ptr->transform_position);
//////            }
////            player_ptr->actor_ptr->velocity = glm::vec2(0, 0);
////        }
//    }
//}
//
//
//void Scene::update_dialogue(bool &running, GameEnd & ending, bool & is_load_scene, std::string & scene_filename) {
//    if (player_ptr->actor_ptr == nullptr) return;
//    
//    // process contact dialogue
//    std::sort(player_ptr->actor_ptr->colliding_actors_this_frame.begin(), player_ptr->actor_ptr->colliding_actors_this_frame.end(), ActorIdLess);
//    for (int ii = 0; ii < player_ptr->actor_ptr->colliding_actors_this_frame.size(); ii++) {
//        std::shared_ptr<Actor> actor_ptr = player_ptr->actor_ptr->colliding_actors_this_frame[ii];
////        std::cout << "contacting actor " << actor_ptr->actor_name << std::endl;
//        dialogue_command(actor_ptr, actor_ptr->contact_dialogue, running, ending, is_load_scene, scene_filename);
//    }
//    player_ptr->actor_ptr->colliding_actors_this_frame.clear();
////    std::vector<std::shared_ptr<Actor>> dialogue_list;
////    glm::ivec2 curr_pos = player_ptr->actor_ptr->transform_position;
////    // find contact dialogue
////    assert(map.find(convert(curr_pos)) != map.end());
////    for (auto actor_ptr : map[convert(curr_pos)]) {
////        if (actor_ptr->actor_name != "player" && actor_ptr->contact_dialogue != "") dialogue_list.push_back(actor_ptr);
////    }
//    // find nearby dialogue
//    
//    std::vector<std::shared_ptr<Actor>> adjacent_trigger_actors = trigger_region.find_adjacent_actors(player_ptr->actor_ptr, player_ptr->actor_ptr->transform_position);
//    
//    for (int ii = 0; ii < adjacent_trigger_actors.size(); ii++) {
//        std::shared_ptr<Actor> curr_actor = adjacent_trigger_actors[ii];
//        if (curr_actor != player_ptr->actor_ptr && in_trigger(player_ptr->actor_ptr, curr_actor) && curr_actor->nearby_dialogue != "") {
//            dialogue_list.push_back(curr_actor);
//        }
//    }
////    for (int ii = 0; ii < cell_offset.size(); ii++) {
////        curr_pos = player_ptr->actor_ptr->transform_position + cell_offset[ii];
////        if (map.find(convert(curr_pos)) != map.end()) {
////            for (auto actor_ptr : map[convert(curr_pos)]) {
////                if (actor_ptr->nearby_dialogue != "") dialogue_list.push_back(actor_ptr);
////            }
////        }
////    }
//    std::sort(dialogue_list.begin(), dialogue_list.end(), ActorIdLess);
////    
//    for (int ii = 0; ii < dialogue_list.size(); ii++) {
//        std::shared_ptr<Actor> actor_ptr = dialogue_list[ii];
////        render_text(actor_ptr->nearby_dialogue, ii, (int)dialogue_list.size());
//        dialogue_command(actor_ptr, actor_ptr->nearby_dialogue, running, ending, is_load_scene, scene_filename);
////
////        if (is_contact(actor_ptr->transform_position)) {
////            render_text(actor_ptr->contact_dialogue, ii, (int)dialogue_list.size());
////            dialogue_command(actor_ptr, actor_ptr->contact_dialogue, running, ending, is_load_scene, scene_filename);
////        }
////        if (is_in_cell(actor_ptr->transform_position)) {
////            render_text(actor_ptr->nearby_dialogue, ii, (int)dialogue_list.size());
////            dialogue_command(actor_ptr, actor_ptr->nearby_dialogue, running, ending, is_load_scene, scene_filename);
////        }
//    }
//}
//
//void Scene::set_renderer(std::shared_ptr<Renderer> renderer_in) {
//    renderer = renderer_in;
//}
//
//void Scene::dialogue_command(std::shared_ptr<Actor> actor_ptr, const std::string & dialogue_in, bool & running, GameEnd & ending, bool & is_load_scene, std::string & scene_filename) {
//    if (dialogue_in.find("health down") != std::string::npos && !player_ptr->is_cool_down()) {
//        actor_ptr->attack();
//        player_ptr->take_damage();
//        if (player_ptr->health <= 0) {
//            running = false;
//            ending = GameEnd::BADEND;
//        }
//    }
//    else if (dialogue_in.find("score up") != std::string::npos) {
//        if (used_score_up.find(actor_ptr) == used_score_up.end()) {
//            player_ptr->score_up();
//            used_score_up.insert(actor_ptr);
//        }
//    }
//    else if (dialogue_in.find("proceed to") != std::string::npos) {
//        is_load_scene = true;
//        scene_filename = Parser::obtain_word_after_phrase(dialogue_in, "proceed to");
//    }
//    else if (running && dialogue_in.find("you win") != std::string::npos) {
//        running = false;
//        ending = GameEnd::GOODEND;
//    }
//    else if (running && dialogue_in.find("game over") != std::string::npos && !player_ptr->is_cool_down()) {
//        running = false;
//        ending = GameEnd::BADEND;
//    }
//}

void Scene::clear_actors_to_remove() {
    for (auto target_actor_ptr : actors_to_remove) {
        for (auto it = actors.begin(); it != actors.end();it++) {
            if (it->get() == target_actor_ptr) {
                (*it)->self_destroy();
                actors.erase(it);
                break;
            }
        }
    }
    actors_to_remove.clear();
}

void Scene::insert_dont_detory_actors(const std::vector<std::shared_ptr<Actor>> & prev_actors) {
    for (int ii = 0; ii < prev_actors.size(); ii++) {
        std::shared_ptr<Actor> curr_actor_ptr = prev_actors[ii];
        if (curr_actor_ptr->dont_destroy) {
            actors.push_back(curr_actor_ptr);
        }
    }
}

void Scene::self_destroy() {
    for (int ii = 0; ii < actors_to_add.size(); ii++) {
        std::shared_ptr<Actor> curr_actor_ptr = actors_to_add[ii];
        if (!curr_actor_ptr->dont_destroy) curr_actor_ptr->self_destroy();
    }
    
    for (int ii = 0; ii < actors.size(); ii++) {
        std::shared_ptr<Actor> curr_actor_ptr = actors[ii];
        if (!curr_actor_ptr->dont_destroy) curr_actor_ptr->self_destroy();
    }
}
