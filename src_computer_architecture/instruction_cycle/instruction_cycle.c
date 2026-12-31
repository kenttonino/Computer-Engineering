#include <GLFW/glfw3.h>
#include <stb/stb_easy_font.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "./types.h"
#include "./position.h"
#include "./step.h"
#include "./path.h"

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

State state;

// Represent the playback state.
// Which steps make up the current instruction, which one is playing, how far along it is, and how fast it runs.
static int paused;

/* Build the micro-steps of the instruction at PC, using current state. */
static void build_instruction(void) {
  state.playback_multiplier = 1.0f;
  const Instruction *instruction = &program[state.program_counter];
  char packet_label_buffer[24];
  char packet_label_buffer_v2[24];
  Step *step;
  state.steps_count = state.step_current_index = 0;
  state.step_progress = 0;

  step = add_step(FETCH, NONE, 0, 0, "PC sends the instruction address to Instruction Memory", &state.current_instruction_steps[state.steps_count++]);
  snprintf(packet_label_buffer, sizeof packet_label_buffer, "addr %d", state.program_counter);
  PATH(step, packet_label_buffer, {400,645}, {1150,645});

  step = add_step(FETCH, SET_INSTRUCTION_REGISTER, 0, state.program_counter, "Instruction travels back into the Instruction Register", &state.current_instruction_steps[state.steps_count++]);
  PATH(step, instruction->text, {1150,instruction_memory_y(state.program_counter)}, {1070,instruction_memory_y(state.program_counter)}, {1070,560}, {265,560}, {265,510});

  step = add_step(FETCH, INCREMENT_PROGRAM_COUNTER, 0, 0, "PC increments: it now points at the next instruction", &state.current_instruction_steps[state.steps_count++]);
  PATH(step, "+1", {265,600}, {265,690});

  step = add_step(DECODE, NONE, 0, 0, "Control Unit decodes the opcode and operands", &state.current_instruction_steps[state.steps_count++]);
  PATH(step, instruction->text, {400,465}, {520,465});

  switch (instruction->operation) {
  case OPERATION_LOAD:
    step = add_step(EXECUTE, NONE, 0, 0, "Address goes out to Data Memory", &state.current_instruction_steps[state.steps_count++]);
    snprintf(packet_label_buffer, sizeof packet_label_buffer, "read [%d]", instruction->b_operand);
    PATH(step, packet_label_buffer, {780,465}, {1070,465}, {1070,data_memory_y(instruction->b_operand)}, {1150,data_memory_y(instruction->b_operand)});
    step = add_step(STORE, SET_REGISTER, instruction->a_operand, state.data_memory[instruction->b_operand], "Value is written into a register", &state.current_instruction_steps[state.steps_count++]);
    snprintf(packet_label_buffer, sizeof packet_label_buffer, "%d", state.data_memory[instruction->b_operand]);
    PATH(step, packet_label_buffer, {1150,data_memory_y(instruction->b_operand)}, {1070,data_memory_y(instruction->b_operand)}, {1070,130},
         {460,130}, {460,register_y(instruction->a_operand)}, {400,register_y(instruction->a_operand)});
    break;
  case OPERATION_ADD:
    step = add_step(EXECUTE, NONE, 0, 0, "Register operands feed the ALU", &state.current_instruction_steps[state.steps_count++]);
    snprintf(packet_label_buffer, sizeof packet_label_buffer, "%d", state.data_memory[instruction->b_operand]);
    snprintf(packet_label_buffer_v2, sizeof packet_label_buffer_v2, "%d", state.data_memory[instruction->c_operand]);
    PATH(step, packet_label_buffer, {400,register_y(instruction->b_operand)}, {500,290}, {620,290});
    PATH(step, packet_label_buffer_v2, {400,register_y(instruction->c_operand)}, {500,210}, {620,210});
    step = add_step(STORE, SET_REGISTER, instruction->a_operand, state.data_memory[instruction->b_operand] + state.registers[instruction->c_operand],
                 "ALU result is written back to a register", &state.current_instruction_steps[state.steps_count++]);
    snprintf(packet_label_buffer, sizeof packet_label_buffer, "%d", state.registers[instruction->b_operand] + state.registers[instruction->c_operand]);
    PATH(step, packet_label_buffer, {860,250}, {920,250}, {920,130}, {460,130},
         {460,register_y(instruction->a_operand)}, {400,register_y(instruction->a_operand)});
    break;
  case OPERATION_STORE:
    step = add_step(STORE, SET_MEMORY, instruction->b_operand, state.registers[instruction->a_operand], "Register value is stored into Data Memory", &state.current_instruction_steps[state.steps_count++]);
    snprintf(packet_label_buffer, sizeof packet_label_buffer, "%d", state.registers[instruction->a_operand]);
    PATH(step, packet_label_buffer, {400,register_y(instruction->a_operand)}, {460,register_y(instruction->a_operand)}, {460,370},
         {1070,370}, {1070,data_memory_y(instruction->b_operand)}, {1150,data_memory_y(instruction->b_operand)});
    break;
  case OPERATION_OUTPUT:
    step = add_step(STORE, SET_OUTPUT, 0, state.registers[instruction->a_operand], "Result is sent to an output device", &state.current_instruction_steps[state.steps_count++]);
    snprintf(packet_label_buffer, sizeof packet_label_buffer, "%d", state.registers[instruction->a_operand]);
    PATH(step, packet_label_buffer, {400,register_y(instruction->a_operand)}, {460,register_y(instruction->a_operand)}, {460,370},
         {1070,370}, {1070,120}, {1150,120});
    break;
  case OPERATION_HALT:
    add_step(EXECUTE, HALT, 0, 0, "HALT: the clock stops doing useful work. Press R.", &state.current_instruction_steps[state.steps_count++]);
    break;
  }
}

