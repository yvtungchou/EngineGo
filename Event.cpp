//
//  Event.cpp
//  game_engine
//
//  Created by Yutong Zhou on 3/22/26.
//

#include "Event.h"

//int Event::sub_id = 0;

void report_error(const luabridge::LuaException & e) {
    std::string error_message = e.what();
    std::replace(error_message.begin(), error_message.end(), '\\', '/');
    std::cout << "Event " << " : " << error_message << std::endl;
}


void Event::Publish(const std::string & event_type, luabridge::LuaRef event_object) {
    // if no comp subscribe to event type
    if (memo.find(event_type) == memo.end()) return;
    std::map<int, std::pair<luabridge::LuaRef, luabridge::LuaRef>> & event_memo = memo[event_type];
    
//    std::vector<int> invalid_ids;
    
    for (auto it = event_memo.begin(); it != event_memo.end(); it++) {
        int curr_id = it->first;
        luabridge::LuaRef comp = it->second.first;
        luabridge::LuaRef func = it->second.second;
        
        if (comp["enabled"] == false) subscription_to_remove.emplace_back(event_type, curr_id);
        else {
            if (func.isFunction()) {
                try{
                    func(comp, event_object);
                }
                catch (luabridge::LuaException e){
                    report_error(e);
                }
                
            }
        }
    }
}

void Event::Subscribe(const std::string & event_type, luabridge::LuaRef component, luabridge::LuaRef function) {
    subscription_to_insert.emplace_back(event_type, sub_id++, component, function);
}

void Event::Unsubscribe(const std::string & event_type, luabridge::LuaRef component, luabridge::LuaRef function) {
    if (memo.find(event_type) == memo.end()) return;
    std::map<int, std::pair<luabridge::LuaRef, luabridge::LuaRef>> & event_memo = memo[event_type];
    
    for (auto it = event_memo.begin(); it != event_memo.end(); it++) {
        int curr_id = it->first;
        luabridge::LuaRef comp = it->second.first;
        luabridge::LuaRef func = it->second.second;
        
        if (component.rawequal(comp)  && function.rawequal(func)) {
            subscription_to_remove.emplace_back(event_type, curr_id);
        }
    }
}

void Event::process_subscription() {
    for (int ii = 0; ii < subscription_to_insert.size(); ii++) {
        Subscription curr_subscribe = subscription_to_insert[ii];
        memo[curr_subscribe.event_type].insert({curr_subscribe.sub_id, {curr_subscribe.component, curr_subscribe.function}});
    }
}

void Event::process_unsubscription() {
    for (int ii = 0; ii < subscription_to_remove.size(); ii++) {
        Subscription curr_subscribe = subscription_to_remove[ii];
        memo[curr_subscribe.event_type].erase(curr_subscribe.sub_id);
    }
}


