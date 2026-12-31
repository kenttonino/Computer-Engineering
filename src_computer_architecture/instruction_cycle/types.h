/*
 *
 * You can think of the canvas like a cartesian plane.
 *
 * */

#ifndef COMPUTER_ARCHITECTURE_INSTRUCTION_CYCLE_TYPES_H
#define COMPUTER_ARCHITECTURE_INSTRUCTION_CYCLE_TYPES_H

// Position on the canvas.
typedef struct {
  float x;
  float y;
} Point;

// Describe one moving packet and the route it follows.
typedef struct {
  Point point[6];
  int count;
  char label[24];
} Path;

// Typical cycle of a computer architecture.
typedef enum {
  FETCH,
  DECODE,
  EXECUTE,
  STORE,
  HALTED
} InstructionCyclePhase;

// Lists of the possible changes to the machine state when a step finishes.
typedef enum {
  NONE,
  SET_INSTRUCTION_REGISTER,
  INCREMENT_PROGRAM_COUNTER,
  SET_REGISTER,
  SET_MEMORY,
  SET_OUTPUT,
  HALT
} MachineStateEffect;

// Handles one small action of the CPU.
// Which phase it belongs to, what data moves along which paths, what caption explains it.
// What state changes when it finishes.
typedef struct {
    InstructionCyclePhase instruction_cycle_phase;
    MachineStateEffect machine_state_effect;
    int destination;
    int value;

    Path path[2];
    int path_count;
    char caption[96];
} Step;

// Which operation an instruction performs.
typedef enum {
  OPERATION_LOAD,
  OPERATION_ADD,
  OPERATION_STORE,
  OPERATION_OUTPUT,
  OPERATION_HALT
} Operation;

// Stores one instruction of the program, so the animation knows what to execute and show.
typedef struct {
  Operation operation;
  int a_operand;
  int b_operand;
  int c_operand;
  const char *text;
} Instruction;

typedef struct {
  // State of the simulated machine.
  // registers -> R0 to R3
  // data_memory -> Address 0 to 3
  // output_device_value -> Number shown on output device.
  // has_out -> 1 has been output.
  int program_counter;
  int registers[4];
  int data_memory[4];
  int output_device_value;
  int has_output;

  // Represent the playback state.
  // Which steps make up the current instruction, which one is playing, how far along it is, and how fast it runs.
  char instruction_register[24];
  Step current_instruction_steps[10];
  int steps_count;
  int step_current_index;
  float step_progress;
  float playback_multiplier;
  int paused;
} State;

#endif
