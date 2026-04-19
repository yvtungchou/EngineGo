////
////  CollisionRegion.h
////  game_engine
////
////  Created by Yutong Zhou on 2/21/26.
////
//
//#ifndef COLLISIONREGION_H
//#define COLLISIONREGION_H
//
//#include <unordered_map>
//#include "Actor.h"
//#include "glm/glm.hpp"
//#include <memory>
//#include <vector>
//#include <unordered_set>
//
//enum class Type {COLLIDE, TRIGGER, VIEW};
//
//struct Region {
//    std::vector<glm::ivec2> cell_offset = {
//        glm::ivec2(0, 0),
//        glm::ivec2(0, 1),
//        glm::ivec2(0, -1),
//        glm::ivec2(1, 0),
//        glm::ivec2(-1, 0),
//        glm::ivec2(1, 1),
//        glm::ivec2(1, -1),
//        glm::ivec2(-1, 1),
//        glm::ivec2(-1, -1)
//    };
//    
//    std::unordered_map<uint64_t, std::unordered_set<std::shared_ptr<Actor>>> map;
//    std::vector<std::shared_ptr<Actor>> actors;
//    float region_block_width = 0.0f;
//    float region_block_height = 0.0f;
//    Type type = Type::COLLIDE;
//    
//    void set_region_area(float width_in, float height_in) {
//        region_block_width = width_in;
//        region_block_height = height_in;
//    }
//    
//    glm::ivec2 get_region_coordinate(const glm::vec2 & pos_pixel) {
//        int x = static_cast<int>(std::floor(pos_pixel.x / region_block_width));
//        int y = static_cast<int>(std::floor(pos_pixel.y / region_block_height));
//        return glm::ivec2(x, y);
//    }
//    
//    uint64_t convert(const glm::ivec2 & coordinate) {
//        return ((int64_t)coordinate.x << 32) | (uint32_t)coordinate.y;
//    }
//    
////    std::vector<std::shared_ptr<Actor>> find_actors_within_range(int start_coordinate_x, int start_coordinate_y, int end_coordinate_x, int end_coordinate_y) {
////        std::unordered_set<std::shared_ptr<Actor>> actors_set;
////        for (int ii = start_coordinate_x; ii <= end_coordinate_x; ii++) {
////            for (int jj = start_coordinate_y; jj <= end_coordinate_y; jj++) {
////                glm::ivec2 curr_coordinate = {ii, jj};
////                auto map_it = map.find(convert(curr_coordinate));
////                if (map_it != map.end()) {
////                    actors_set.insert(map_it->second.begin(), map_it->second.end());
////                }
////            }
////        }
////        return std::vector(actors_set.begin(), actors_set.end());
////    }
//    
////    std::vector<std::shared_ptr<Actor>> find_adjacent_actors(std::shared_ptr<Actor> actor_ptr, const glm::vec2 & pos) {
////        std::unordered_set<std::shared_ptr<Actor>> actors_set;
////        
////        if (region_block_width == 0 || region_block_height == 0) return std::vector<std::shared_ptr<Actor>>();
////        
////        glm::ivec2 coordinate_top_left;
////        glm::ivec2 coordinate_top_right;
////        glm::ivec2 coordinate_bottom_left;
////        glm::ivec2 coordinate_bottom_right;
////        
////        get_coordinates(actor_ptr, pos, coordinate_top_left, coordinate_top_right, coordinate_bottom_left, coordinate_bottom_right);
////        
////        std::vector<glm::ivec2> coordinates = {coordinate_top_left, coordinate_top_right, coordinate_bottom_left, coordinate_bottom_right};
////        
////        std::unordered_set<uint64_t> already_probed_coordinates;
////        
////        for (int ii = 0; ii < coordinates.size(); ii++) {
////            glm::ivec2 curr_center = coordinates[ii];
////            for (int jj = 0; jj < cell_offset.size(); jj++) {
////                glm::ivec2 curr_coordinate = curr_center + cell_offset[jj];
////                if (already_probed_coordinates.find(convert(curr_coordinate)) != already_probed_coordinates.end()) continue;
////                auto map_it = map.find(convert(curr_coordinate));
////                if (map_it != map.end()) {
////                    actors_set.insert(map_it->second.begin(), map_it->second.end());
////                }
////                already_probed_coordinates.insert(convert(curr_coordinate));
////            }
////        }
////        
////        return std::vector(actors_set.begin(), actors_set.end());
////        
////    }
//    
////    void update_new_pos(std::shared_ptr<Actor> actor_ptr, const glm::vec2 & pos) {
////        glm::ivec2 coordinate_top_left;
////        glm::ivec2 coordinate_top_right;
////        glm::ivec2 coordinate_bottom_left;
////        glm::ivec2 coordinate_bottom_right;
////        
////        get_coordinates(actor_ptr, pos, coordinate_top_left, coordinate_top_right, coordinate_bottom_left, coordinate_bottom_right);
////        
//////        std::cout << "inserting  coordinates:" << std::endl;
//////        std::cout << "top_left =(" << coordinate_top_left.x << ", " << coordinate_top_left.y << ")" << std::endl;
//////        std::cout << "top_right =(" << coordinate_top_right.x << ", " << coordinate_top_right.y << ")" << std::endl;
//////        std::cout << "bottom_left =(" << coordinate_bottom_left.x << ", " << coordinate_bottom_left.y << ")" << std::endl;
//////        std::cout << "coordinate_bottom_right =(" << coordinate_bottom_right.x << ", " << coordinate_bottom_right.y << ")" << std::endl;
////        
////        map[convert(coordinate_top_left)].insert(actor_ptr);
////        map[convert(coordinate_top_right)].insert(actor_ptr);
////        map[convert(coordinate_bottom_left)].insert(actor_ptr);
////        map[convert(coordinate_bottom_right)].insert(actor_ptr);
////    }
//    
////    void get_coordinates(std::shared_ptr<Actor> actor_ptr, const glm::vec2 & pos, glm::ivec2 & coordinate_top_left, glm::ivec2 & coordinate_top_right, glm::ivec2 & coordinate_bottom_left, glm::ivec2 & coordinate_bottom_right) {
////        glm::vec2 top_left_corner;
////        glm::vec2 top_right_corner;
////        glm::vec2 bottom_left_corner;
////        glm::vec2 bottom_right_corner;
////        
////        if (type == Type::COLLIDE) {
////            actor_ptr->compute_collider(pos);
////            top_left_corner = glm::vec2(actor_ptr->collider_left, actor_ptr->collider_top);
////            top_right_corner = glm::vec2(actor_ptr->collider_right, actor_ptr->collider_top);
////            bottom_left_corner = glm::vec2(actor_ptr->collider_left, actor_ptr->collider_bottom);
////            bottom_right_corner = glm::vec2(actor_ptr->collider_right, actor_ptr->collider_bottom);
////        }
////        
////        if (type == Type::TRIGGER) {
////            actor_ptr->compute_trigger(pos);
////            top_left_corner = glm::vec2(actor_ptr->trigger_left, actor_ptr->trigger_top);
////            top_right_corner = glm::vec2(actor_ptr->trigger_right, actor_ptr->trigger_top);
////            bottom_left_corner = glm::vec2(actor_ptr->trigger_left, actor_ptr->trigger_bottom);
////            bottom_right_corner = glm::vec2(actor_ptr->trigger_right, actor_ptr->trigger_bottom);
////        }
////        if (type == Type::VIEW) {
////            glm::vec2 scaled_transform_pivot_offset = actor_ptr->transform_pivot_offset;
////            scaled_transform_pivot_offset.x *= glm::abs(actor_ptr->transform_scale.x);
////            scaled_transform_pivot_offset.y *= glm::abs(actor_ptr->transform_scale.y);
////            float offset = 0;
////            if (actor_ptr->velocity != glm::vec2(0, 0) && actor_ptr->movement_bounce_enabled) {
////                offset = -glm::abs(glm::sin(Helper::GetFrameNumber() * 0.15f)) * 10.0f;
////            }
////            
////            top_left_corner = pos * 100.0f - scaled_transform_pivot_offset;
////            top_right_corner = top_left_corner + glm::vec2(glm::abs(actor_ptr->transform_scale.x) * actor_ptr->view_image_max_width, 0);
////            bottom_left_corner = top_left_corner + glm::vec2(0, glm::abs(actor_ptr->transform_scale.y) * actor_ptr->view_image_max_height);
////            bottom_right_corner = top_left_corner + glm::vec2(glm::abs(actor_ptr->transform_scale.x) * actor_ptr->view_image_max_width, glm::abs(actor_ptr->transform_scale.y) * actor_ptr->view_image_max_height);
////        }
////        
////        coordinate_top_left = get_region_coordinate(top_left_corner);
////        coordinate_top_right = get_region_coordinate(top_right_corner);
////        coordinate_bottom_left = get_region_coordinate(bottom_left_corner);
////        coordinate_bottom_right = get_region_coordinate(bottom_right_corner);
////    }
//    
////    void remove_old_pos(std::shared_ptr<Actor> actor_ptr, const glm::vec2 & old_pos) {
////        
////        glm::ivec2 coordinate_top_left;
////        glm::ivec2 coordinate_top_right;
////        glm::ivec2 coordinate_bottom_left;
////        glm::ivec2 coordinate_bottom_right;
////        
////        get_coordinates(actor_ptr, old_pos, coordinate_top_left, coordinate_top_right, coordinate_bottom_left, coordinate_bottom_right);
////        
//////        std::cout << "removing  coordinates:" << std::endl;
//////        std::cout << "top_left =(" << coordinate_top_left.x << ", " << coordinate_top_left.y << ")" << std::endl;
//////        std::cout << "top_right =(" << coordinate_top_right.x << ", " << coordinate_top_right.y << ")" << std::endl;
//////        std::cout << "bottom_left =(" << coordinate_bottom_left.x << ", " << coordinate_bottom_left.y << ")" << std::endl;
//////        std::cout << "coordinate_bottom_right =(" << coordinate_bottom_right.x << ", " << coordinate_bottom_right.y << ")" << std::endl;
////        
////        auto map_it_top_left = map.find(convert(coordinate_top_left));
////        auto map_it_top_right = map.find(convert(coordinate_top_right));
////        auto map_it_bottom_left = map.find(convert(coordinate_bottom_left));
////        auto map_it_bottom_right = map.find(convert(coordinate_bottom_right));
////        
////        
////        assert(map_it_top_left != map.end()); // old position must exist in the tracker
////        assert(map_it_top_right != map.end());
////        assert(map_it_bottom_left != map.end());
////        assert(map_it_bottom_right != map.end());
////        
////        auto set_it_top_left = map_it_top_left->second.find(actor_ptr);
////        map_it_top_left->second.erase(set_it_top_left);
////        
////        auto set_it_top_right = map_it_top_right->second.find(actor_ptr);
////        if (set_it_top_right != map_it_top_right->second.end()) map_it_top_right->second.erase(set_it_top_right);
////        
////        auto set_it_bottom_left = map_it_bottom_left->second.find(actor_ptr);
////        if (set_it_bottom_left != map_it_bottom_left->second.end()) map_it_bottom_left->second.erase(set_it_bottom_left);
////        
////        auto set_it_bottom_right = map_it_bottom_right->second.find(actor_ptr);
////        if (set_it_bottom_right != map_it_bottom_right->second.end()) map_it_bottom_right->second.erase(set_it_bottom_right);
////    }
//    
////    bool in_same_regions(const glm::vec2 & old_pos, const glm::vec2 & curr_pos) {
////        
////    }
//
////    void update_map(std::shared_ptr<Actor> actor_ptr, const glm::vec2 & old_pos, const glm::vec2 & curr_pos) {
//////        if (in_same_regions(old_pos, curr_pos)) return;
//////        if (old_pos == curr_pos) return;
//////        std::cout << "removing position (" << old_pos.x << ", " << old_pos.y << "), inserting position (" << curr_pos.x  << ", " << curr_pos.y << ")"<< std::endl;
//////        remove_old_pos(actor_ptr, old_pos);
//////        update_new_pos(actor_ptr, curr_pos);
////        
////        glm::ivec2 coordinate_top_left_old;
////        glm::ivec2 coordinate_top_right_old;
////        glm::ivec2 coordinate_bottom_left_old;
////        glm::ivec2 coordinate_bottom_right_old;
////        
////        get_coordinates(actor_ptr, old_pos, coordinate_top_left_old, coordinate_top_right_old, coordinate_bottom_left_old, coordinate_bottom_right_old);
////        
////        glm::ivec2 coordinate_top_left_new; 
////        glm::ivec2 coordinate_top_right_new;
////        glm::ivec2 coordinate_bottom_left_new;
////        glm::ivec2 coordinate_bottom_right_new;
////        
////        get_coordinates(actor_ptr, curr_pos, coordinate_top_left_new, coordinate_top_right_new, coordinate_bottom_left_new, coordinate_bottom_right_new);
////        
////        std::unordered_set<glm::ivec2> old_coordinates = {coordinate_top_left_old, coordinate_top_right_old, coordinate_bottom_left_old, coordinate_bottom_right_old};
////        
////        std::unordered_set<glm::ivec2> new_coordinates = {coordinate_top_left_new, coordinate_top_right_new, coordinate_bottom_left_new, coordinate_bottom_right_new};
////        
////        // first remove old pos
////        for (const auto & curr_old_coordinate : old_coordinates) {
////            if (new_coordinates.find(curr_old_coordinate) == new_coordinates.end()) {
////                auto map_it = map.find(convert(curr_old_coordinate));
////                assert(map_it != map.end());
////                map_it->second.erase(actor_ptr);
////                if (map_it->second.empty()) map.erase(map_it);
////            }
////        }
////        
////        // then update new pos
////        for (const auto & curr_new_coordinate : new_coordinates) {
////            if (old_coordinates.find(curr_new_coordinate) == old_coordinates.end()) {
////                map[convert(curr_new_coordinate)].insert(actor_ptr);
////            }
////        }
////    }
////    
////    void initialize_map() { 
////        for (int ii = 0; ii < actors.size(); ii++) {
////            std::shared_ptr<Actor> curr_actor = actors[ii];
////            if (type == Type::COLLIDE) assert(curr_actor->is_colliding());
////            if (type == Type::TRIGGER) assert(curr_actor->is_trigger());
////            update_new_pos(curr_actor, curr_actor->transform_position);
////        }
////    }
////    
//};
//#endif