static void reset(void) {
  state.program_counter = 0;
  state.has_output = 0;
  state.instruction_register[0] = '\0';
  memset(state.registers, 0, sizeof state.registers);
  state.data_memory[0] = 5;
  state.data_memory[1] = 7;
  state.data_memory[2] = 0;
  state.data_memory[3] = 0;
  build_instruction();
}

static void commit(void) {
  Step *s = &state.current_instruction_steps[state.step_current_index];
  switch (s->machine_state_effect) {
  case SET_INSTRUCTION_REGISTER:  snprintf(state.instruction_register, sizeof state.instruction_register, "%s", program[s->value].text); break;
  case INCREMENT_PROGRAM_COUNTER: state.program_counter++; break;
  case SET_REGISTER: state.registers[s->destination] = s->value; break;
  case SET_MEMORY: state.data_memory[s->destination] = s->value; break;
  case SET_OUTPUT: state.output_device_value = s->value; state.has_output = 1; break;
  case HALT:    s->instruction_cycle_phase = HALTED; return;
  case NONE:    break;
  }
  state.step_progress = 0;
  if (++state.step_current_index < state.steps_count) return;
  /* build_instruction reads prog[pc]; PC was incremented during fetch */
  build_instruction();
}

/* ---------- drawing ---------- */
static float text_width(const char *s, float h) {
    return stb_easy_font_width((char *)s) * h / 8.0f;
}

/* stb_easy_font emits quads in y-down coordinates, 16 bytes per vertex */
static void text(float x, float y, float h, int centered, const char *s) {
    static char vbuf[64 * 1024];
    float k = h / 8.0f;
    if (centered) x -= text_width(s, h) / 2;
    int n = stb_easy_font_print(0, 0, (char *)s, NULL, vbuf, sizeof vbuf);
    glPushMatrix();
    glTranslatef(x, y + 7 * k, 0);
    glScalef(k, -k, 1);
    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(2, GL_FLOAT, 16, vbuf);
    glDrawArrays(GL_QUADS, 0, n * 4);
    glDisableClientState(GL_VERTEX_ARRAY);
    glPopMatrix();
}

