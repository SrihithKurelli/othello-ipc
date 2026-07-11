# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -MMD -MP -Iinclude

# Libraries
LDFLAGS = -lSDL2 -lSDL2_ttf -pthread -lrt

# Common source files
COMMON_SRC = \
	src/shared_memory.cpp \
	src/named_semaphore.cpp \
	src/sem_lock.cpp \
	src/game_engine.cpp \
	src/persistence.cpp \
	src/renderer.cpp

COMMON_OBJ = $(COMMON_SRC:.cpp=.o)

# Server
SERVER_SRC = src/server.cpp src/server_main.cpp
SERVER_OBJ = $(SERVER_SRC:.cpp=.o)

# Client
CLIENT_SRC = src/client.cpp src/client_main.cpp
CLIENT_OBJ = $(CLIENT_SRC:.cpp=.o)

# Dependency files
DEPS = $(COMMON_OBJ:.o=.d) $(SERVER_OBJ:.o=.d) $(CLIENT_OBJ:.o=.d)

# Default target
all: server client

# Server executable
server: $(COMMON_OBJ) $(SERVER_OBJ)
	$(CXX) $^ -o $@ $(LDFLAGS)

# Client executable
client: $(COMMON_OBJ) $(CLIENT_OBJ)
	$(CXX) $^ -o $@ $(LDFLAGS)

# Compile source files
src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean
clean:
	rm -f src/*.o src/*.d server client

# Include dependency files
-include $(DEPS)

.PHONY: all clean