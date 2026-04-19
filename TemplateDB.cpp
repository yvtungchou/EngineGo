//
//  TemplateDB.cpp
//  game_engine
//
//  Created by Yutong Zhou on 1/31/26.
//

#include "TemplateDB.h"

Actor TemplateDB::get_template(const std::string & template_filename) {
    if (template_map.find(template_filename) == template_map.end()) load_template(template_filename);
    return template_map[template_filename];
}

//void TemplateDB::set_imageDB(std::shared_ptr<ImageDB> imageDB_in) {
//    imageDB = imageDB_in;
//}

//void TemplateDB::set_audioDB(std::shared_ptr<AudioDB> audioDB_in) {
//    audioDB = audioDB_in;
//}

void TemplateDB::load_template(const std::string & template_filename) {
    std::string template_path = "resources/actor_templates/" + template_filename + ".template";
    if (!Parser::check_file(template_path)) {
        std::cout << "error: template " << template_filename << " is missing";
        exit(0);
    }
    rapidjson::Document actor_val;
    Parser::ReadJsonFile(template_path, actor_val);
    
    Actor template_actor;
    
//    if (actor_val.HasMember("view_image")) {
//        std::string view_image_name = actor_val["view_image"].GetString();
//        template_actor.view_image = ImageDB::get_img(view_image_name);
//        template_actor.curr_texture = template_actor.view_image;
//        Helper::SDL_QueryTexture(template_actor.view_image, &template_actor.view_image_width, &template_actor.view_image_height);
//        template_actor.curr_texture_image_width = template_actor.view_image_width;
//        template_actor.curr_texture_image_height = template_actor.view_image_height;
//        template_actor.transform_pivot_offset = glm::vec2(template_actor.view_image_width / 2, template_actor.view_image_height / 2);
//        template_actor.view_image_max_width = std::max(template_actor.view_image_max_width, template_actor.view_image_width);
//        template_actor.view_image_max_height = std::max(template_actor.view_image_max_height, template_actor.view_image_height);
//        
////        template_actor.view_image_before_attack = template_actor.view_image;
////        template_actor.view_image_before_attack_width = template_actor.view_image_width;
////        template_actor.view_image_before_attack_height = template_actor.view_image_height;
////        template_actor.view_image_before_damage = template_actor.view_image;
////        template_actor.view_image_before_damage_width = template_actor.view_image_width;
////        template_actor.view_image_before_damage_height = template_actor.view_image_height;
//    }
//    if (actor_val.HasMember("view_image_back")) {
//        std::string view_image_back_name = actor_val["view_image_back"].GetString();
//        template_actor.view_image_back = ImageDB::get_img(view_image_back_name);
//        Helper::SDL_QueryTexture(template_actor.view_image_back, &template_actor.view_image_back_width, &template_actor.view_image_back_height);
//        template_actor.view_image_max_width = std::max(template_actor.view_image_max_width, template_actor.view_image_back_width);
//        template_actor.view_image_max_height = std::max(template_actor.view_image_max_height, template_actor.view_image_back_height);
//    }
//    if (actor_val.HasMember("view_image_damage")) {
//        std::string view_image_damage_name = actor_val["view_image_damage"].GetString();
//        template_actor.view_image_damage = ImageDB::get_img(view_image_damage_name);
//        Helper::SDL_QueryTexture(template_actor.view_image_damage, &template_actor.view_image_damage_width, &template_actor.view_image_damage_height);
//        template_actor.view_image_max_width = std::max(template_actor.view_image_max_width, template_actor.view_image_damage_width);
//        template_actor.view_image_max_height = std::max(template_actor.view_image_max_height, template_actor.view_image_damage_height);
//    }
//    if (actor_val.HasMember("view_image_attack")) {
//        std::string view_image_attack_name = actor_val["view_image_attack"].GetString();
//        template_actor.view_image_attack = ImageDB::get_img(view_image_attack_name);
//        Helper::SDL_QueryTexture(template_actor.view_image_attack, &template_actor.view_image_attack_width, &template_actor.view_image_attack_height);
//        template_actor.view_image_max_width = std::max(template_actor.view_image_max_width, template_actor.view_image_attack_width);
//        template_actor.view_image_max_height = std::max(template_actor.view_image_max_height, template_actor.view_image_attack_height);
//    }
    if (actor_val.HasMember("name"))template_actor.actor_name = actor_val["name"].GetString();
    if (actor_val.HasMember("components")) {
        const rapidjson::Value & comp_val = actor_val["components"];
        template_actor.load_components(comp_val);
    }
    
//    template_actor.customize(actor_val);
    
    template_map[template_filename] = template_actor;
}
