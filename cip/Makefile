

SRC_DIR := ./src
INC_DIR := ./inc
BIN_DIR := ./bin
BUILD_DIR := ./build

CXX := g++
CXX_FLAGS := -Wall -Wextra -I$(INC_DIR) -std=c++23

EXEC_NAME := cip

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))

all: $(BUILD_DIR) $(BIN_DIR) $(OBJS)
	$(CXX) $(CXX_FLAGS) -o ${BIN_DIR}/$(EXEC_NAME) $(OBJS)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)


$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXX_FLAGS) -c $< -o $@




