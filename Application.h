//
//  Application.h
//  game_engine
//
//  Created by Yutong Zhou on 3/4/26.
//

#ifndef APPLICATION_H
#define APPLICATION_H

#include <thread>
#include <cstdlib>
#include "Helper.h"

#if defined(_WIN32) || defined(_WIN64)
    // Windows (both 32-bit and 64-bit)
    #define OS_WINDOWS

#elif defined(__APPLE__) || defined(__MACH__)
    // Apple platforms (macOS, iOS, watchOS)
    #include <TargetConditionals.h>
    #if TARGET_OS_IPHONE
        // iOS/iPadOS/watchOS/tvOS
    #else
        #define OS_MAC
    #endif

#elif defined(__linux__)
    // Linux
    #define OS_LINUX

#elif defined(__unix__)
    // Other Unix-like systems (FreeBSD, etc.)
    #define OS_UNIX
#else
    #error "Unknown Operating System"
#endif

struct Application {
    static void Quit() {
        exit(0);
    }
    
    static void Sleep(int milliseconds) {
        std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
    }
    
    static int GetFrameNumber() {
        return Helper::GetFrameNumber();
    }
    
    static void OpenURL(const std::string & url) {
        #ifdef OS_WINDOWS
            std::cout << "Running on Windows" << std::endl;
        #elif defined(OS_MAC)
        std::string command = "open ";
        std::system((command + url).data());
        #elif defined(OS_LINUX)
            std::cout << "Running on Linux" << std::endl;
        #endif
    }
};
# endif
