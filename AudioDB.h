//
//  AudioDB.h
//  game_engine
//
//  Created by Yutong Zhou on 2/7/26.
//

#ifndef AUDIODB_H
#define AUDIODB_H

#include <unordered_map>
#include <string>
#include "SDL2_mixer/SDL_mixer.h"
#include "Parser.h"
#include <iostream>
#include "AudioHelper.h"

struct AudioDB {
    static inline std::unordered_map<std::string, Mix_Chunk *> audio_map;
    static void AudioDB_init();
    static Mix_Chunk * load_audio(const std::string & audio_name);
    static Mix_Chunk * get_audio(const std::string & audio_name);
//    void config(const std::string & intro_bgm_name);
    static inline std::string audio_type;
    static void check_audio_type(const std::string & intro_bgm_name);
    
    static void Play(int channel, const std::string & clip_name, bool does_loop);
    static void Halt(int channel);
    static void SetVolume(int channel, float volume);
    
    
    
//    bool is_intro = false;
//    Mix_Chunk * intro_bgm;
//    void intro_bgm_begin();
//    void intro_bgm_end();
//    
//    bool is_gameplay = false;
//    Mix_Chunk * gameplay_audio;
//    void gameplay_audio_begin();
//    void gameplay_audio_end();
//    
//    bool is_game_over_good_audio = false;
//    Mix_Chunk * game_over_good_audio;
//    void gameover_good_audio_begin();
//    void gameover_good_audio_end();
//    
//    bool is_game_over_bad_audio = false;
//    Mix_Chunk * game_over_bad_audio;
//    void gameover_bad_audio_begin();
//    void gameover_bad_audio_end();
    
    
};

#endif
