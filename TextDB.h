//
//  TextDB.h
//  game_engine
//
//  Created by Yutong Zhou on 2/7/26.
//

#ifndef TEXTDB_H
#define TEXTDB_H

#include "SDL2_ttf/SDL_ttf.h"
#include <unordered_map>
#include <vector>
#include "rapidjson/document.h"
#include <iostream>
#include "Parser.h"
#include <vector>

struct TextRequest {
    std::string str_content;
    int x;
    int y;
    std::string font_name;
    int font_size;
    Uint8 r;
    Uint8 g;
    Uint8 b;
    Uint8 a;
    
    TextRequest() {};
    TextRequest(const std::string & str_content, float x, float y, const std::string &font_name, float font_size, float r, float g, float b, float a) : str_content(str_content), x((int)x), y((int)y), font_name(font_name), font_size((int)font_size), r((Uint8)r), g((Uint8)g), b((Uint8)b), a((Uint8)a) {}
};

struct TextDB {  
//    void config(const rapidjson::Value & text_list);
    static TTF_Font * get_font(const std::string & font_name);
    static TTF_Font * load_font(const std::string & font_name);
//    ~TextDB();
//    Parser parser;
    inline static std::unordered_map<std::string, TTF_Font *> font_map;
//    std::vector<std::string> intro_text;
    
//    int intro_text_tracker;
//    std::string intro_text_get_next();
//    bool intro_text_reach_end();
    inline static std::vector<TextRequest> txt_requests;
};

#endif
