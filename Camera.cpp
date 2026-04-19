//
//  Camera.cpp
//  game_engine
//
//  Created by Yutong Zhou on 1/23/26.
//

#include "Camera.h"
#define DEBUG_COLLIDE   

//Camera::Camera()
//: CANVAS_HEIGHT(9), CANVAS_WIDTH(13) {
//    config();
//}

Camera::Camera(const std::string & game_title_in, std::shared_ptr<Scene> curr_scene_in) {
    clear_color_r = 255;
    clear_color_g = 255;
    clear_color_b = 255;
    game_title = game_title_in;
    offset = glm::vec2(0.0f, 0.0f);
    config();
    curr_scene = curr_scene_in;
}

Camera::Camera(const std::string & game_title_in) {
    clear_color_r = 255;
    clear_color_g = 255;
    clear_color_b = 255;
    game_title = game_title_in;
    offset = glm::vec2(0.0f, 0.0f);
    config();
}

//void Camera::set_imageDB(std::shared_ptr<ImageDB> imageDB_in) {
//    imageDB = imageDB_in;
//}
//
//void Camera::set_textDB(std::shared_ptr<TextDB> textDB_in) {
//    textDB = textDB_in;
//}

void Camera::config() {
    std::string camera_config_path = "resources/rendering.config";
    if (Parser::check_file(camera_config_path)) {
        rapidjson::Document config_doc;
        Parser::ReadJsonFile(camera_config_path, config_doc);
        if (config_doc.HasMember("x_resolution")) CANVAS_WIDTH = config_doc["x_resolution"].GetInt();
        if (config_doc.HasMember("y_resolution")) CANVAS_HEIGHT = config_doc["y_resolution"].GetInt();
        if (config_doc.HasMember("clear_color_r")) clear_color_r = config_doc["clear_color_r"].GetInt();
        if (config_doc.HasMember("clear_color_b")) clear_color_g = config_doc["clear_color_g"].GetInt();
        if (config_doc.HasMember("clear_color_g")) clear_color_b = config_doc["clear_color_b"].GetInt();
        if (config_doc.HasMember("cam_offset_x")) offset.x = config_doc["cam_offset_x"].GetFloat();
        if (config_doc.HasMember("cam_offset_y")) offset.y = config_doc["cam_offset_y"].GetFloat();
        if (config_doc.HasMember("zoom_factor")) {
            Renderer::zoom_factor = config_doc["zoom_factor"].GetFloat();
            zoom_factor = config_doc["zoom_factor"].GetFloat();
        }
        if (config_doc.HasMember("cam_ease_factor")) cam_ease_factor = config_doc["cam_ease_factor"].GetFloat();
        if (config_doc.HasMember("x_scale_actor_flipping_on_movement")) x_scale_actor_flipping_on_movement = config_doc["x_scale_actor_flipping_on_movement"].GetBool();
    }
//    canvas = std::vector<std::vector<char>>(CANVAS_HEIGHT, std::vector<char>(CANVAS_WIDTH));
    Renderer::set_renderer(game_title, CANVAS_WIDTH, CANVAS_HEIGHT, clear_color_r, clear_color_g, clear_color_b);
    cam_top_left_offset = glm::vec2(-(float)(CANVAS_WIDTH)/2, -(float)(CANVAS_HEIGHT)/2) / zoom_factor;
    
}

//void Camera::set_center_pos() {
////    if (curr_scene->player_ptr->actor_ptr == nullptr) center_pos = glm::vec2(0.0f, 0.0f);
////    else center_pos = (glm::vec2)(curr_scene->player_ptr->actor_ptr->transform_position);
////    center_pos = glm::mix(center_pos, curr_scene->player_ptr->actor_ptr->transform_position + offset, cam_ease_factor);
//////    center_pos += offset;
////    center_pos = center_pos;
//    
////    int x_val = center_pos.x - ((CANVAS_WIDTH - 1) / 2);
////    int y_val = center_pos.y - ((CANVAS_HEIGHT - 1) / 2);
////    top_left_corner_pos = glm::ivec2(x_val, y_val);
//}

uint64_t Camera::convert(const glm::ivec2 & pos) {
    return ((int64_t)pos.x << 32) | (uint32_t)pos.y;
}

