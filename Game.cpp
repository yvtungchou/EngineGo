//
//  Game.cpp
//  game_engine
//
//  Created by Yutong Zhou on 1/23/26.
//
#include "Game.h"

//std::vector<glm::ivec2> cell_offset_b = {
//    glm::ivec2(0, 1),
//    glm::ivec2(0, -1),
//    glm::ivec2(1, 0),
//    glm::ivec2(-1, 0),
//    glm::ivec2(1, 1),
//    glm::ivec2(1, -1),
//    glm::ivec2(-1, 1),
//    glm::ivec2(-1, -1)
//}; // moved to scene

//Game::Game(glm::ivec2 pos_in, int health_in, int score_in)
//: player(pos_in, health_in, score_in), running(true), ending(GameEnd::BADEND) {
//    game_start_message = "";
//    game_over_bad_message = "";
//    game_over_good_message = "";
//    config();
//}

Game::Game()
: running(true) {
//    sceneDB.set_player_ptr(player_ptr);
//    game_start_message = "";
//    game_over_bad_message = "";
//    game_over_good_message = "";
    TTF_Init();
    AudioDB::AudioDB_init();
    game_title = "";
//    game_over_bad_image = nullptr;
//    game_over_good_image = nullptr;
    ComponentDB::initialize();
    ComponentDB::initialize_debug();
    
    
    initialize_class();
    config();
    
    ImGui::CreateContext();
    ImGui_ImplSDL2_InitForSDLRenderer(Renderer::window, Renderer::ptr);
    ImGui_ImplSDLRenderer2_Init(Renderer::ptr);
}

