////
////  Player.h
////  game_engine
////
////  Created by Yutong Zhou on 1/23/26.
////
//
//#ifndef PLAYER_H
//#define PLAYER_H
//
//#include "glm/glm.hpp"
//#include "Actor.h"
//#include <memory>
//#include "SDL2/SDL.h"
//#include "SDL2_mixer/SDL_mixer.h"
//#include "Helper.h"
//#include "AudioHelper.h"
//
//struct Player {
//    std::shared_ptr<Actor> actor_ptr;
////    glm::ivec2 position; // should be removed
//    int health = 3;
//    int score = 0;
//    float player_movement_speed = 0.02f;
//    SDL_Texture * hp_image;
//    float hp_image_width;
//    float hp_image_height;
//    int last_damage_taken_frame = -200;
//    
//    Mix_Chunk * score_sfx_audio = nullptr;
//    
//    Player() = default;
//    
//    void score_up() {
//        score++;
//        if (score_sfx_audio != nullptr) {
//            AudioHelper::Mix_PlayChannel(1, score_sfx_audio, 0);
//        }
//    }
////    Player(glm::ivec2 pos_in, int health_in, int score_in); // this should be updated
//    bool is_cool_down() {
//        return Helper::GetFrameNumber() - 180 < last_damage_taken_frame;
//    }
//    
//    void take_damage() {
//        health--;
//        last_damage_taken_frame = Helper::GetFrameNumber();
//        actor_ptr->take_damage();
//        if (actor_ptr->damage_sfx_audio != nullptr) {
//            AudioHelper::Mix_PlayChannel((Helper::GetFrameNumber()) % 48 + 2, actor_ptr->damage_sfx_audio, 0);
//        }
//    }
//    
//    void play_step_sfx() {
//        if (actor_ptr->step_sfx_audio != nullptr && Helper::GetFrameNumber() % 20 == 0) {
//            AudioHelper::Mix_PlayChannel((Helper::GetFrameNumber()) % 48 + 2, actor_ptr->step_sfx_audio, 0);
//        }
//    }
//    
//};
//#endif