//char Camera::get_pixel(const glm::ivec2 & pos_in) {
//    if (curr_scene->map.find(convert(pos_in)) == curr_scene->map.end()) {
//        return ' ';
//    }
//    const auto & actor_set = curr_scene->map[convert(pos_in)];
//    std::shared_ptr<Actor> curr_actor = nullptr;
//    int curr_id = -1;
//    for (auto actor_ptr : actor_set) {
//        if (actor_ptr->unique_id > curr_id) {
//            curr_actor = actor_ptr;
//            curr_id = actor_ptr->unique_id;
//        }
//    }
//    assert(curr_actor != nullptr);
//    return curr_actor->view;
//}

// here the world coordinate is in the unit of pixel, the output is also in the unit of pixel
glm::vec2 Camera::to_cam_coordinate(glm::vec2 world_coordinate) {
    return (world_coordinate - center_pos)* 100.0f  - cam_top_left_offset;
}

//void Camera::draw_collision_region() {
//    if (curr_scene->collision_region.region_block_width == 0 || curr_scene->collision_region.region_block_height == 0) return;
//    SDL_SetRenderDrawColor(Renderer::ptr, 255, 255, 0, 255);
//    // first draw vertical grids
//    int left_vertical_index = static_cast<int>(std::floor((center_pos.x - (CANVAS_WIDTH / 2)) / curr_scene->collision_region.region_block_width));
//    int right_vertical_index = static_cast<int>(std::floor((center_pos.x + (CANVAS_WIDTH / 2)) / curr_scene->collision_region.region_block_width));
//    
//    for (int ii = left_vertical_index; ii <= right_vertical_index; ii++) {
//        float curr_vertical_line_x_world = ii * curr_scene->collision_region.region_block_width;
//        glm::vec2 curr_vertical_line_upper_pt_world = glm::vec2(curr_vertical_line_x_world, center_pos.y + (CANVAS_HEIGHT / 2));
//        glm::vec2 curr_vertical_line_upper_pt_cam = to_cam_coordinate(curr_vertical_line_upper_pt_world);
//        glm::vec2 curr_vertical_line_lower_pt_world = glm::vec2(curr_vertical_line_x_world, center_pos.y - (CANVAS_HEIGHT / 2));
//        glm::vec2 curr_vertical_line_lower_pt_cam = to_cam_coordinate(curr_vertical_line_lower_pt_world);
//        SDL_RenderDrawLine(Renderer::ptr, curr_vertical_line_upper_pt_cam.x, curr_vertical_line_upper_pt_cam.y, curr_vertical_line_lower_pt_cam.x, curr_vertical_line_lower_pt_cam.y);
//    }
//    
//    // then draw horizontal grids
//    int upper_horizontal_index = static_cast<int>(std::floor((center_pos.y - (CANVAS_HEIGHT/ 2)) / curr_scene->collision_region.region_block_height));
//    int lower_horizontal_index = static_cast<int>(std::floor((center_pos.y + (CANVAS_HEIGHT / 2)) / curr_scene->collision_region.region_block_height));
//    for (int ii = upper_horizontal_index; ii <= lower_horizontal_index; ii ++) {
//        float curr_horizontal_line_y_world = ii * curr_scene->collision_region.region_block_height;
//        glm::vec2 curr_horizontal_line_left_pt_world = glm::vec2(center_pos.x - (CANVAS_WIDTH / 2), curr_horizontal_line_y_world);
//        glm::vec2 curr_horizontal_line_left_pt_cam = to_cam_coordinate(curr_horizontal_line_left_pt_world);
//        glm::vec2 curr_horizontal_line_right_pt_world = glm::vec2(center_pos.x + (CANVAS_WIDTH / 2), curr_horizontal_line_y_world);
//        glm::vec2 curr_horizontal_line_right_pt_cam = to_cam_coordinate(curr_horizontal_line_right_pt_world);
//        SDL_RenderDrawLine(Renderer::ptr, curr_horizontal_line_left_pt_cam.x, curr_horizontal_line_left_pt_cam.y, curr_horizontal_line_right_pt_cam.x, curr_horizontal_line_right_pt_cam.y);
//    }
//}
//
//SDL_FRect Camera::get_actor_rect(std::shared_ptr<Actor> actor_ptr, float curr_texture_width, float curr_texture_height) {
//    assert(actor_ptr->view_image != nullptr);
//    
//    glm::vec2 scaled_transform_pivot_offset = actor_ptr->transform_pivot_offset;
//    scaled_transform_pivot_offset.x *= glm::abs(actor_ptr->transform_scale.x);
//    scaled_transform_pivot_offset.y *= glm::abs(actor_ptr->transform_scale.y);
//    float offset = 0;
//    if (actor_ptr->velocity != glm::vec2(0, 0) && actor_ptr->movement_bounce_enabled) {
//        offset = -glm::abs(glm::sin(Helper::GetFrameNumber() * 0.15f)) * 10.0f;
//    }
//    glm::vec2 top_left_corner_pixel = (actor_ptr->transform_position - center_pos) * 100.0f - scaled_transform_pivot_offset - cam_top_left_offset;
//    return {top_left_corner_pixel.x, top_left_corner_pixel.y + offset, curr_texture_width * glm::abs(actor_ptr->transform_scale.x), curr_texture_height * glm::abs(actor_ptr->transform_scale.y)};
//}
//
//void Camera::render_health() {
//    if (curr_scene->player_ptr->actor_ptr != nullptr) {
//        if (curr_scene->player_ptr->hp_image != nullptr) {
//            for (int ii = 0; ii < curr_scene->player_ptr->health; ii++) {
//                SDL_FRect destrect = {5.0f + ii * (curr_scene->player_ptr->hp_image_width + 5), 25.0f, curr_scene->player_ptr->hp_image_width, curr_scene->player_ptr->hp_image_height};
//                Helper::SDL_RenderCopy(Renderer::ptr, curr_scene->player_ptr->hp_image, NULL, &destrect);
//            }
//        }
//        std::string hp_text = "Score : " + std::to_string(curr_scene->player_ptr->score);
////        renderer->render_text(hp_text, textDB->font_ptr, 16, {255, 255, 255}, 5, 5);
//    }
//}

