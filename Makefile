# Compiler
CXX = gcc
L_LIBS = -lraylib -lm -lpthread -ldl -lrt -lX11

# Targets
L_TARGET = fish


# Source Files for the Game
SRCS_GAME = main.c
L_OBJS_GAME = $(SRCS_GAME:.c=.o)

# Default Rule
all: l

# Linux Build for the Game
l: $(SRCS_GAME)
	@echo "Building for Linux (Game)..."
	$(CXX) $(CXXFLAGS) $(SRCS_GAME) -o $(L_TARGET) $(L_LIBS)
	@echo "Linux Build Complete: $(L_TARGET)"


.PHONY: all w l clean sc sp w_mapper l_mapper
