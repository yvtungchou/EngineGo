//
//  GUI.cpp
//  game_engine
//
//  Created by Yutong Zhou on 4/10/26.
//

#include "GUI.h"

luabridge::LuaRef GUI::CreateWindow(const std::string & window_name) {
    std::shared_ptr<Window> window_ptr = std::make_shared<Window>(window_name);
    window_list.push_back(window_ptr);
    return luabridge::LuaRef(ComponentDB::lua_state, window_ptr.get());
}

void GUI::RenderAll() {
    for (int ii = 0; ii < window_list.size(); ii++) {
        window_list[ii]->Render();
    }
}

Window::Window(const std::string & window_name_in) : window_name(window_name_in  + "##" + std::to_string(window_id_counter++)) {}

Element::Element(const std::string & type_in, const std::string & label_in, bool is_same_line_in) : is_same_line(is_same_line_in), callback(luabridge::LuaRef(ComponentDB::lua_state)) {
    
    if (type_in == "Button") {
        type = ElementType::BUTTON;
        label = label_in + "##" + std::to_string(element_id_counter++);
    }
    else if (type_in == "Text") {
        type = ElementType::TEXT;
        label = label_in;
    }
    else {
        std::cout << "Element::Element() : unrecognized element type : " << type_in << std::endl;
    }
    
    
}

luabridge::LuaRef Window::AddElement(const std::string & type, const std::string & label, bool is_same_line) {
    std::shared_ptr<Element> element_ptr = std::make_shared<Element>(type, label, is_same_line);
    element_list.push_back(element_ptr);
    return luabridge::LuaRef(ComponentDB::lua_state, element_ptr.get());
}

void Window::ClearElements() {
    element_list.clear();
}

void Window::Render() {
    if (is_active) {
        if (ImGui::Begin(window_name.c_str(), &is_active)) {
            for (int ii = 0; ii < element_list.size(); ii++) {
                std::shared_ptr<Element> curr_element_ptr = element_list[ii];
                if (curr_element_ptr->is_same_line) ImGui::SameLine();
                
                switch (curr_element_ptr->type) {
                    case ElementType::TEXT:
                        ImGui::Text(curr_element_ptr->label.c_str());
                        break;
                    case ElementType::BUTTON:
                        if (ImGui::Button(curr_element_ptr->label.c_str())) {
                            try {
                                if (curr_element_ptr->callback.isFunction()) curr_element_ptr->callback();
                            }
                            catch (luabridge::LuaException e) {
                                std::cout << "Window " << window_name << " : Element " << curr_element_ptr->label << " : " << e.what() << std::endl;
                            }
                                
                        }
                }
            }
        }
        ImGui::End();
    }
}

void Window::Close() {
    is_active = false;
}

void Window::Open() {
    is_active = true;
}

void Element::AddCallBack(luabridge::LuaRef func) {
    if (!func.isFunction()) {
        std::cout << "Element::AddCallBack : callback is not a function" << std::endl;
        return;
    }
    callback = func;
}
