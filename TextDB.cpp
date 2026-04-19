//
//  TextDB.cpp
//  game_engine
//
//  Created by Yutong Zhou on 2/7/26.
//

#include "TextDB.h"

//TextDB::TextDB() : intro_text_tracker(0) {
//    TTF_Init();
//};

//void TextDB::config(const rapidjson::Value & text_list) {
//    for (rapidjson::SizeType ii = 0; ii < text_list.Size(); ii++) {
//        std::string curr_text = text_list[ii].GetString();
//        intro_text.push_back(curr_text);
//    }
//}

TTF_Font * TextDB::get_font(const std::string & font_name) {
    if (font_map.find(font_name) != font_map.end()) return font_map[font_name]; // hardcode font size 16 here
    return load_font(font_name);
}

TTF_Font * TextDB::load_font(const std::string & font_name) {
    std::string font_path = "resources/fonts/" + font_name + ".ttf";
    if(!Parser::check_file(font_path)) {
        std::cout << "error: font " << font_name << " missing";
        exit(0);
    }
    TTF_Font * font_ptr = TTF_OpenFont(font_path.c_str(), 16); // hardcode font size 16 here
    return font_map[font_name] = font_ptr;
}

//std::string TextDB::intro_text_get_next() {
//    if (intro_text.empty()) return "";
//    if (intro_text_tracker < intro_text.size()) return intro_text[intro_text_tracker++];
//    else return intro_text.back();
//}
//bool TextDB::intro_text_reach_end() {
//    return intro_text_tracker >= intro_text.size();
//}

//TextDB::~TextDB() {
//    TTF_CloseFont(font_ptr);
//    TTF_Quit();
//}