static void quad(GLenum mode, float x, float y, float w, float h) {
    glBegin(mode);
    glVertex2f(x, y); glVertex2f(x+w, y); glVertex2f(x+w, y+h); glVertex2f(x, y+h);
    glEnd();
}

static void box(float x, float y, float w, float h, const char *title, int on) {
    if (on) glColor3f(0.10f, 0.20f, 0.30f); else glColor3f(0.04f, 0.04f, 0.06f);
    quad(GL_QUADS, x, y, w, h);
    if (on) glColor3f(0.3f, 0.8f, 1.0f); else glColor3f(0.45f, 0.45f, 0.5f);
    quad(GL_LINE_LOOP, x, y, w, h);
    text(x + w/2, y + h + 8, 15, 1, title);
}

static void polyline(const Point *p, int n) {
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i < n; i++) glVertex2f(p[i].x, p[i].y);
    glEnd();
}

/* point at fraction f of the polyline's length */
static Point along(const Path *path, float f) {
    float total = 0;
    for (int i = 1; i < path->count; i++)
        total += hypotf(path->point[i].x - path->point[i-1].x, path->point[i].y - path->point[i-1].y);
    float d = f * total;
    for (int i = 1; i < path->count; i++) {
        float dx = path->point[i].x - path->point[i-1].x, dy = path->point[i].y - path->point[i-1].y;
        float len = hypotf(dx, dy);
        if (d <= len && len > 0)
            return (Point){path->point[i-1].x + dx*d/len, path->point[i-1].y + dy*d/len};
        d -= len;
    }
    return path->point[path->count - 1];
}

