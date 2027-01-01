#ifndef SRC_COMPUTER_ARCHITECTURE_INSTRUCTION_CYCLE_ROUTINE_H
#define SRC_COMPUTER_ARCHITECTURE_INSTRUCTION_CYCLE_ROUTINE_H
#include <GLFW/glfw3.h>
#include "./types.h"

extern State build_instruction(State state, Instruction program[]);
extern State reset(State state, Instruction program[]);
extern State commit(State state, Instruction program[]);
extern State update(State state, Instruction program[], float dt);

#endif
