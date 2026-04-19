//
//  Input.cpp
//  game_engine
//
//  Created by Yutong Zhou on 2/16/26.
//

#include "Input.h"

std::unordered_map<std::string, SDL_Scancode> __keycode_to_scancode = {
    // Directional (arrow) Keys
    {"up", SDL_SCANCODE_UP},
    {"down", SDL_SCANCODE_DOWN},
    {"right", SDL_SCANCODE_RIGHT},
    {"left", SDL_SCANCODE_LEFT},

    // Misc Keys
    {"escape", SDL_SCANCODE_ESCAPE},

    // Modifier Keys
    {"lshift", SDL_SCANCODE_LSHIFT},
    {"rshift", SDL_SCANCODE_RSHIFT},
    {"lctrl", SDL_SCANCODE_LCTRL},
    {"rctrl", SDL_SCANCODE_RCTRL},
    {"lalt", SDL_SCANCODE_LALT},
    {"ralt", SDL_SCANCODE_RALT},

    // Editing Keys
    {"tab", SDL_SCANCODE_TAB},
    {"return", SDL_SCANCODE_RETURN},
    {"enter", SDL_SCANCODE_RETURN},
    {"backspace", SDL_SCANCODE_BACKSPACE},
    {"delete", SDL_SCANCODE_DELETE},
    {"insert", SDL_SCANCODE_INSERT},

    // Character Keys
    {"space", SDL_SCANCODE_SPACE},
    {"a", SDL_SCANCODE_A},
    {"b", SDL_SCANCODE_B},
    {"c", SDL_SCANCODE_C},
    {"d", SDL_SCANCODE_D},
    {"e", SDL_SCANCODE_E},
    {"f", SDL_SCANCODE_F},
    {"g", SDL_SCANCODE_G},
    {"h", SDL_SCANCODE_H},
    {"i", SDL_SCANCODE_I},
    {"j", SDL_SCANCODE_J},
    {"k", SDL_SCANCODE_K},
    {"l", SDL_SCANCODE_L},
    {"m", SDL_SCANCODE_M},
    {"n", SDL_SCANCODE_N},
    {"o", SDL_SCANCODE_O},
    {"p", SDL_SCANCODE_P},
    {"q", SDL_SCANCODE_Q},
    {"r", SDL_SCANCODE_R},
    {"s", SDL_SCANCODE_S},
    {"t", SDL_SCANCODE_T},
    {"u", SDL_SCANCODE_U},
    {"v", SDL_SCANCODE_V},
    {"w", SDL_SCANCODE_W},
    {"x", SDL_SCANCODE_X},
    {"y", SDL_SCANCODE_Y},
    {"z", SDL_SCANCODE_Z},
    {"0", SDL_SCANCODE_0},
    {"1", SDL_SCANCODE_1},
    {"2", SDL_SCANCODE_2},
    {"3", SDL_SCANCODE_3},
    {"4", SDL_SCANCODE_4},
    {"5", SDL_SCANCODE_5},
    {"6", SDL_SCANCODE_6},
    {"7", SDL_SCANCODE_7},
    {"8", SDL_SCANCODE_8},
    {"9", SDL_SCANCODE_9},
    {"/", SDL_SCANCODE_SLASH},
    {";", SDL_SCANCODE_SEMICOLON},
    {"=", SDL_SCANCODE_EQUALS},
    {"-", SDL_SCANCODE_MINUS},
    {".", SDL_SCANCODE_PERIOD},
    {",", SDL_SCANCODE_COMMA},
    {"[", SDL_SCANCODE_LEFTBRACKET},
    {"]", SDL_SCANCODE_RIGHTBRACKET},
    {"\\", SDL_SCANCODE_BACKSLASH},
    {"'", SDL_SCANCODE_APOSTROPHE}
};


