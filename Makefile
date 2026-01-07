CC = g++
CFLAGS = -Wall -O2 -std=c++11
LDFLAGS = -lGL -lGLU -lglut -lm

SRC_DIR = src
INC_DIR = include
BIN_DIR = bin

TARGET = $(BIN_DIR)/solar_system

SOURCES = $(SRC_DIR)/main.cpp
HEADERS = $(INC_DIR)/camera.h $(INC_DIR)/celestial_body.h $(INC_DIR)/asteroid_belt.h \
          $(INC_DIR)/stars.h $(INC_DIR)/solar_system.h

all: $(BIN_DIR) $(TARGET)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) -I$(INC_DIR) $(SOURCES) -o $(TARGET) $(LDFLAGS)

run: all
	./$(TARGET)

clean:
	rm -rf $(BIN_DIR)

rebuild: clean all

.PHONY: all clean run rebuild
