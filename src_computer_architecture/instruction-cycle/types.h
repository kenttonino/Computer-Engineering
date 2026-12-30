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

#endif
