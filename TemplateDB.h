//
//  TemplateDB.h
//  game_engine
//
//  Created by Yutong Zhou on 1/31/26.
//

#ifndef TEMPLATEDB_H
#define TEMPLATEDB_H
#include <unordered_map>
#include <memory>
#include <string>
#include "Actor.h"
#include "Parser.h"
#include "ImageDB.h"
#include "AudioDB.h"
#include <cmath>

struct TemplateDB {
//    Parser parser;
//    std::shared_ptr<ImageDB> imageDB;
//    std::shared_ptr<AudioDB> audioDB;
    std::unordered_map<std::string, Actor> template_map;
//    void set_audioDB(std::shared_ptr<AudioDB> audioDB_in);
//    void set_imageDB(std::shared_ptr<ImageDB> imageDB_in);
    Actor get_template(const std::string & template_filename);
    void load_template(const std::string & template_filename);
};

#endif
