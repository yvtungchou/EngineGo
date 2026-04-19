//
//  Parser.h
//  game_engine
//
//  Created by Yutong Zhou on 1/30/26.
//

#ifndef PARSER_H
#define PARSER_H

#include <string.h>
#include <fstream>
#include <sstream>
#include <string>
#include <stdio.h>
#include <iostream>
#include <cstdlib>
#include <filesystem>

#include <rapidjson/filereadstream.h>
#include <rapidjson/document.h>

struct Parser {
    static void ReadJsonFile(const std::string& path, rapidjson::Document & out_document);
    
    static bool check_file(const std::string & file_path);
    
    static std::string obtain_word_after_phrase(const std::string& input, const std::string& phrase);
};

#endif
