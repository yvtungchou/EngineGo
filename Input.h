//
//  Input.h
//  game_engine
//
//  Created by Yutong Zhou on 2/16/26.
//
#ifndef INPUT_H
#define INPUT_H

#include "SDL2/SDL.h"
#include <unordered_map>
#include <vector>
#include <cassert>
#include <algorithm>
#include <unordered_set>
#include "glm/glm.hpp"
#include <string>

enum INPUT_STATE { INPUT_STATE_UP, INPUT_STATE_JUST_BECAME_DOWN, INPUT_STATE_DOWN, INPUT_STATE_JUST_BECAME_UP };

class Input
{
public:
//    static void Init(); // Call before main loop begins.
    static void initialize();
    static void ProcessEvent(const SDL_Event & e); // Call every frame at start of event loop.
    static void refresh();

    static bool GetKey(const std::string & keystring);
    static bool GetKeyDown(const std::string & keystring);
    static bool GetKeyUp(const std::string & keystring);
    
    static glm::vec2 GetMousePosition();
    static bool GetMouseButton(int ButtonNum);
    static bool GetMouseButtonUp(int ButtonNum);
    static bool GetMouseButtonDown(int ButtonNum);
    static float GetMouseScrollDelta();
    static void HideCursor();
    static void ShowCursor();
    

private:
    static inline std::unordered_map<SDL_Scancode, INPUT_STATE> keyboard_states;
    static inline std::unordered_map<int, INPUT_STATE> button_states;
    static inline std::unordered_set<SDL_Scancode> just_became_down_scancodes;
    static inline std::unordered_set<SDL_Scancode> just_became_up_scancodes;
    static inline std::unordered_set<int> just_became_down_button;
    static inline std::unordered_set<int> just_became_up_button;
    static inline glm::vec2 mouse_pos;
    static inline float precise_y = 0;
};

#endif
