CXX = gcc -g -std=gnu11
WARNING_FLAGS = -Wall -Wextra -Wpedantic
GL_CFLAGS := ${shell pkg-config --cflags glfw3 glew gl}
GL_LIBS := ${shell pkg-config --libs glfw3 glew gl}
MATH_LIBS := -lglfw -L/usr/lib64 -lGLEW -lX11 -lGLU -lGL -lm
PWD = ${shell pwd}

HEADERS_GLOBAL = -I${PWD}/utils_glfw
SOURCE_GLOBAL = ${wildcard ./utils_glfw/*.c}

.PHONY: build-computer-architecture computer-architecture
HEADERS_COMPUTER_ARCHITECTURE = -I${PWD}/src_computer_architecture/instruction_cycle
SOURCE_COMPUTER_ARCHITECTURE = ${wildcard ./src_computer_architecture/instruction-cycle/*.c}
build-computer-architecture:
	${CXX} ${WARNING_FLAGS} ${HEADERS_GLOBAL} ${HEADERS_COMPUTER_ARCHITECTURE} ./src_computer_architecture/main.c ${GL_CFLAGS} ${SOURCE_GLOBAL} ${SOURCE_COMPUTER_ARCHITECTURE} -o ./build/src_computer_architecture ${GL_LIBS} ${MATH_LIBS}
computer-architecture: build-computer-architecture
	./build/src_computer_architecture --animate=${animate}
