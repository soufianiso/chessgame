CC = gcc 
CFLAGS = -Wall -Wextra -std=c99 -g -O0
RAYLIB_PATH = raylib/src
RAYLIB_LIB = $(RAYLIB_PATH)/libraylib.a
LIBS = $(RAYLIB_LIB) -lGL -lm -lpthread -ldl -lrt -lX11
DEBUG_FLAGS = -ggdb3 -DDEBUG -fsanitize=address -fsanitize=undefined
RELEASE_FLAGS = -O2 -DNDEBUG

SOURCE = main.c chess_game.c chess_render.c chess_input.c arena/arena.c 
TARGET = chess

$(RAYLIB_LIB):
	@echo "Building Raylib..."
	@cd raylib/src && $(MAKE) PLATFORM=PLATFORM_DESKTOP

debug: $(RAYLIB_LIB) $(SOURCE)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) -o debug $(SOURCE) $(LIBS)

release: $(RAYLIB_LIB) $(SOURCE)
	$(CC) $(CFLAGS) $(RELEASE_FLAGS) -o $(TARGET) $(SOURCE) $(LIBS)

clean:
	rm -f $(TARGET) debug