//void Camera::set_offset(int offset_x, int offset_y) {
//    offset = glm::ivec2(offset_x, offset_y);
//}

bool Camera::out_of_scope(const SDL_FRect & destrect) {
    float left = zoom_factor * destrect.x;
    float top = zoom_factor * destrect.y;
    float right = zoom_factor * (destrect.x + destrect.w);
    float bottom = zoom_factor * (destrect.y + destrect.h);
    
    if (right < 0 || left > CANVAS_WIDTH || top > CANVAS_HEIGHT || bottom < 0) return true;
    return false;
}

//void Camera::compute_cam_coordinate(glm::ivec2 & cam_start_coordinate, glm::ivec2 & cam_end_coordinate) {
//    int left_vertical_index = static_cast<int>(std::floor((center_pos.x * 100.0f - (CANVAS_WIDTH / 2)) / (zoom_factor * curr_scene->view_image_region.region_block_width)));
//    int right_vertical_index = static_cast<int>(std::floor((center_pos.x * 100.0f + (CANVAS_WIDTH / 2)) / (zoom_factor * curr_scene->view_image_region.region_block_width))) + 1;
//    
//    int upper_horizontal_index = static_cast<int>(std::floor((center_pos.y * 100.0f - (CANVAS_HEIGHT/ 2)) / (zoom_factor * curr_scene->view_image_region.region_block_height)));
//    int lower_horizontal_index = static_cast<int>(std::floor((center_pos.y * 100.0f + (CANVAS_HEIGHT / 2)) / (zoom_factor * curr_scene->view_image_region.region_block_height))) + 1;
//    
//    cam_start_coordinate = glm::ivec2(left_vertical_index, upper_horizontal_index);
//    cam_end_coordinate = glm::ivec2(right_vertical_index, lower_horizontal_index);
//}

void Camera::render_surface(SDL_Surface * surface, int x, int y) {
    SDL_Texture * texture = SDL_CreateTextureFromSurface(Renderer::ptr, surface);
    SDL_FRect dest_frect = {float(x), float(y), float(surface->w), float(surface->h)};
    
    SDL_FreeSurface(surface);
    if (!out_of_scope(dest_frect)) {
        Helper::SDL_RenderCopy(Renderer::ptr, texture, NULL, &dest_frect);
    }
    SDL_DestroyTexture(texture);
}