void Game::initialize_class()  {
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginClass<Actor>("Actor")
    .addFunction("GetName", &Actor::GetName)
    .addFunction("GetID", &Actor::GetID)
    .addFunction("GetComponentByKey", &Actor::GetComponentByKey)
    .addFunction("GetComponent", &Actor::GetComponent)
    .addFunction("GetComponents", &Actor::GetComponents)
    .addFunction("AddComponent", &Actor::AddComponent)
    .addFunction("RemoveComponent", &Actor::RemoveComponent)
    .endClass();
    
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginClass<glm::vec2>("vec2")
    .addProperty("x", &glm::vec2::x)
    .addProperty("y", &glm::vec2::y)
    .endClass();
    
    
    
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginClass<b2Vec2>("Vector2")
    .addProperty("x", &b2Vec2::x)
    .addProperty("y", &b2Vec2::y)
    .addFunction("Normalize", &b2Vec2::Normalize)
    .addFunction("Length", &b2Vec2::Length)
    .addConstructor<void(*) (float, float)>()
    .addFunction("__add", &b2Vec2::operator_add)
    .addFunction("__sub", &b2Vec2::operator_sub)
    .addFunction("__mul", &b2Vec2::operator_mul)
    .addStaticFunction("Distance", b2Distance)
    .addStaticFunction("Dot", static_cast<float (*)(const b2Vec2 &, const b2Vec2 &)>(&b2Dot))
    .endClass();
    
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginClass<Collision>("Collision")
    .addProperty("other", &Collision::other)
    .addProperty("point", &Collision::point)
    .addProperty("relative_velocity", &Collision::relative_velocity)
    .addProperty("normal", &Collision::normal)
    .endClass();
    
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginNamespace("Event")
    .addFunction("Subscribe", Event::Subscribe)
    .addFunction("Unsubscribe", Event::Unsubscribe)
    .addFunction("Publish", Event::Publish)
    .endNamespace();
    
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginClass<RigidBody>("RigidBody")
    .addProperty("x", &RigidBody::x)
    .addProperty("y", &RigidBody::y)
    .addProperty("body_type", &RigidBody::body_type)
    .addProperty("key", &RigidBody::key)
    .addProperty("type", &RigidBody::type)
    .addProperty("precise", &RigidBody::precise)
    .addProperty("actor", &RigidBody::actor)
    .addProperty("gravity_scale", &RigidBody::gravity_scale)
    .addProperty("density", &RigidBody::density)
    .addProperty("angular_friction", &RigidBody::angular_friction)
    .addProperty("rotation", &RigidBody::rotation)
    .addProperty("has_collider", &RigidBody::has_collider)
    .addProperty("has_trigger", &RigidBody::has_trigger)
    .addProperty("enabled", &RigidBody::enabled)
    .addProperty("collider_type", &RigidBody::collider_type)
    .addProperty("width", &RigidBody::width)
    .addProperty("height", &RigidBody::height)
    .addProperty("radius", &RigidBody::radius)
    .addProperty("friction", &RigidBody::friction)
    .addProperty("bounciness", &RigidBody::bounciness)
    .addFunction("GetPosition", &RigidBody::GetPosition)
    .addFunction("GetRotation", &RigidBody::GetRotation)
    .addFunction("OnStart", &RigidBody::OnStart)
    .addFunction("OnUpdate", &RigidBody::OnUpdate)
    .addFunction("OnLateUpdate", &RigidBody::OnLateUpdate)
    .addFunction("AddForce", &RigidBody::AddForce)
    .addFunction("SetVelocity", &RigidBody::SetVelocity)
    .addFunction("SetRotation", &RigidBody::SetRotation)
    .addFunction("SetPosition", &RigidBody::SetPosition)
    .addFunction("SetAngularVelocity", &RigidBody::SetAngularVelocity)
    .addFunction("SetGravityScale", &RigidBody::SetGravityScale)
    .addFunction("SetUpDirection", &RigidBody::SetUpDirection)
    .addFunction("SetRightDirection", &RigidBody::SetRightDirection)
    .addFunction("GetVelocity", &RigidBody::GetVelocity)
    .addFunction("GetAngularVelocity", &RigidBody::GetAngularVelocity)
    .addFunction("GetUpDirection", &RigidBody::GetUpDirection)
    .addFunction("GetGravityScale", &RigidBody::GetGravityScale)
    .addFunction("GetRightDirection", &RigidBody::GetRightDirection)
    .addProperty("trigger_type", &RigidBody::trigger_type)
    .addProperty("trigger_width", &RigidBody::trigger_width)
    .addProperty("trigger_height", &RigidBody::trigger_height)
    .addProperty("trigger_radius", &RigidBody::trigger_radius)
    .addFunction("OnDestroy", &RigidBody::OnDestroy)
    .endClass();
    
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginNamespace("Actor")
    .addFunction("Find", Game::Find)
    .addFunction("FindAll", Game::FindAll)
    .addFunction("Instantiate", Game::Instantiate)
    .addFunction("Destroy", Game::Destroy)
    .endNamespace();
    
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginClass<HitResult>("HitResult")
    .addProperty("actor", &HitResult::actor)
    .addProperty("point", &HitResult::point)
    .addProperty("normal", &HitResult::normal)
    .addProperty("is_trigger", &HitResult::is_trigger)
    .endClass();
    
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginNamespace("Application")
    .addFunction("Quit", Application::Quit)
    .addFunction("Sleep", Application::Sleep)
    .addFunction("GetFrame", Application::GetFrameNumber)
    .addFunction("OpenUrl", Application::OpenURL)
    .endNamespace();
    
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginNamespace("Physics")
    .addFunction("Raycast", RayCastHelper::Raycast)
    .addFunction("RaycastAll", RayCastHelper::RaycastAll)
    .endNamespace();
    
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginNamespace("Input")
    .addFunction("GetKey", Input::GetKey)
    .addFunction("GetKeyUp", Input::GetKeyUp)
    .addFunction("GetKeyDown", Input::GetKeyDown)
    .addFunction("GetMousePosition", Input::GetMousePosition)
    .addFunction("GetMouseButton", Input::GetMouseButton)
    .addFunction("GetMouseButtonUp", Input::GetMouseButtonUp)
    .addFunction("GetMouseButtonDown", Input::GetMouseButtonDown)
    .addFunction("GetMouseScrollDelta", Input::GetMouseScrollDelta)
    .addFunction("HideCursor", Input::HideCursor)
    .addFunction("ShowCursor", Input::ShowCursor)
    .endNamespace();
    
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginNamespace("Text")
    .addFunction("Draw", Camera::DrawText)
    .endNamespace();
    
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginNamespace("Audio")
    .addFunction("Play", AudioDB::Play)
    .addFunction("Halt", AudioDB::Halt)
    .addFunction("SetVolume", AudioDB::SetVolume)
    .endNamespace();
    
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginNamespace("Image")
    .addFunction("DrawUI", ImageDB::DrawUI)
    .addFunction("DrawUIEx", ImageDB::DrawUIEx)
    .addFunction("Draw", ImageDB::Draw)
    .addFunction("DrawEx", ImageDB::DrawEx)
    .addFunction("DrawPixel", ImageDB::DrawPixel)
    .endNamespace();
    
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginNamespace("Camera")
    .addFunction("SetPosition", Camera::SetPosition)
    .addFunction("GetPositionX", Camera::GetPositionX)
    .addFunction("GetPositionY", Camera::GetPositionY)
    .addFunction("SetZoom", Camera::SetZoom)
    .addFunction("GetZoom", Camera::GetZoom)
    .endNamespace();
    
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginNamespace("Scene")
    .addFunction("Load", Game::Load)
    .addFunction("GetCurrent", Game::GetCurrent)
    .addFunction("DontDestroy", Game::DontDestroy)
    .endNamespace();
    
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginClass<ParticleSystem>("ParticleSystem")
    .addProperty("key", &ParticleSystem::key)
    .addProperty("type", &ParticleSystem::type)
    .addProperty("actor", &ParticleSystem::actor)
    .addProperty("enabled", &ParticleSystem::enabled)
    .addProperty("x", &ParticleSystem::x)
    .addProperty("y", &ParticleSystem::y)
    .addProperty("frames_between_bursts", &ParticleSystem::frames_between_bursts)
    .addProperty("burst_quantity", &ParticleSystem::burst_quantity)
    .addProperty("start_scale_min", &ParticleSystem::start_scale_min)
    .addProperty("start_scale_max", &ParticleSystem::start_scale_max)
    .addProperty("rotation_min", &ParticleSystem::rotation_min)
    .addProperty("rotation_max", &ParticleSystem::rotation_max)
    .addProperty("start_speed_min", &ParticleSystem::start_speed_min)
    .addProperty("start_speed_max", &ParticleSystem::start_speed_max)
    .addProperty("rotation_speed_min", &ParticleSystem::rotation_speed_min)
    .addProperty("rotation_speed_max", &ParticleSystem::rotation_speed_max)
    .addProperty("gravity_scale_x", &ParticleSystem::gravity_scale_x)
    .addProperty("gravity_scale_y", &ParticleSystem::gravity_scale_y)
    .addProperty("drag_factor", &ParticleSystem::drag_factor)
    .addProperty("angular_drag_factor", &ParticleSystem::angular_drag_factor)
    .addProperty("end_scale", &ParticleSystem::end_scale)
    .addProperty("end_color_r", &ParticleSystem::end_color_r)
    .addProperty("end_color_g", &ParticleSystem::end_color_g)
    .addProperty("end_color_b", &ParticleSystem::end_color_b)
    .addProperty("end_color_a", &ParticleSystem::end_color_a)
    .addProperty("start_color_r", &ParticleSystem::start_color_r)
    .addProperty("start_color_g", &ParticleSystem::start_color_g)
    .addProperty("start_color_b", &ParticleSystem::start_color_b)
    .addProperty("start_color_a", &ParticleSystem::start_color_a)
    .addProperty("emit_radius_min", &ParticleSystem::emit_radius_min)
    .addProperty("emit_radius_max", &ParticleSystem::emit_radius_max)
    .addProperty("emit_angle_min", &ParticleSystem::emit_angle_min)
    .addProperty("emit_angle_max", &ParticleSystem::emit_angle_max)
    .addProperty("image", &ParticleSystem::image)
    .addProperty("sorting_order", &ParticleSystem::sorting_order)
    .addProperty("duration_frames", &ParticleSystem::duration_frames)
    .addProperty("start_speed_min", &ParticleSystem::start_speed_min)
    .addProperty("start_speed_max", &ParticleSystem::start_speed_max)
    .addProperty("gravity_scale_x", &ParticleSystem::gravity_scale_x)
    .addProperty("gravity_scale_y", &ParticleSystem::gravity_scale_y)
    .addProperty("drag_factor", &ParticleSystem::drag_factor)
    .addProperty("angular_drag_factor", &ParticleSystem::angular_drag_factor)
    .addProperty("end_scale", &ParticleSystem::end_scale)
    .addProperty("end_color_r", &ParticleSystem::end_color_r)
    .addProperty("end_color_g", &ParticleSystem::end_color_g)
    .addProperty("end_color_b", &ParticleSystem::end_color_b)
    .addProperty("end_color_a", &ParticleSystem::end_color_a)
    .addFunction("OnStart", &ParticleSystem::OnStart)
    .addFunction("OnUpdate", &ParticleSystem::OnUpdate)
    .addFunction("OnLateUpdate", &ParticleSystem::OnLateUpdate)
    .addFunction("OnDestroy", &ParticleSystem::OnDestroy)
    .addFunction("Play", &ParticleSystem::Play)
    .addFunction("Stop", &ParticleSystem::Stop)
    .addFunction("Burst", &ParticleSystem::Burst)
    .endClass();
    
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginClass<Element>("Element")
    .addFunction("AddCallBack", &Element::AddCallBack)
    .endClass();
    
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginClass<Window>("Window")
    .addFunction("AddElement", &Window::AddElement)
    .addFunction("ClearElements", &Window::ClearElements)
    .addFunction("Render", &Window::Render)
    .addFunction("Close", &Window::Close)
    .addFunction("Open", &Window::Open)
    .endClass();
    
    luabridge::getGlobalNamespace(ComponentDB::lua_state)
    .beginNamespace("GUI")
    .addFunction("CreateWindow", GUI::CreateWindow)
    .addFunction("RenderAll", GUI::RenderAll)
    .endNamespace();
}

