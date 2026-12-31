#ifndef SRC_COMPUTER_ARCHITECTURE_INSTRUCTION_CYCLE_H
#define SRC_COMPUTER_ARCHITECTURE_INSTRUCTION_CYCLE_H
#include <stdio.h>
#include <string.h>
#include "./types.h"
#define PATH(s, label, ...) add_path(s, label, (int)(sizeof((Point[]){__VA_ARGS__}) / sizeof(Point)), (Point[]){__VA_ARGS__})

// Attaches one route, and the packet that travels it, to a step.
extern void add_path(
  Step *step,
  const char *label,
  int points_count,
  const Point *points
);

#endif
