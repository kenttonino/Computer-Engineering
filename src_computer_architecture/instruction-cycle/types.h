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

typedef struct {
  Point point[6];
  int count;
  char label[24];
} Path;

typedef enum {
  FETCH,
  DECODE,
  EXECUTE,
  STORE,
  HALTED
} InstructionCyclePhase;

#endif
