//
//  test.h
//  game_engine
//
//  Created by Yutong Zhou on 2/1/26.
//
#ifndef TEST_H
#define TEST_H

#include <glm/glm.hpp>
#include <glm/gtx/hash.hpp>
#include <unordered_map>
#include <string>
#include <vector>
#include <chrono>

struct Test {
    std::unordered_map<glm::ivec2, std::string> map_glm;
    std::unordered_map<uint64_t, std::string> map_int;
    int num_tests = 1e6;
    
    uint64_t convert(int x, int y) {
        return ((int64_t)x << 32) | (uint32_t)y;
    }
    
    void init() {
        std::string value = "hello, world";
        for (int ii = 0; ii < num_tests; ii++) {
            int x = ii;
            int y = ii + 2;
            glm::ivec2 key = glm::ivec2(x, y);
            map_glm[key] = value;
        }
        
        for (int ii = 0; ii < num_tests; ii++) {
            int x = ii;
            int y = ii + 2;
            uint64_t key = convert(x, y);
            map_int[key] = value;
        }
    }
    void run_glm_hash() {
        const auto start{std::chrono::steady_clock::now()};
        for (int ii = 0; ii < num_tests; ii++) {
            for (int jj = 0; jj < 3; jj++) {
                glm::ivec2 key = glm::ivec2(ii, ii+jj);
                auto it = map_glm.find(key);
            }
        }
        const auto finish{std::chrono::steady_clock::now()};
        const std::chrono::duration<double> elapsed_seconds{finish - start};
        std::cout << elapsed_seconds.count() << '\n';
    }
    
    void run_int_hash() {
        const auto start{std::chrono::steady_clock::now()};
        for (int ii = 0; ii < num_tests; ii++) {
            for (int jj = 0; jj < 3; jj++) {
                glm::ivec2 key_glm = glm::ivec2(ii, ii+jj);
                uint64_t key = convert(key_glm.x, key_glm.y);
                auto it = map_int.find(key);
            }
        }
        const auto finish{std::chrono::steady_clock::now()};
        const std::chrono::duration<double> elapsed_seconds{finish - start};
        std::cout << elapsed_seconds.count() << '\n';
    }
};

#endif
