#include <stdio.h>
#include <string.h>
#include "./instruction-cycle/instruction-cycle.h"

int main(int argc, char** argv) {
  if (argc == 1) {
    printf("Pass the argument, its required. \n");
    return 1;
  }

  if (strcmp(argv[1], "--show=") == 0) {
    printf("Pass --show value, its required. \n");
    return 1;
  }

  // Extract the show argument value.
  char* argument = argv[1];
  memmove(argument, argument + 7, strlen(argument));

  // ----------------------------------- //
  //                                     //
  // An example for fetch-execute cycle. //
  //                                     //
  // ----------------------------------- //
  if (strcmp(argument, "instruction-cycle") == 0) {
    instruction_cycle();
    return 0;
  }

  return 0;
}
