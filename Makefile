# 1. Compiler Settings
CXX = clang++
CXXFLAGS = -std=c++17 -Wall -O3

LIBS = -lSDL2 -lSDL2_image -lSDL2_mixer -lSDL2_ttf -llua5.4
# LIBS = -lSDL2 -lSDL2_image -lSDL2_mixer -lSDL2_ttf

LDFLAGS = -L./third_party/SDL2/lib \
          -L./third_party/SDL2_image/lib \
          -L./third_party/SDL2_mixer/lib \
          -L./third_party/SDL2_ttf/lib
# 2. Source Files

BOX2D_SRC_DIR = ./third_party/box2d/src
BOX2D_INC_DIR = ./third_party/box2d/include
BOX2D_DYN_INC_DIR = ./third_party/box2d/src

# INCLUDES: Looks inside current directory and third_party
INCLUDES = -I. -I./third_party -I./third_party/rapidjson-1.1.0/include -I./third_party/SDL2 -I./third_party/SDL2_mixer -I./third_party/SDL2_ttf -I./third_party/SDL2_image -I./third_party/lua -I./third_party/LuaBridge -I./third_party/LuaBridge/detail -I$(BOX2D_INC_DIR) -I$(BOX2D_DYN_INC_DIR)

BOX2D_SOURCES = $(shell find $(BOX2D_SRC_DIR) -name "*.cpp")


# I listed the .cpp files visible in your screenshot
SRCS = main.cpp \
       Camera.cpp \
       Game.cpp \
       Player.cpp \
	   Scene.cpp \
	   SceneDB.cpp \
	   Parser.cpp \
	   TemplateDB.cpp \
	   AudioDB.cpp \
	   TextDB.cpp \
	   ImageDB.cpp \
	   Input.cpp \
	   ComponentDB.cpp \
	   RigidBody.cpp \
	   Event.cpp \
	   RayCast.cpp \
	   b2ContactListener_beta.cpp \
	   ParticleSystem.cpp
	   


# 3. Object Files
# This automatically replaces .cpp with .o for the build process
OBJS = $(SRCS:.cpp=.o)
BOX2D_OBJS = $(BOX2D_SOURCES:.cpp=.o)

# 4. Executable Name
TARGET = game_engine_linux

# --- Build Rules ---

# Default rule: Build the executable
all: $(TARGET)

# Link the object files to create the executable
$(TARGET): $(OBJS) $(BOX2D_OBJS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o $(TARGET) $(OBJS) $(BOX2D_OBJS) $(LDFLAGS) $(LIBS)

# Compile .cpp files into .o files
# The $< is the source file, $@ is the output file
%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Clean rule: Delete object files and the executable
clean:
	rm -f $(OBJS) $(TARGET)

# Phony targets prevent conflicts with files of the same name
.PHONY: all clean