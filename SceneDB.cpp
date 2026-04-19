//
//  SceneDB.cpp
//  game_engine
//
//  Created by Yutong Zhou on 1/30/26.
//
#include "SceneDB.h"

//void SceneDB::set_player_ptr(std::shared_ptr<Player> player_ptr_in) {
//    player_ptr = player_ptr_in;
//}

//std::shared_ptr<Scene> SceneDB::load_scene(const std::string & scene_name) {
//    if (scene_map.find(scene_name) != scene_map.end()) return scene_map[scene_name];
//    std::string scene_path = "resources/scenes/" + scene_name + ".scene";
//    if (!parser.check_file(scene_path)) {
////        std::cout << scene_path << std::endl;
//        std::cout << "error: scene " << scene_name << " is missing";
//        exit(0);
//    }
//    rapidjson::Document scene_doc;
//    parser.ReadJsonFile(scene_path, scene_doc);
//    
//    initialize_scene(scene_name, scene_doc);
//    return scene_map[scene_name];
//}

std::shared_ptr<Scene> SceneDB::load_scene(const std::string & scene_name) {
    if (doc_map.find(scene_name) == doc_map.end()) {
        std::string scene_path = "resources/scenes/" + scene_name + ".scene";
        if (!Parser::check_file(scene_path)) {
            std::cout << "error: scene " << scene_name << " is missing";
            exit(0);
        }
        Parser::ReadJsonFile(scene_path, doc_map[scene_name]);
    }
    return initialize_scene(scene_name, doc_map[scene_name]);
}

//void SceneDB::set_renderer(std::shared_ptr<Renderer> renderer_in) {
//    renderer = renderer_in;
//}

//void SceneDB::set_audioDB(std::shared_ptr<AudioDB> audioDB_in) {
//    audioDB = audioDB_in;
//}