//void Camera::render_text(const std::string & text, int ii, int num_dialogues) {
//    SDL_RenderSetScale(Renderer::ptr, 1.0f, 1.0f);
//    TTF_SetFontSize(Renderer::font_ptr, 16);
//    SDL_Surface * surface = TTF_RenderText_Solid(renderer->font_ptr, text.c_str(), {255, 255 ,255});
//    int x = 25;
//    int y = renderer->y_resolution - 50 - (num_dialogues - 1 - ii) * 50;
////    int y = 0;
//    render_surface(surface, x, y);
////    renderer->render_surface(surface, 0, 0);
//}

void Camera::DrawText(const std::string & str_content, float x, float y, const std::string & font_name, float font_size, float r, float g, float b, float a) {
    TextDB::txt_requests.emplace_back(str_content, x, y, font_name, font_size, r, g, b, a);
}

void Camera::render_text(const TextRequest & r) {
    SDL_RenderSetScale(Renderer::ptr, 1.0f, 1.0f);
    TTF_Font * font_ptr = TextDB::get_font(r.font_name);
    TTF_SetFontSize(font_ptr, r.font_size);
    SDL_Surface * surface = TTF_RenderText_Solid(font_ptr, r.str_content.c_str(), {(Uint8)r.r, (Uint8)r.g , (Uint8)r.b, (Uint8)r.a});
    render_surface(surface, r.x, r.y);
}

void Camera::render_clear_txt_requests() {
    for (auto & request : TextDB::txt_requests) {
        if (!request.str_content.empty()) render_text(request);
    }
    TextDB::txt_requests.clear();
}