void Game::Destroy(luabridge::LuaRef actor) {
    Actor * actor_ptr = actor.cast<Actor *>();
    actor_ptr->self_destroy();
    curr_scene->actors_to_remove.push_back(actor_ptr);
}

luabridge::LuaRef Game::Instantiate(const std::string & actor_template_name) {
    std::shared_ptr<Actor> new_actor = std::make_shared<Actor>(sceneDB.templateDB.get_template(actor_template_name));
    curr_scene->actors_to_add.push_back(new_actor);
    return luabridge::LuaRef(ComponentDB::lua_state, new_actor.get());
}

luabridge::LuaRef Game::Find(const std::string & name) {
    assert(curr_scene != nullptr);
    for (int ii = 0; ii < curr_scene->actors.size(); ii++) {
        if (curr_scene->actors[ii]->destroied) continue;
        if (curr_scene->actors[ii]->GetName() == name) {
//            std::cout << "Find found: " << curr_scene->actors[ii].get() << std::endl;
            return luabridge::LuaRef(ComponentDB::lua_state, curr_scene->actors[ii].get());
        }
    }
    for (int ii = 0; ii < curr_scene->actors_to_add.size(); ii++) {
        if (curr_scene->actors_to_add[ii]->destroied) continue;
        if (curr_scene->actors_to_add[ii]->GetName() == name) return luabridge::LuaRef(ComponentDB::lua_state, curr_scene->actors_to_add[ii].get());
    }
    return luabridge::LuaRef(ComponentDB::lua_state);
}

