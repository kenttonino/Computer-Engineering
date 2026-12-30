#ifndef SRC_COMPUTER_ARCHITECTURE_INSTRUCTION_CYCLE_POSITION_H
#define SRC_COMPUTER_ARCHITECTURE_INSTRUCTION_CYCLE_POSITION_H

// Functions that give the vertical position of a given row in instruction memory, data memory, and registers.
extern float instruction_memory_y(int row_index);
extern float data_memory_y(int row_index);
extern float register_y(int row_index);

#endif
