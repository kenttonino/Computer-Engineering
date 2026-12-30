#include <stdio.h>
#include <string.h>
#include "./types.h"

// Attaches one route, and the packet that travels it, to a step.
void add_path(
  Step *step,
  const char *label,
  int points_count,
  const Point *points
) {
  Path *path = &step->path[step->path_count++];
  path->count = points_count;
  memcpy(path->point, points, points_count * sizeof *points);
  snprintf(path->label, sizeof path->label, "%s", label);
}
