// Functions that give the vertical position of a given row in instruction memory, data memory, and registers.
float instruction_memory_y(int row_index) { return 685.0f - row_index * 40.0f; }
float data_memory_y(int row_index) { return 348.0f - row_index * 33.0f; }
float register_y(int row_index)  { return 290.0f - row_index * 38.0f; }