luabridge::LuaRef Game::vec_to_luaTable(const std::vector<std::shared_ptr<Actor>> & actor_list) {
    luabridge::LuaRef actorTable = luabridge::newTable(ComponentDB::lua_state);
    
    if (actor_list.empty()) return luabridge::LuaRef(ComponentDB::lua_state);
    
    for (int ii = 0; ii < actor_list.size(); ii++) {
        actorTable[ii + 1] = luabridge::LuaRef(ComponentDB::lua_state, actor_list[ii].get());
    }
    return actorTable;
}
 
luabridge::LuaRef Game::FindAll(const std::string & name) {
    assert(curr_scene != nullptr);
    std::vector<std::shared_ptr<Actor>> actor_list;
    for (int ii = 0; ii < curr_scene->actors.size(); ii++) {
        if (curr_scene->actors[ii]->destroied) continue;
        if (curr_scene->actors[ii]->GetName() == name) actor_list.push_back(curr_scene->actors[ii]);
    }
    for (int ii = 0; ii < curr_scene->actors_to_add.size(); ii++) {
        if (curr_scene->actors_to_add[ii]->destroied) continue;
        if (curr_scene->actors_to_add[ii]->GetName() == name) actor_list.push_back(curr_scene->actors_to_add[ii]);
    }
    
    return vec_to_luaTable(actor_list);
}

void Game::input() {
//    std::cout << "Please make a decision..." << std::endl;
//    std::cout << "Your options are \"n\", \"e\", \"s\", \"w\", \"quit\"" << std::endl;
//    std::cin >> user_input;
    SDL_Event event;
    while(Helper::SDL_PollEvent(&event)) {
        
        if (event.type == SDL_QUIT) {
            Renderer::clear_render();
            ImGui_ImplSDL2_NewFrame();
            ImGui::NewFrame();
            process();
            render();
//            camera.display();
            exit(0);
        }
        ImGui_ImplSDL2_ProcessEvent(&event);
        inputHelper.ProcessEvent(event);
//            curr_scene->update_player(event);
    }
}