//void Input::Init() {
//    
//} 
void Input::ProcessEvent(const SDL_Event & e) {
    
    if (e.type == SDL_KEYDOWN || e.type == SDL_KEYUP) {
        SDL_Scancode scancode = e.key.keysym.scancode;
        if (keyboard_states.find(scancode) == keyboard_states.end()) {
            keyboard_states[scancode] = INPUT_STATE_JUST_BECAME_DOWN;
            just_became_down_scancodes.insert(scancode);
        }
        else if (e.type == SDL_KEYDOWN) {
            switch (keyboard_states[scancode]) {
                case INPUT_STATE_UP:
                    keyboard_states[scancode] = INPUT_STATE_JUST_BECAME_DOWN;
                    just_became_down_scancodes.insert(scancode);
                    just_became_up_scancodes.erase(scancode);
                    break;
                case INPUT_STATE_JUST_BECAME_UP:
                    keyboard_states[scancode] = INPUT_STATE_JUST_BECAME_DOWN;
                    just_became_down_scancodes.insert(scancode);
                    just_became_up_scancodes.erase(scancode);
                    break;
                case INPUT_STATE_JUST_BECAME_DOWN:
                    keyboard_states[scancode] = INPUT_STATE_DOWN;
                    
                    break;
                default:
                    break;
            }
        }
        else if (e.type == SDL_KEYUP) {
            switch (keyboard_states[scancode]) {
                case INPUT_STATE_JUST_BECAME_UP:
                    keyboard_states[scancode] = INPUT_STATE_UP;
                    
                    break;
                case INPUT_STATE_JUST_BECAME_DOWN:
                    keyboard_states[scancode] = INPUT_STATE_JUST_BECAME_UP;
                    just_became_up_scancodes.insert(scancode);
                    just_became_down_scancodes.erase(scancode);
                    break;
                case INPUT_STATE_DOWN:
                    keyboard_states[scancode] = INPUT_STATE_JUST_BECAME_UP;
                    just_became_up_scancodes.insert(scancode);
                    just_became_down_scancodes.erase(scancode);
                default:
                    break;
            }
        }
    }
    if (e.type == SDL_MOUSEMOTION) {
        mouse_pos.x = e.motion.x;
        mouse_pos.y = e.motion.y;
    }
    if (e.type == SDL_MOUSEBUTTONDOWN || e.type == SDL_MOUSEBUTTONUP) {
        mouse_pos.x = e.button.x;
        mouse_pos.y = e.button.y;
        if (e.type == SDL_MOUSEBUTTONDOWN) {
            switch (e.button.button) {
                case SDL_BUTTON_LEFT:
                    switch(button_states[1]) {
                        case INPUT_STATE_UP:
                            button_states[1] = INPUT_STATE_JUST_BECAME_DOWN;
                            just_became_down_button.insert(1);
                            break;
                        case INPUT_STATE_JUST_BECAME_DOWN:
                            button_states[1] = INPUT_STATE_DOWN;
                            break;
                        case INPUT_STATE_JUST_BECAME_UP:
                            button_states[1] = INPUT_STATE_JUST_BECAME_DOWN;
                            just_became_down_button.insert(1);
                            just_became_up_button.erase(1);
                            break;
                        default:
                            break;
                    }
                    break;
                case SDL_BUTTON_MIDDLE:
                    switch(button_states[2]) {
                        case INPUT_STATE_UP:
                            button_states[2] = INPUT_STATE_JUST_BECAME_DOWN;
                            just_became_down_button.insert(2);
                            break;
                        case INPUT_STATE_JUST_BECAME_DOWN:
                            button_states[2] = INPUT_STATE_DOWN;
                            break;
                        case INPUT_STATE_JUST_BECAME_UP:
                            button_states[2] = INPUT_STATE_JUST_BECAME_DOWN;
                            just_became_down_button.insert(2);
                            just_became_up_button.erase(2);
                            break;
                        default:
                            break;
                    }
                    break;
                case SDL_BUTTON_RIGHT:
                    switch(button_states[3]) {
                        case INPUT_STATE_UP:
                            button_states[3] = INPUT_STATE_JUST_BECAME_DOWN;
                            just_became_down_button.insert(3);
                            break;
                        case INPUT_STATE_JUST_BECAME_DOWN:
                            button_states[3] = INPUT_STATE_DOWN;
                            break;
                        case INPUT_STATE_JUST_BECAME_UP:
                            button_states[3] = INPUT_STATE_JUST_BECAME_DOWN;
                            just_became_down_button.insert(3);
                            just_became_up_button.erase(3);
                            break;
                        default:
                            break;
                    }
                    break;
            }
        }
        // SDL_MOUSE_BUTTON_UP
        else {
            switch (e.button.button) {
                case SDL_BUTTON_LEFT:
                    switch(button_states[1]) {
                        case INPUT_STATE_DOWN:
                            button_states[1] = INPUT_STATE_JUST_BECAME_UP;
                            just_became_up_button.insert(1);
                            break;
                        case INPUT_STATE_JUST_BECAME_UP:
                            button_states[1] = INPUT_STATE_UP;
                            break;
                        case INPUT_STATE_JUST_BECAME_DOWN:
                            button_states[1] = INPUT_STATE_JUST_BECAME_UP;
                            just_became_up_button.insert(1);
                            just_became_down_button.erase(1);
                            break;
                        default:
                            break;
                    }
                    break;
                case SDL_BUTTON_MIDDLE:
                    switch(button_states[2]) {
                        case INPUT_STATE_DOWN:
                            button_states[2] = INPUT_STATE_JUST_BECAME_UP;
                            just_became_up_button.insert(2);
                            break;
                        case INPUT_STATE_JUST_BECAME_UP:
                            button_states[2] = INPUT_STATE_UP;
                            break;
                        case INPUT_STATE_JUST_BECAME_DOWN:
                            button_states[2] = INPUT_STATE_JUST_BECAME_UP;
                            just_became_up_button.insert(2);
                            just_became_down_button.erase(2);
                            break;
                        default:
                            break;
                    }
                    break;
                case SDL_BUTTON_RIGHT:
                    switch(button_states[3]) {
                        case INPUT_STATE_DOWN:
                            button_states[3] = INPUT_STATE_JUST_BECAME_UP;
                            just_became_up_button.insert(3);
                            break;
                        case INPUT_STATE_JUST_BECAME_UP:
                            button_states[3] = INPUT_STATE_UP;
                            break;
                        case INPUT_STATE_JUST_BECAME_DOWN:
                            button_states[3] = INPUT_STATE_JUST_BECAME_UP;
                            just_became_up_button.insert(3);
                            just_became_down_button.erase(3);
                            break;
                        default:
                            break;
                    }
                    break;
            }
        }
        
    }
    if (e.type == SDL_MOUSEWHEEL) {
        precise_y = e.wheel.preciseY;
    }
}

