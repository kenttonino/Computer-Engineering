CXX = gcc -g -std=gnu11
WARNING_FLAGS = -Wall -Wextra -Wpedantic
GL_CFLAGS := ${shell pkg-config --cflags glfw3 glew gl}
GL_LIBS := ${shell pkg-config --libs glfw3 glew gl}
MATH_LIBS := -lglfw -L/usr/lib64 -lGLEW -lX11 -lGLU -lGL -lm
PWD = ${shell pwd}

HEADERS_GLOBAL = -I${PWD}/utils_glfw
SOURCE_GLOBAL = ${wildcard ./utils_glfw/*.c}
