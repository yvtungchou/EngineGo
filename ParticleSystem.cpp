//
//  ParticleSystem.cpp
//  game_engine
//
//  Created by Yutong Zhou on 3/28/26.
//

#include "ParticleSystem.h"
#include "ImageDB.h"
//ParticleSystem::ParticleSystem() {
//    
//}

void ParticleSystem::OnStart() {
    ImageDB::create_default_particle_texture_with_name(image);
    emit_angle_distribution = RandomEngine(emit_angle_min, emit_angle_max, 298);
    emit_radius_distribution = RandomEngine(emit_radius_min, emit_radius_max, 404);
    rotation_distribution = RandomEngine(rotation_min, rotation_max, 440);
    scale_distribution = RandomEngine(start_scale_min, start_scale_max, 494);
    speed_distribution = RandomEngine(start_speed_min, start_speed_max, 498);
    rotation_speed_distribution = RandomEngine(rotation_speed_min, rotation_speed_max, 305);
}

void ParticleSystem::generate_burst() {
    if (!emission_allowed) return;
    Burst();
}    

void ParticleSystem::Burst() {
    if (burst_quantity < 1) burst_quantity = 1;
//    if (num_bursts >= burst_quantity) {
//        local_frame_number++;
//        return;
//    }
    if (frames_between_bursts < 1) frames_between_bursts = 1;
    if (local_frame_number % frames_between_bursts != 0) {
//        local_frame_number++;
        return;
    }
    if (duration_frames < 1) duration_frames = 1;
    
//    int free_list_size = free_list.size();
    
    int diff = burst_quantity - (int)free_list.size();
    int prev_particle_list_size = (int)particle.pos.size();
    auto stop_it = std::next(free_list.begin(), std::min(burst_quantity, (int)free_list.size()));
    
    //update pos
    for (auto it = free_list.begin(); it != stop_it; it++) {
        int idx = *it;
        float angle_radians = glm::radians(emit_angle_distribution.Sample());
        float radius = emit_radius_distribution.Sample();
        
        float cos_angle = glm::cos(angle_radians);
        float sin_angle = glm::sin(angle_radians);
        
        glm::vec2 starting_pos = glm::vec2(cos_angle * radius, sin_angle * radius) + glm::vec2(x, y);
        particle.pos[idx] = starting_pos;
        
        float speed = speed_distribution.Sample();
        particle.velocity[idx] = glm::vec2(cos_angle * speed, sin_angle * speed);
        
    }
        
    // update scale
    for (auto it = free_list.begin(); it != stop_it; it++) {
        int idx = *it;
        particle.initial_scale[idx] = scale_distribution.Sample();
        particle.scale[idx] = particle.initial_scale[idx];
    }
        
    // update rgba
    for (auto it = free_list.begin(); it != stop_it; it++) {
        int idx = *it;
        particle.r[idx] = start_color_r;
    }
    for (auto it = free_list.begin(); it != stop_it; it++) {
        int idx = *it;
        particle.g[idx] = start_color_g;
    }
    for (auto it = free_list.begin(); it != stop_it; it++) {
        int idx = *it;
        particle.b[idx] = start_color_b;
    }
    for (auto it = free_list.begin(); it != stop_it; it++) {
        int idx = *it;
        particle.a[idx] = start_color_a;
    }
        
//        //update rotation_speed
//    for (auto it = free_list.begin(); it != stop_it; it++) {
//        int idx = *it;
//        particle.rotation_speed[idx] = rotation_speed_distribution.Sample();
//    }
        
        //update is_active
    for (auto it = free_list.begin(); it != stop_it; it++) {
        int idx = *it;
        assert(particle.is_active[idx] == false);
        particle.is_active[idx] = true;
    }
        
        //update start_frame
    for (auto it = free_list.begin(); it != stop_it; it++) {
        int idx = *it;
        particle.start_frame[idx] = local_frame_number;
    }
        
    // after filling all the spaces listed in the free_space, empty free_list
    free_list.erase(free_list.begin(), stop_it);
        
    // fill the rest of the gap
    if (diff > 0) {
        int resize_quantity = (int)particle.pos.size() + diff;
        particle.pos.resize(resize_quantity);
        particle.rotation_degrees.resize(resize_quantity);
        particle.initial_scale.resize(resize_quantity);
        particle.scale.resize(resize_quantity);
        particle.r.resize(resize_quantity, start_color_r);
        particle.g.resize(resize_quantity, start_color_g);
        particle.b.resize(resize_quantity, start_color_b);
        particle.a.resize(resize_quantity, start_color_a);
        particle.velocity.resize(resize_quantity);
        particle.rotation_speed.resize(resize_quantity);
        particle.is_active.resize(resize_quantity, true);
        particle.start_frame.resize(resize_quantity, local_frame_number);
        //update pos
        for (int idx = prev_particle_list_size; idx < resize_quantity; idx++) {
            float angle_radians = glm::radians(emit_angle_distribution.Sample());
            float radius = emit_radius_distribution.Sample();
            
            float cos_angle = glm::cos(angle_radians);
            float sin_angle = glm::sin(angle_radians);
            
            glm::vec2 starting_pos = glm::vec2(cos_angle * radius, sin_angle * radius) + glm::vec2(x, y);
            particle.pos[idx] = starting_pos;
            
            float speed = speed_distribution.Sample();
            particle.velocity[idx] = glm::vec2(cos_angle * speed, sin_angle * speed);
        }
        
        // update scale
        for (int idx = prev_particle_list_size; idx < resize_quantity; idx++) {
            particle.initial_scale[idx] = scale_distribution.Sample();
            particle.scale[idx] = particle.initial_scale[idx];
        }
        
        //update rgba
        for (int idx = prev_particle_list_size; idx < resize_quantity; idx++) {
            particle.r[idx] = start_color_r;
        }
        for (int idx = prev_particle_list_size; idx < resize_quantity; idx++) {
            particle.g[idx] = start_color_g;
        }
        for (int idx = prev_particle_list_size; idx < resize_quantity; idx++) {
            particle.b[idx] = start_color_b;
        }
        for (int idx = prev_particle_list_size; idx < resize_quantity; idx++) {
            particle.a[idx] = start_color_a;
        }
        
//        //update speed
//        for (int idx = prev_particle_list_size; idx < resize_quantity; idx++) {
//            particle.speed[idx] = speed_distribution.Sample();
//        }
        
        //update rotation_speed
        for (int idx = prev_particle_list_size; idx < resize_quantity; idx++) {
            particle.rotation_speed[idx] = rotation_speed_distribution.Sample();
        }
        
        //update is_active
        for (int idx = prev_particle_list_size; idx < resize_quantity; idx++) {
            particle.is_active[idx] = true;
        }
        
        //update start_frame
        for (int idx = prev_particle_list_size; idx < resize_quantity; idx++) {
            particle.start_frame[idx] = local_frame_number;
        }
    }
    
//    for (int ii = 0; ii < burst_quantity; ii++) {
////        float angle_radians = glm::radians(emit_angle_distribution.Sample());
////        float radius = emit_radius_distribution.Sample();
////        
////        float cos_angle = glm::cos(angle_radians);
////        float sin_angle = glm::sin(angle_radians);
////        
////        glm::vec2 starting_pos = glm::vec2(cos_angle * radius, sin_angle * radius) + glm::vec2(x, y);
//        
////        float scale = scale_distribution.Sample();
//        float rotation_degrees = rotation_distribution.Sample();
//        
//        float speed = speed_distribution.Sample();
//        float rotation_speed = rotation_speed_distribution.Sample();
//        
////        particle_list.emplace_back(starting_pos, rotation_degrees, scale, start_color_r, start_color_g, start_color_b, start_color_a, speed, rotation_speed, local_frame_number);
//    }
//    local_frame_number++;
}