//void Camera::render_dialogue(std::vector<std::shared_ptr<Actor>> & dialogue_list) {
//    for (int ii = 0; ii < dialogue_list.size(); ii++) {
//        std::shared_ptr<Actor> actor_ptr = dialogue_list[ii];
////        render_text(actor_ptr->nearby_dialogue, ii, (int)dialogue_list.size());
//        actor_ptr->play_nearby_dialogue_sfx();
//    }
//    dialogue_list.clear();
//}
//
//void Camera::render() {
//    if (curr_scene->view_image_region.actors.empty()) return;
//    set_center_pos();
//    SDL_RenderSetScale(Renderer::ptr, zoom_factor, zoom_factor);
////    std::vector<std::shared_ptr> actors_in_cam = get_actors_in_cam();
//    glm::ivec2 cam_start_coordinate;
//    glm::ivec2 cam_end_coordinate;
//    compute_cam_coordinate(cam_start_coordinate, cam_end_coordinate);
//    std::vector<std::shared_ptr<Actor>> actors_in_cam = curr_scene->view_image_region.find_actors_within_range(cam_start_coordinate.x, cam_start_coordinate.y, cam_end_coordinate.x, cam_end_coordinate.y);
//    std::sort(actors_in_cam.begin(), actors_in_cam.end(), curr_scene->ActorPtrLess);
//    for (auto actor_ptr : actors_in_cam) {
//        if (actor_ptr->view_image != nullptr) {
////            SDL_FRect destrect = get_actor_rect(actor_ptr); // need to change here
//            SDL_FPoint center = {actor_ptr->transform_pivot_offset.x, actor_ptr->transform_pivot_offset.y};
//            // TODO:: need to deal with scale and flip here, initialize the pivot point as well
//            SDL_RendererFlip flip = SDL_FLIP_NONE;
//            // a potential bug here
////            if (x_scale_actor_flipping_on_movement) {
////                if (actor_ptr->velocity.x < 0) actor_ptr->dynamic_transform_scale.x = -actor_ptr->transform_scale.x;
////                if (actor_ptr->velocity.x > 0) actor_ptr->dynamic_transform_scale.x = actor_ptr->transform_scale.x;
////            }
////            actor_ptr->update_texture_image();
//            
//            
//            SDL_Texture * curr_texture;
//            float curr_texture_width;
//            float curr_texture_height;
//            actor_ptr->get_current_texture(&curr_texture, &curr_texture_width, &curr_texture_height);
//            
//            SDL_FRect destrect = get_actor_rect(actor_ptr, curr_texture_width, curr_texture_height); // if actor is outside camera, then skip rendering
////            if (actor_ptr->view_image_back != nullptr) {
////                if ((actor_ptr->velocity.y < 0) curr_texture
////            }
//            
////            if (!out_of_scope(destrect)) {
//                if (x_scale_actor_flipping_on_movement && actor_ptr->dynamic_transform_scale.x < 0) flip = SDL_FLIP_HORIZONTAL;
//                Helper::SDL_RenderCopyEx(actor_ptr->unique_id, actor_ptr->actor_name, Renderer::ptr, curr_texture, NULL, &destrect, actor_ptr->transform_rotation_degrees, &center, flip);
////            }
//           
//            
//            if (actor_ptr != curr_scene->player_ptr->actor_ptr) {
//                if (actor_ptr->has_collision) {
//                    actor_ptr->velocity = - actor_ptr->velocity;
//                }
//                actor_ptr->colliding_actors_this_frame.clear();
//            }
//            
//            
//            #ifdef DEBUG_COLLIDE
//            if (actor_ptr->is_colliding()) {
//                actor_ptr->compute_collider(actor_ptr->transform_position);
//                SDL_SetRenderDrawColor(Renderer::ptr, 255, 0, 0, 255);
//                glm::vec2 collider_top_left_world = glm::vec2(actor_ptr->collider_left, actor_ptr->collider_top);
//                glm::vec2 collider_top_left_cam = to_cam_coordinate(collider_top_left_world);
//                SDL_FRect collider_rect = {collider_top_left_cam.x, collider_top_left_cam.y, glm::abs(actor_ptr->transform_scale.x) * actor_ptr->box_collider_width.value() * 100.0f, glm::abs(actor_ptr->transform_scale.x) * actor_ptr->box_collider_height.value() * 100.0f};
//                SDL_RenderDrawRectF(Renderer::ptr, &collider_rect);
//            }
//            if (actor_ptr->is_trigger()) {
//                actor_ptr->compute_trigger(actor_ptr->transform_position);
//                SDL_SetRenderDrawColor(Renderer::ptr, 0, 255, 0, 255);
//                glm::vec2 trigger_top_left_world = glm::vec2(actor_ptr->trigger_left, actor_ptr->trigger_top);
//                glm::vec2 trigger_top_left_cam = to_cam_coordinate(trigger_top_left_world);
//                SDL_FRect trigger_rect = {trigger_top_left_cam.x, trigger_top_left_cam.y, glm::abs(actor_ptr->transform_scale.x) * actor_ptr->box_trigger_width.value() * 100.0f, glm::abs(actor_ptr->transform_scale.x) * actor_ptr->box_trigger_height.value() * 100.0f};
//                SDL_RenderDrawRectF(Renderer::ptr, &trigger_rect);
//            }
//            
//            
//            
//            #endif
//        }
//        
//    
//    }
//    
//    #ifdef DEBUG_COLLIDE
//    draw_collision_region();
//    #endif
//    
//    if (curr_scene->player_ptr->actor_ptr != nullptr) curr_scene->player_ptr->actor_ptr->velocity = glm::vec2(0, 0);
//    SDL_RenderSetScale(Renderer::ptr, 1.0f, 1.0f);
//    
//    
//    
//}
//
//void Camera::set_curr_scene(std::shared_ptr<Scene> curr_scene_in) {
//    curr_scene = curr_scene_in;
//    if (curr_scene->player_ptr->actor_ptr != nullptr) center_pos = curr_scene->player_ptr->actor_ptr->transform_position + offset;
//}

void Camera::display() {
    Helper::SDL_RenderPresent(Renderer::ptr);
}

void Camera::SetPosition(float x, float y) {
    center_pos = {x, y};
}

float Camera::GetPositionX() {
    return center_pos.x;
}

float Camera::GetPositionY() {
    return center_pos.y;
}

void Camera::SetZoom(float zoom_factor_in) {
    zoom_factor = zoom_factor_in;
}

float Camera::GetZoom() {
    return zoom_factor;
}
