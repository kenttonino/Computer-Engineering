#include <GLFW/glfw3.h>
#include <stb/stb_easy_font.h>
#include <stdio.h>
#include <string.h>
#include "./types.h"

// Claims the next free slot in steps.
Step *add_step(
  InstructionCyclePhase instruction_cycle_phase,
  MachineStateEffect machine_state_effect,
  int destination_index,
  int machine_state_effect_value,
  const char *caption_text,
  Step *step
) {
  memset(step, 0, sizeof *step);

  step->instruction_cycle_phase = instruction_cycle_phase;
  step->machine_state_effect = machine_state_effect;
  step->destination = destination_index;
  step->value = machine_state_effect_value;

  snprintf(step->caption, sizeof step->caption, "%s", caption_text);
  return step;
}