void Game::process() {
//    curr_scene->update_player();
    curr_scene->update_actors();
}

void Game::render() {
    ImageDB::render_clear_img_requests();
    ImageDB::render_clear_ui_requests();
    Camera::render_clear_txt_requests();
    ImageDB::render_clear_pix_requests();
    
    GUI::RenderAll();
    ImGui::Render();
    ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), Renderer::ptr);
    
    if (running) camera.display();
    
}

void Game::conclude() {
    Renderer::clear_render();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();
    render();
}


void Game::config() {
    std::string resources_path = "resources/";
    std::string game_config_path = "resources/game.config";
    if (!Parser::check_file(resources_path)) {
        std::cout << "error: " << resources_path << " missing";
        exit(0);
    }
    if (!Parser::check_file(game_config_path)) {
        std::cout << "error: " << game_config_path << " missing";
        exit(0);
    }
    rapidjson::Document config_doc;
    Parser::ReadJsonFile(game_config_path, config_doc);
//    if (config_doc.HasMember("game_start_message")) {
//        game_start_message = config_doc["game_start_message"].GetString();
//        game_start_message += "\n";
//    }
    if (config_doc.HasMember("game_title")) game_title = config_doc["game_title"].GetString();
    if (!config_doc.HasMember("initial_scene")) {
        std::cout << "error: initial_scene unspecified";
        exit(0);
    }
    
    camera = Camera(game_title); // need curr_scene
    
//    imageDB->set_renderer(camera.renderer);
//    sceneDB.set_renderer(camera.renderer);
//    camera.set_imageDB(imageDB);
//    sceneDB.set_imageDB(imageDB);
   
    
    
    std::string initial_scene = config_doc["initial_scene"].GetString();
    curr_scene = sceneDB.load_scene(initial_scene); // need renderer in imageDB
    load_scene_name = initial_scene;
//    camera.set_curr_scene(curr_scene);
    
//    if (player_ptr->actor_ptr != nullptr) {
//        if (!config_doc.HasMember("hp_image")) {
//            std::cout << "error: player actor requires an hp_image be defined";
//            exit(0);
//        }
//        std::string hp_image_name = config_doc["hp_image"].GetString();
//        player_ptr->hp_image = ImageDB::load_img(hp_image_name);
//        Helper::SDL_QueryTexture(player_ptr->hp_image, &player_ptr->hp_image_width, &player_ptr->hp_image_height);
//    }
//    
//    if (config_doc.HasMember("player_movement_speed")) player_ptr->player_movement_speed = config_doc["player_movement_speed"].GetFloat();
    
}

bool my_tool_active = false;

void ImGuiTest() {
    bool button_active = true;
    ImGui::Begin("button", &button_active, ImGuiWindowFlags_None);
    
    if (ImGui::Button("open my tool")) {
        my_tool_active = true;
    }
    ImGui::End();
    if (my_tool_active) {
        if (ImGui::Begin("My First Tool", &my_tool_active, ImGuiWindowFlags_None)) {
            ImGui::Text("Hello, world!");
        }
        ImGui::End();
    }
    
}

void Game::run() {
//    intro();
//    audioDB->gameplay_audio_begin();
    while(running) {
        
//        render();
//        input();
//        process();
        input();
        Renderer::clear_render();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();
//        ImGui::ShowDemoWindow();
//        ImGuiTest();
        
        process();
        physics_step();
        render();
        
        if (is_load_scene) {
            std::shared_ptr<Scene> prev_scene = curr_scene;
            curr_scene = sceneDB.load_scene(load_scene_name);
            curr_scene->insert_dont_detory_actors(prev_scene->actors);
            prev_scene->self_destroy();
            is_load_scene = false;
        }
        inputHelper.refresh();
    }
    conclude();
}

void Game::Load(const std::string & scene_name) {
    is_load_scene = true;
    load_scene_name = scene_name;
}

std::string Game::GetCurrent() {
    return curr_scene->scene_name;
}

void Game::DontDestroy(Actor * actor) {
    actor->dont_destroy = true;
//    std::cout << "dont destory actor addr : " << actor << std::endl;
}
  
void Game::physics_step() {
    if (RigidBody::world_initialized) RigidBody::physics_world->Step(TIME_STEP, VELOCITY_ITERATIONS, POSITION_ITERATIONS);
}
