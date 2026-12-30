#ifndef SRC_COMPUTER_ARCHITECTURE_INSTRUCTION_CYCLE_VARIABLES_H
#define SRC_COMPUTER_ARCHITECTURE_INSTRUCTION_CYCLE_VARIABLES_H
#include "./types.h"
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

// State of the simulated machine.
// registers -> R0 to R3
// data_memory -> Address 0 to 3
// output_device_value -> Number shown on output device.
// has_out -> 1 has been output.
static int program_counter;
static int registers[4];
static int data_memory[4];
static int output_device_value;
static int has_output;

// Represent the playback state.
// Which steps make up the current instruction, which one is playing, how far along it is, and how fast it runs.
static char instruction_register[24];
static Step current_instruction_steps[10];
static int steps_count;
static int step_current_index;
static float step_progress;
static float playback_multiplier = 1.0f;
static int paused;

#endif