//void SceneDB::initialize_scene(const std::string & scene_name, const rapidjson::Document & scene_doc) {
std::shared_ptr<Scene> SceneDB::initialize_scene(const std::string & scene_name, const rapidjson::Document & scene_doc) {
    if (!scene_doc.HasMember("actors")) {
        std::cout << "error: invalid " << scene_name << ".scene file";
        exit(0);
    }
    std::shared_ptr<Scene> curr_scene_ptr = std::make_shared<Scene>();
    curr_scene_ptr->scene_name = scene_name;
//    curr_scene_ptr->set_renderer(renderer);
    const rapidjson::Value & actors_arr = scene_doc["actors"];
    
//    float curr_max_collider_width = 0.0f;
//    float curr_max_collider_height = 0.0f;
//    
//    float curr_max_trigger_width = 0.0f;
//    float curr_max_trigger_height = 0.0f;
//    
//    float curr_max_view_image_width = 0.0f;
//    float curr_max_view_image_height = 0.0f;
    
    for (rapidjson::SizeType ii = 0; ii < actors_arr.Size(); ii++) {
        const rapidjson::Value & actor_val = actors_arr[ii];
        std::shared_ptr<Actor> curr_actor_ptr = std::make_shared<Actor>();
        if (actor_val.HasMember("name")) curr_actor_ptr->actor_name = actor_val["name"].GetString();
        
        if (actor_val.HasMember("template")) {
            std::string template_filename = actor_val["template"].GetString();
            *curr_actor_ptr = templateDB.get_template(template_filename);
        }
        
        if (actor_val.HasMember("components")) {
            const rapidjson::Value & comp_val = actor_val["components"];
            curr_actor_ptr->load_components(comp_val);
        }
        
        curr_scene_ptr->actors_to_add.push_back(curr_actor_ptr);
        
//        if (actor_val.HasMember("view_image")) {
//            std::string view_image_name = actor_val["view_image"].GetString();
////            curr_actor_ptr->view_image = imageDB->get_img(view_image_name);
//            curr_actor_ptr->curr_texture = curr_actor_ptr->view_image;
//            Helper::SDL_QueryTexture(curr_actor_ptr->view_image, &curr_actor_ptr->view_image_width, &curr_actor_ptr->view_image_height);
//            curr_actor_ptr->curr_texture_image_width = curr_actor_ptr->view_image_width;
//            curr_actor_ptr->curr_texture_image_height = curr_actor_ptr->view_image_height;
//            curr_actor_ptr->transform_pivot_offset = glm::vec2(curr_actor_ptr->view_image_width / 2, curr_actor_ptr->view_image_height / 2);
//            curr_actor_ptr->view_image_max_width = std::max(curr_actor_ptr->view_image_max_width, curr_actor_ptr->view_image_width);
//            curr_actor_ptr->view_image_max_height = std::max(curr_actor_ptr->view_image_max_height, curr_actor_ptr->view_image_height);
//        }
//        if (actor_val.HasMember("view_image_back")) {
//            std::string view_image_back_name = actor_val["view_image_back"].GetString();
////            curr_actor_ptr->view_image_back = imageDB->get_img(view_image_back_name);
//            Helper::SDL_QueryTexture(curr_actor_ptr->view_image_back, &curr_actor_ptr->view_image_back_width, &curr_actor_ptr->view_image_back_height);
//            curr_actor_ptr->view_image_max_width = std::max(curr_actor_ptr->view_image_max_width, curr_actor_ptr->view_image_back_width);
//            curr_actor_ptr->view_image_max_height = std::max(curr_actor_ptr->view_image_max_height, curr_actor_ptr->view_image_back_height);
//        }
//        if (actor_val.HasMember("view_image_damage")) {
//            std::string view_image_damage_name = actor_val["view_image_damage"].GetString();
////            curr_actor_ptr->view_image_damage = imageDB->get_img(view_image_damage_name);
//            Helper::SDL_QueryTexture(curr_actor_ptr->view_image_damage, &curr_actor_ptr->view_image_damage_width, &curr_actor_ptr->view_image_damage_height);
//            curr_actor_ptr->view_image_max_width = std::max(curr_actor_ptr->view_image_max_width, curr_actor_ptr->view_image_damage_width);
//            curr_actor_ptr->view_image_max_height = std::max(curr_actor_ptr->view_image_max_height, curr_actor_ptr->view_image_damage_height);
//        }
//        if (actor_val.HasMember("view_image_attack")) {
//            std::string view_image_attack_name = actor_val["view_image_attack"].GetString();
////            curr_actor_ptr->view_image_attack = imageDB->get_img(view_image_attack_name);
//            Helper::SDL_QueryTexture(curr_actor_ptr->view_image_attack, &curr_actor_ptr->view_image_attack_width, &curr_actor_ptr->view_image_attack_height);
//            curr_actor_ptr->view_image_max_width = std::max(curr_actor_ptr->view_image_max_width, curr_actor_ptr->view_image_attack_width);
//            curr_actor_ptr->view_image_max_height = std::max(curr_actor_ptr->view_image_max_height, curr_actor_ptr->view_image_attack_height);
//        }
//        curr_actor_ptr->customize(actor_val);
//        
////        curr_scene_ptr->actors.push_back(curr_actor_ptr);
//        if (curr_actor_ptr->velocity != glm::vec2(0, 0) || curr_actor_ptr->actor_name == "player") curr_scene_ptr->moving_actors.push_back(curr_actor_ptr);
////        curr_scene_ptr->update_new_pos(curr_actor_ptr, curr_actor_ptr->transform_position);
//        if (curr_actor_ptr->is_colliding()) {
//            if (curr_actor_ptr->box_collider_width.value() > curr_max_collider_width) curr_max_collider_width = curr_actor_ptr->box_collider_width.value();
//            if (curr_actor_ptr->box_collider_height.value() > curr_max_collider_height) curr_max_collider_height = curr_actor_ptr->box_collider_height.value();
//            
//            curr_scene_ptr->collision_region.actors.push_back(curr_actor_ptr);
//        }
//        
//        if (curr_actor_ptr->is_trigger()) {
//            if (curr_actor_ptr->box_trigger_width.value() > curr_max_trigger_width) curr_max_trigger_width = curr_actor_ptr->box_trigger_width.value();
//            if (curr_actor_ptr->box_trigger_height.value() > curr_max_trigger_height) curr_max_trigger_height = curr_actor_ptr->box_trigger_height.value();
//            
//            curr_scene_ptr->trigger_region.actors.push_back(curr_actor_ptr);
//        }
//        
//        if (curr_actor_ptr->view_image != nullptr) {
//            curr_max_view_image_width = std::max(curr_max_view_image_width, curr_actor_ptr->view_image_max_width);
//            curr_max_view_image_height = std::max(curr_max_view_image_height, curr_actor_ptr->view_image_max_height);
//            curr_scene_ptr->view_image_region.actors.push_back(curr_actor_ptr);
//        }
//        
//        if (curr_actor_ptr->actor_name == "player") {
//            curr_scene_ptr->player_ptr->actor_ptr = curr_actor_ptr;
//        }
    }
    
//    curr_scene_ptr->collision_region.set_region_area(curr_max_collider_width, curr_max_collider_height);
//    curr_scene_ptr->collision_region.initialize_map();
//    
//    curr_scene_ptr->trigger_region.set_region_area(curr_max_trigger_width, curr_max_trigger_height);
//    curr_scene_ptr->trigger_region.type = Type::TRIGGER;
//    curr_scene_ptr->trigger_region.initialize_map();
//    
//    curr_scene_ptr->view_image_region.set_region_area(curr_max_view_image_width, curr_max_view_image_height);
//    curr_scene_ptr->view_image_region.type = Type::VIEW;
//    curr_scene_ptr->view_image_region.initialize_map();
    
    return curr_scene_ptr;
//    scene_map[scene_name] = curr_scene_ptr;
}

//void SceneDB::set_imageDB(std::shared_ptr<ImageDB> imageDB_in) {
//    imageDB = imageDB_in;
//    templateDB.set_imageDB(imageDB);
//}
//