glm::vec2 Input::GetMousePosition() {
    return mouse_pos;
}
bool Input::GetMouseButton(int ButtonNum) {
    if (ButtonNum != 1 && ButtonNum != 2 && ButtonNum != 3) return false;
    return button_states[ButtonNum] == INPUT_STATE_DOWN || button_states[ButtonNum] == INPUT_STATE_JUST_BECAME_DOWN;
}

bool Input::GetMouseButtonUp(int ButtonNum) {
    if (ButtonNum != 1 && ButtonNum != 2 && ButtonNum != 3) return false;
    return just_became_up_button.find(ButtonNum) != just_became_up_button.end();
}
bool Input::GetMouseButtonDown(int ButtonNum) {
    if (ButtonNum != 1 && ButtonNum != 2 && ButtonNum != 3) return false;
    return just_became_down_button.find(ButtonNum) != just_became_down_button.end();
}

float Input::GetMouseScrollDelta() {
    return precise_y;
}

void Input::HideCursor() {
    SDL_ShowCursor(SDL_DISABLE);
}

void Input::ShowCursor() {
    SDL_ShowCursor(SDL_ENABLE);
}

void Input::initialize() {
    button_states[1] = INPUT_STATE::INPUT_STATE_UP;
    button_states[2] = INPUT_STATE::INPUT_STATE_UP;
    button_states[3] = INPUT_STATE::INPUT_STATE_UP;
}

void Input::refresh() {
    just_became_up_scancodes.clear();
    just_became_down_scancodes.clear();
    just_became_up_button.clear();
    just_became_down_button.clear();
    precise_y = 0;
}

bool Input::GetKey(const std::string & keystring) {
    if (__keycode_to_scancode.find(keystring) == __keycode_to_scancode.end()) return false;
    SDL_Scancode keycode = __keycode_to_scancode[keystring];
    if (keyboard_states.find(keycode) != keyboard_states.end()) return (keyboard_states[keycode] == INPUT_STATE_DOWN) || (keyboard_states[keycode] == INPUT_STATE_JUST_BECAME_DOWN);
    else return false;
}

bool Input::GetKeyDown(const std::string & keystring) {
    if (__keycode_to_scancode.find(keystring) == __keycode_to_scancode.end()) return false;
    SDL_Scancode keycode = __keycode_to_scancode[keystring];
    auto it = just_became_down_scancodes.find(keycode);
    return it != just_became_down_scancodes.end();
}

bool Input::GetKeyUp(const std::string & keystring) {
    if (__keycode_to_scancode.find(keystring) == __keycode_to_scancode.end()) return false;
    SDL_Scancode keycode = __keycode_to_scancode[keystring];
    auto it = std::find(just_became_up_scancodes.begin(), just_became_up_scancodes.end(), keycode);
    return it != just_became_up_scancodes.end();
}
