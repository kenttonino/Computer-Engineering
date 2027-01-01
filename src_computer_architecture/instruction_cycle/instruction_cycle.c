#include <GLFW/glfw3.h>
#include <stb/stb_easy_font.h>
#include <stdio.h>
#include <string.h>
#include "./routine.h"
#include "./animation.h"

#define WIDTH 1600.0f
#define HEIGHT 900.0f

// A fixed list of instructions that plays the role of instruction memory.
static const Instruction program[] = {
  { OPERATION_LOAD, 0, 0, 0, "LOAD R0, [0]" },
  { OPERATION_LOAD, 1, 1, 0, "LOAD R1, [1]" },
  { OPERATION_ADD,  2, 0, 1, "ADD R2, R0, R1" },
  { OPERATION_STORE, 2, 2, 0, "STORE [2], R2" },
  { OPERATION_OUTPUT, 2, 0, 0, "OUT R2" },
  { OPERATION_HALT, 0, 0, 0, "HALT" },
};

// Global state management for this program.
State state;


/* keep the 16:9 scene undistorted on any screen */
static void reshape(int w, int h) {
  float k = fminf(w / WIDTH, h / HEIGHT);
  int vw = (int)(WIDTH * k), vh = (int)(HEIGHT * k);
  glViewport((w - vw) / 2, (h - vh) / 2, vw, vh);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(0, WIDTH, 0, HEIGHT, -1, 1);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
  glLineWidth(fmaxf(1.0f, 2.0f * k));
}

static void update(float dt) {
  static float hold;
  if (state.paused || state.current_instruction_steps[state.step_current_index].instruction_cycle_phase == HALTED) {
    return;
  }

  state.step_progress += dt * state.playback_multiplier / 1.8f;
  if (state.step_progress < 1.0f) {
    return;
  }

  state.step_progress = 1.0f;
  hold += dt * state.playback_multiplier;
  if (hold > 0.6f) {
    hold = 0;
    state = commit(state, (Instruction *)program);
  }
}

static void toggle_fullscreen(GLFWwindow *win) {
  if (glfwGetWindowMonitor(win)) {
    glfwSetWindowMonitor(win, NULL, 100, 100, 1280, 720, 0);
  } else {
    GLFWmonitor *m = glfwGetPrimaryMonitor();
    const GLFWvidmode *v = glfwGetVideoMode(m);
    glfwSetWindowMonitor(win, m, 0, 0, v->width, v->height, v->refreshRate);
  }
}

static void key(GLFWwindow *win, int k, int scancode, int action, int mods) {
  (void)scancode;
  (void)mods;

  if (action != GLFW_PRESS) {
    return;
  }

  switch (k) {
    case GLFW_KEY_SPACE:
      state.paused = !state.paused;
      break;
    case GLFW_KEY_N:
      if (state.current_instruction_steps[state.step_current_index].instruction_cycle_phase != HALTED) {
        state = commit(state, (Instruction *)program);
      }

      state.paused = 1;
      break;
    case GLFW_KEY_EQUAL:
    case GLFW_KEY_KP_ADD:
      state.playback_multiplier = fminf(state.playback_multiplier * 1.25f, 5.0f);
      break;
    case GLFW_KEY_MINUS:
    case GLFW_KEY_KP_SUBTRACT:
      state.playback_multiplier = fmaxf(state.playback_multiplier / 1.25f, 0.2f);
      break;
    case GLFW_KEY_R:
      state = reset(state, (Instruction *)program);
      break;
    case GLFW_KEY_F:
      toggle_fullscreen(win);
      break;
    case GLFW_KEY_Q:
    case GLFW_KEY_ESCAPE:
      glfwSetWindowShouldClose(win, 1);
      break;
  }
}

void instruction_cycle(void) {
  if (!glfwInit()) { fputs("glfwInit failed\n", stderr); return; }
  glfwWindowHint(GLFW_SAMPLES, 4);
  GLFWmonitor *m = glfwGetPrimaryMonitor();
  const GLFWvidmode *v = glfwGetVideoMode(m);
  GLFWwindow *win = glfwCreateWindow(v->width, v->height, "Instruction Cycle", m, NULL);
  if (!win) { fputs("window creation failed\n", stderr); glfwTerminate(); return; }
  glfwMakeContextCurrent(win);
  glfwSwapInterval(1);
  glfwSetKeyCallback(win, key);
  glClearColor(0, 0, 0, 1);
  glEnable(GL_LINE_SMOOTH);
  state = reset(state, (Instruction *)program);

  double last = glfwGetTime();
  while (!glfwWindowShouldClose(win)) {
    double now = glfwGetTime();
    update((float)(now - last));
    last = now;
    int w, h;
    glfwGetFramebufferSize(win, &w, &h);
    reshape(w, h);
    display(state, (Instruction *)program, WIDTH);
    glfwSwapBuffers(win);
    glfwPollEvents();
  }
  glfwTerminate();
}
