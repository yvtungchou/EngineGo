//
//  AudioDB.cpp
//  game_engine
//
//  Created by Yutong Zhou on 2/7/26.
//

#include "AudioDB.h"

void AudioDB::AudioDB_init() {
    AudioHelper::Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);
    AudioHelper::Mix_AllocateChannels(50);
}

void AudioDB::check_audio_type(const std::string & intro_bgm_name) {
    std::string intro_bgm_path_wav = "resources/audio/" + intro_bgm_name + ".wav";
    if (Parser::check_file(intro_bgm_path_wav)) {
        audio_type = ".wav";
        return;
    }
    std::string intro_bgm_path_ogg = "resources/audio/" + intro_bgm_name + ".ogg";
    if (Parser::check_file(intro_bgm_path_ogg)) {
        audio_type = ".ogg";
        return;
    }
    std::cout << "error: failed to play audio clip " << intro_bgm_name;
    exit(0);
}

Mix_Chunk * AudioDB::load_audio(const std::string & audio_name) {
    check_audio_type(audio_name);
    std::string intro_bgm_path = "resources/audio/" + audio_name + audio_type;
    return AudioHelper::Mix_LoadWAV(intro_bgm_path.c_str());
}

Mix_Chunk * AudioDB::get_audio(const std::string &audio_name) {
    if (audio_map.find(audio_name) != audio_map.end()) return audio_map[audio_name];
    return audio_map[audio_name] = load_audio(audio_name);
}

void AudioDB::Play(int channel, const std::string & clip_name, bool does_loop) {
    Mix_Chunk * clip = get_audio(clip_name);
    int loop_indicator = 0;
    if (does_loop) loop_indicator = -1;
    AudioHelper::Mix_PlayChannel(channel, clip, loop_indicator);
}

void AudioDB::Halt(int channel) {
    AudioHelper::Mix_HaltChannel(channel);
}

void AudioDB::SetVolume(int channel, float volume) {
    AudioHelper::Mix_Volume(channel, volume);
}

//
//void AudioDB::config(const std::string & intro_bgm_name) {
//    is_intro = true;
//    intro_bgm = get_audio(intro_bgm_name);
//}
//
//void AudioDB::intro_bgm_begin() {
//    if (is_intro) {
//        AudioHelper::Mix_PlayChannel(0, intro_bgm, -1);
//    }
//}
//
//void AudioDB::intro_bgm_end() {
//    if (is_intro) {
//        AudioHelper::Mix_HaltChannel(0);
//    }
//}
//
//void AudioDB::gameplay_audio_begin() {
//    if (is_gameplay) {
//        AudioHelper::Mix_PlayChannel(0, gameplay_audio, -1);
//    }
//}
//void AudioDB::gameplay_audio_end() {
//    if (is_gameplay) {
//        AudioHelper::Mix_HaltChannel(0);
//    }
//}
//
//void AudioDB::gameover_good_audio_begin() {
//    if (is_game_over_good_audio) {
//        AudioHelper::Mix_PlayChannel(0, game_over_good_audio, 0);
//    }
//}
//void AudioDB::gameover_good_audio_end() {
//    if (is_game_over_good_audio) {
//        AudioHelper::Mix_HaltChannel(0);
//    }
//}
//
//void AudioDB::gameover_bad_audio_begin() {
//    if (is_game_over_bad_audio) {
//        AudioHelper::Mix_PlayChannel(0, game_over_bad_audio, 0);
//    }
//}
//void AudioDB::gameover_bad_audio_end() {
//    if (is_game_over_bad_audio) {
//        AudioHelper::Mix_HaltChannel(0);
//    }
//}
