//
//  GUI.h
//  game_engine
//
//  Created by Yutong Zhou on 4/10/26.
//

#ifndef GUI_H
#define GUI_H

#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"

#include <string>
#include <vector>
#include <variant>
#include <memory>
#include <iostream>

#include "ComponentDB.h"

#include "lua/lua.hpp"
#include "LuaBridge.h"

enum class ElementType{
    TEXT,
    BUTTON
};

class Element {
    
public:
//    int element_id;
    static inline int element_id_counter = 0;
    bool is_same_line = false;
    ElementType type;
    std::string label;
//    std::variant<bool, int, std::string> data;
    luabridge::LuaRef callback;
    
    void AddCallBack(luabridge::LuaRef func);
    
    Element(const std::string & type_in, const std::string & label_in, bool is_same_line_in);
};

class Window {
    
public:
//    int window_id;
    static inline int window_id_counter = 0;
    std::string window_name;
    bool is_active = true;
    std::vector<std::shared_ptr<Element>> element_list;
    
    luabridge::LuaRef AddElement(const std::string & type, const std::string & label, bool is_same_line);
    void ClearElements();
    void Render();
    void Close();
    void Open();
    Window(const std::string & window_name_in);
};

class GUI {
public:
    static inline std::vector<std::shared_ptr<Window>> window_list;
    static luabridge::LuaRef CreateWindow(const std::string & window_name);
    static void RenderAll();
};

#endif
