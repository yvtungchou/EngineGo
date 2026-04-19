//
//  SceneDB.h
//  game_engine
//
//  Created by Yutong Zhou on 1/30/26.
//
#ifndef SCENEDB_H
#define SCENEDB_H

#include <string>
#include <iostream>
#include <rapidjson/document.h>
#include "Scene.h"
#include "Parser.h"
#include <unordered_map>
#include "TemplateDB.h"
#include "ImageDB.h"
#include "AudioDB.h"
#include "Region.h"
#include <cmath>

struct SceneDB {
//    std::unordered_map<std::string, std::shared_ptr<Scene>> scene_map;
    // to satify the requirments of the course, I prefer scene map though
    std::unordered_map<std::string, rapidjson::Document> doc_map;
    TemplateDB templateDB;
//    std::shared_ptr<ImageDB> imageDB;
//    std::shared_ptr<AudioDB> audioDB;
//    void set_audioDB(std::shared_ptr<AudioDB> audioDB_in);
//    void set_imageDB(std::shared_ptr<ImageDB> imageDB_in);
//    std::shared_ptr<Player> player_ptr;
//    std::shared_ptr<Renderer> renderer;
//    void set_renderer(std::shared_ptr<Renderer> renderer_in);
//    Parser parser;
//    SceneDB(std::shared_ptr<Player> player_ptr_in);
//    void set_player_ptr(std::shared_ptr<Player> player_ptr_in);
    std::shared_ptr<Scene> load_scene(const std::string & scene_name);
//    void initialize_scene(const std::string & scene_name, const rapidjson::Document & scene_doc);
    std::shared_ptr<Scene> initialize_scene(const std::string & scene_name, const rapidjson::Document & scene_doc);
};

#endif
