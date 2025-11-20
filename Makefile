CXX = g++
CXXFLAGS = -Wall -std=c++17
LDFLAGS = -lSDL2 -lSDL2_ttf

BUILD_DIR = build
BIN_DIR = bin

SRCS = main.cpp Game.cpp Snake.cpp Food.cpp Renderer.cpp
OBJS = $(SRCS:%.cpp=$(BUILD_DIR)/%.o)
TARGET = $(BIN_DIR)/snake

all: $(TARGET)

$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

$(BUILD_DIR)/%.o: %.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

.PHONY: all clean
