#ifndef SRC_COMPUTER_ARCHITECTURE_INSTRUCTION_CYCLE_ANIMATION_H
#define SRC_COMPUTER_ARCHITECTURE_INSTRUCTION_CYCLE_ANIMATION_H
#include <GLFW/glfw3.h>
#include "./types.h"

extern float text_width(const char *s, float h);
extern void text(float x, float y, float h, int centered, const char *s);
extern void quad(GLenum mode, float x, float y, float w, float h);
extern void box(float x, float y, float w, float h, const char *title, int on);
extern void polyline(const Point *p, int n);
extern Point along(const Path *path, float f);
extern void display(State state, Instruction program[], float WIDTH);
extern void reshape(int w, int h, float WIDTH, float HEIGHT);
extern void toggle_fullscreen(GLFWwindow *win);

#endif
