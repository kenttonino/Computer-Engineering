#ifndef SRC_COMPUTER_ARCHITECTURE_INSTRUCTION_CYCLE_STEP_H
#define SRC_COMPUTER_ARCHITECTURE_INSTRUCTION_CYCLE_STEP_H
#include <GLFW/glfw3.h>
#include <stb/stb_easy_font.h>
#include <stdio.h>
#include <string.h>
#include "./types.h"
#include "./variables.h"

// Claims the next free slot in steps.
extern Step *add_step(
  InstructionCyclePhase instruction_cycle_phase,
  MachineStateEffect machine_state_effect,
  int destination_index,
  int machine_state_effect_value,
  const char *caption_text,
  Step *step
);

#endif