static void display(void) {
    const Step *s = &state.current_instruction_steps[state.step_current_index];
    InstructionCyclePhase instruction_cycle_phase = s->instruction_cycle_phase;
    const Instruction *in = &program[s->machine_state_effect == INCREMENT_PROGRAM_COUNTER || instruction_cycle_phase == FETCH ? state.program_counter : state.program_counter - 1];
    char buf[64];
    static const char *names[] = {"FETCH", "DECODE", "EXECUTE", "STORE"};

    glClear(GL_COLOR_BUFFER_BIT);

    for (int i = 0; i < 4; i++) {
        float x = 420 + i * 200.0f;
        if (instruction_cycle_phase == (InstructionCyclePhase)i) glColor3f(1.0f, 0.75f, 0.2f); else glColor3f(0.35f, 0.35f, 0.35f);
        quad(GL_LINE_LOOP, x, 830, 160, 45);
        text(x + 80, 842, 20, 1, names[i]);
    }

    glColor3f(0.3f, 0.3f, 0.35f);
    quad(GL_LINE_LOOP, 80, 110, 920, 640);
    text(100, 720, 20, 0, "CPU");

    box(130, 600, 270, 90, "Program Counter", instruction_cycle_phase == FETCH);
    box(130, 420, 270, 90, "Instruction Register", instruction_cycle_phase == FETCH || instruction_cycle_phase == DECODE);
    box(520, 420, 260, 90, "Control Unit", instruction_cycle_phase == DECODE);
    box(130, 160, 270, 165, "Registers", instruction_cycle_phase == STORE && s->machine_state_effect == SET_REGISTER);
    box(620, 170, 240, 160, "ALU", instruction_cycle_phase == EXECUTE && in->operation == OPERATION_ADD);
    box(1150, 465, 370, 260, "Instruction Memory", instruction_cycle_phase == FETCH);
    box(1150, 225, 370, 150, "Data Memory", s->machine_state_effect == SET_MEMORY || (in->operation == OPERATION_LOAD && instruction_cycle_phase >= EXECUTE));
    box(1150, 60, 370, 115, "Output Device (screen)", s->machine_state_effect == SET_OUTPUT);

    glColor3f(1, 1, 1);
    snprintf(buf, sizeof buf, "%d", state.program_counter);
    text(265, 630, 30, 1, buf);
    text(265, 455, 22, 1, state.instruction_register[0] ? state.instruction_register : "----");
    if (instruction_cycle_phase == DECODE || instruction_cycle_phase == EXECUTE || instruction_cycle_phase == STORE) {
        static const char *ops[] = {"op: LOAD", "op: ADD", "op: STORE", "op: OUT", "op: HALT"};
        text(650, 455, 22, 1, ops[in->operation]);
    }
    for (int i = 0; i < 4; i++) {
        snprintf(buf, sizeof buf, "R%d = %d", i, state.registers[i]);
        text(200, register_y(i) - 9, 20, 0, buf);
        snprintf(buf, sizeof buf, "[%d]  %d", i, state.data_memory[i]);
        text(1180, data_memory_y(i) - 9, 20, 0, buf);
    }
    text(740, 240, 40, 1, "+");
    for (int i = 0; i < 6; i++) {
        if (&program[i] == in) glColor3f(1.0f, 0.75f, 0.2f); else glColor3f(0.8f, 0.8f, 0.8f);
        snprintf(buf, sizeof buf, "%d:  %s", i, program[i].text);
        text(1170, instruction_memory_y(i) - 9, 19, 0, buf);
    }
    if (state.has_output) {
        glColor3f(0.4f, 1.0f, 0.5f);
        snprintf(buf, sizeof buf, "%d", state.output_device_value);
        text(1335, 95, 46, 1, buf);
    }

    /* data in flight */
    float f = state.step_progress * state.step_progress * (3 - 2 * state.step_progress); /* smoothstep */
    for (int i = 0; i < s->path_count; i++) {
        const Path *path = &s->path[i];
        glColor3f(0.2f, 0.5f, 0.7f);
        polyline(path->point, path->count);
        Point q = along(path, f);
        float w = text_width(path->label, 18) + 20;
        glColor3f(1.0f, 0.75f, 0.2f);
        quad(GL_QUADS, q.x - w/2, q.y - 16, w, 32);
        glColor3f(0, 0, 0);
        text(q.x, q.y - 9, 18, 1, path->label);
    }

    glColor3f(0.9f, 0.9f, 0.9f);
    text(WIDTH / 2, 60 + 8, 20, 1, s->caption);
    glColor3f(0.45f, 0.45f, 0.45f);
    text(WIDTH / 2, 18, 15, 1,
         "SPACE pause   N next step   +/- speed   R reset   F fullscreen   Q quit");
}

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
    if (paused || state.current_instruction_steps[state.step_current_index].instruction_cycle_phase == HALTED) return;
    state.step_progress += dt * state.playback_multiplier / 1.8f;                     /* travel time */
    if (state.step_progress < 1.0f) return;
    state.step_progress = 1.0f;
    hold += dt * state.playback_multiplier;
    if (hold > 0.6f) { hold = 0; commit(); }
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
    (void)scancode; (void)mods;
    if (action != GLFW_PRESS) return;
    switch (k) {
    case GLFW_KEY_SPACE: paused = !paused; break;
    case GLFW_KEY_N: if (state.current_instruction_steps[state.step_current_index].instruction_cycle_phase != HALTED) commit(); paused = 1; break;
    case GLFW_KEY_EQUAL: case GLFW_KEY_KP_ADD: state.playback_multiplier = fminf(state.playback_multiplier * 1.25f, 5.0f); break;
    case GLFW_KEY_MINUS: case GLFW_KEY_KP_SUBTRACT: state.playback_multiplier = fmaxf(state.playback_multiplier / 1.25f, 0.2f); break;
    case GLFW_KEY_R: reset(); break;
    case GLFW_KEY_F: toggle_fullscreen(win); break;
    case GLFW_KEY_Q: case GLFW_KEY_ESCAPE: glfwSetWindowShouldClose(win, 1); break;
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
    reset();

    double last = glfwGetTime();
    while (!glfwWindowShouldClose(win)) {
        double now = glfwGetTime();
        update((float)(now - last));
        last = now;
        int w, h;
        glfwGetFramebufferSize(win, &w, &h);
        reshape(w, h);
        display();
        glfwSwapBuffers(win);
        glfwPollEvents();
    }
    glfwTerminate();
}
