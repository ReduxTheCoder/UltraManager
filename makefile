# Paths
SRC := $(shell find src -name "*.cpp")
OBJ := $(SRC:.cpp=.o)

INCLUDE := -Isrc

CFLAGS_DEBUG := -Wall -Wextra -pedantic-errors -std=c++23 -g $(INCLUDE)
CFLAGS_RELEASE := -O3 -flto -DNDEBUG -mtune=generic -std=c++23 -march=native $(INCLUDE)

BIN := bin/ultramanager

all: $(BIN)

$(BIN): $(OBJ) | bin
	g++ $(OBJ) $(CFLAGS_DEBUG) -o $(BIN)

%.o: %.cpp
	g++ $(CFLAGS_DEBUG) -c $< -o $@

bin:
	mkdir -p bin

run: all
	./$(BIN)

clean:
	rm -f $(OBJ) $(BIN)