void ParticleSystem::render_particles() {
    for (int ii = 0; ii < particle.pos.size(); ii++) {
        if (!particle.is_active[ii]) continue;
        ImageDB::DrawEx(image, particle.pos[ii].x, particle.pos[ii].y, particle.rotation_degrees[ii], particle.scale[ii], particle.scale[ii], 0.5f, 0.5f, particle.r[ii], particle.g[ii], particle.b[ii], particle.a[ii], sorting_order);
    }
}

void ParticleSystem::check_active() {
    for (int ii = 0; ii < particle.pos.size(); ii++) {
        int frames_particle_has_been_alive = local_frame_number - particle.start_frame[ii];
        if (frames_particle_has_been_alive >= duration_frames) {
            particle.is_active[ii] = false;
            free_list.insert(ii);
        }
    }
}

void ParticleSystem::update_particles() {
    // apply gravity to velocity and apply drag factor to velocity
    for (int ii = 0; ii < particle.pos.size(); ii++) {
        if (particle.is_active[ii]) {
            particle.velocity[ii].x += gravity_scale_x;
            particle.velocity[ii].y += gravity_scale_y;
            
            particle.velocity[ii].x *= drag_factor;
            particle.velocity[ii].y *= drag_factor;
         }
    }
    
    // apply angular drag velocity
    for (int ii = 0; ii < particle.pos.size(); ii++) {
        if (particle.is_active[ii]) {
            particle.rotation_speed[ii] *= angular_drag_factor;
        }
    }
    
    // apply velocities to position and rotation
    for (int ii = 0; ii < particle.pos.size(); ii++) {
        if (particle.is_active[ii]) {
            particle.pos[ii] += particle.velocity[ii];
        }
    }
    for (int ii = 0; ii < particle.pos.size(); ii++) {
        if (particle.is_active[ii]) {
            particle.rotation_degrees[ii] += particle.rotation_speed[ii];
        }
    }
    
    if (end_scale != -1.0f) {
        for (int ii = 0; ii < particle.pos.size(); ii++) {
            int frames_particle_has_been_alive = local_frame_number - particle.start_frame[ii];
            float progress = static_cast<float>(frames_particle_has_been_alive) / duration_frames;
            particle.scale[ii] = glm::mix(particle.initial_scale[ii], end_scale, progress);
        }
    }
    
    if (end_color_r >= 0 && end_color_r <= 255) {
        for (int ii = 0; ii < particle.pos.size(); ii++) {
            int frames_particle_has_been_alive = local_frame_number - particle.start_frame[ii];
            float progress = static_cast<float>(frames_particle_has_been_alive) / duration_frames;
            particle.r[ii] = glm::mix(start_color_r, (Uint8)end_color_r, progress);
        }
    }
    
    if (end_color_g >= 0 && end_color_g <= 255) {
        for (int ii = 0; ii < particle.pos.size(); ii++) {
            int frames_particle_has_been_alive = local_frame_number - particle.start_frame[ii];
            float progress = static_cast<float>(frames_particle_has_been_alive) / duration_frames;
            particle.g[ii] = glm::mix(start_color_g, (Uint8)end_color_g, progress);
        }
    }
    
    if (end_color_b >= 0 && end_color_b <= 255) {
        for (int ii = 0; ii < particle.pos.size(); ii++) {
            int frames_particle_has_been_alive = local_frame_number - particle.start_frame[ii];
            float progress = static_cast<float>(frames_particle_has_been_alive) / duration_frames;
            particle.b[ii] = glm::mix(start_color_b, (Uint8)end_color_b, progress);
        }
    }
    
    if (end_color_a >= 0 && end_color_a <= 255) {
        for (int ii = 0; ii < particle.pos.size(); ii++) {
            int frames_particle_has_been_alive = local_frame_number - particle.start_frame[ii];
            float progress = static_cast<float>(frames_particle_has_been_alive) / duration_frames;
            particle.a[ii] = glm::mix(start_color_a, (Uint8)end_color_a, progress);
        }
    }
}

void ParticleSystem::OnUpdate() {
    
    generate_burst();
    check_active();
    update_particles();
    render_particles();
    local_frame_number++;
}

void ParticleSystem::OnLateUpdate() {
    
}

void ParticleSystem::OnDestroy() {
    
}

void ParticleSystem::Stop() {
    emission_allowed = false;
}

void ParticleSystem::Play() {
    emission_allowed = true;
}

