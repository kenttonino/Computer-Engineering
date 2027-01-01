#include "./types.h"
#include "./step.h"
#include "./path.h"
#include "./position.h"
#include "./animation.h"

/* Build the micro-steps of the instruction at PC, using current state. */
State build_instruction(State state, Instruction program[]) {
  state.playback_multiplier = 1.0f;
  const Instruction *instruction = &program[state.program_counter];
  char packet_label_buffer[24];
  char packet_label_buffer_v2[24];
  Step *step;
  state.steps_count = state.step_current_index = 0;
  state.step_progress = 0;

  step = add_step(FETCH, NONE, 0, 0, "PC sends the instruction address to Instruction Memory", &state.current_instruction_steps[state.steps_count++]);
  snprintf(packet_label_buffer, sizeof packet_label_buffer, "addr %d", state.program_counter);
  PATH(step, packet_label_buffer, {400,645}, {1150,645});

  step = add_step(FETCH, SET_INSTRUCTION_REGISTER, 0, state.program_counter, "Instruction travels back into the Instruction Register", &state.current_instruction_steps[state.steps_count++]);
  PATH(step, instruction->text, {1150,instruction_memory_y(state.program_counter)}, {1070,instruction_memory_y(state.program_counter)}, {1070,560}, {265,560}, {265,510});

  step = add_step(FETCH, INCREMENT_PROGRAM_COUNTER, 0, 0, "PC increments: it now points at the next instruction", &state.current_instruction_steps[state.steps_count++]);
  PATH(step, "+1", {265,600}, {265,690});

  step = add_step(DECODE, NONE, 0, 0, "Control Unit decodes the opcode and operands", &state.current_instruction_steps[state.steps_count++]);
  PATH(step, instruction->text, {400,465}, {520,465});

  switch (instruction->operation) {
  case OPERATION_LOAD:
    step = add_step(EXECUTE, NONE, 0, 0, "Address goes out to Data Memory", &state.current_instruction_steps[state.steps_count++]);
    snprintf(packet_label_buffer, sizeof packet_label_buffer, "read [%d]", instruction->b_operand);
    PATH(step, packet_label_buffer, {780,465}, {1070,465}, {1070,data_memory_y(instruction->b_operand)}, {1150,data_memory_y(instruction->b_operand)});
    step = add_step(STORE, SET_REGISTER, instruction->a_operand, state.data_memory[instruction->b_operand], "Value is written into a register", &state.current_instruction_steps[state.steps_count++]);
    snprintf(packet_label_buffer, sizeof packet_label_buffer, "%d", state.data_memory[instruction->b_operand]);
    PATH(step, packet_label_buffer, {1150,data_memory_y(instruction->b_operand)}, {1070,data_memory_y(instruction->b_operand)}, {1070,130},
         {460,130}, {460,register_y(instruction->a_operand)}, {400,register_y(instruction->a_operand)});
    break;
  case OPERATION_ADD:
    step = add_step(EXECUTE, NONE, 0, 0, "Register operands feed the ALU", &state.current_instruction_steps[state.steps_count++]);
    snprintf(packet_label_buffer, sizeof packet_label_buffer, "%d", state.data_memory[instruction->b_operand]);
    snprintf(packet_label_buffer_v2, sizeof packet_label_buffer_v2, "%d", state.data_memory[instruction->c_operand]);
    PATH(step, packet_label_buffer, {400,register_y(instruction->b_operand)}, {500,290}, {620,290});
    PATH(step, packet_label_buffer_v2, {400,register_y(instruction->c_operand)}, {500,210}, {620,210});
    step = add_step(STORE, SET_REGISTER, instruction->a_operand, state.data_memory[instruction->b_operand] + state.registers[instruction->c_operand],
                 "ALU result is written back to a register", &state.current_instruction_steps[state.steps_count++]);
    snprintf(packet_label_buffer, sizeof packet_label_buffer, "%d", state.registers[instruction->b_operand] + state.registers[instruction->c_operand]);
    PATH(step, packet_label_buffer, {860,250}, {920,250}, {920,130}, {460,130},
         {460,register_y(instruction->a_operand)}, {400,register_y(instruction->a_operand)});
    break;
  case OPERATION_STORE:
    step = add_step(STORE, SET_MEMORY, instruction->b_operand, state.registers[instruction->a_operand], "Register value is stored into Data Memory", &state.current_instruction_steps[state.steps_count++]);
    snprintf(packet_label_buffer, sizeof packet_label_buffer, "%d", state.registers[instruction->a_operand]);
    PATH(step, packet_label_buffer, {400,register_y(instruction->a_operand)}, {460,register_y(instruction->a_operand)}, {460,370},
         {1070,370}, {1070,data_memory_y(instruction->b_operand)}, {1150,data_memory_y(instruction->b_operand)});
    break;
  case OPERATION_OUTPUT:
    step = add_step(STORE, SET_OUTPUT, 0, state.registers[instruction->a_operand], "Result is sent to an output device", &state.current_instruction_steps[state.steps_count++]);
    snprintf(packet_label_buffer, sizeof packet_label_buffer, "%d", state.registers[instruction->a_operand]);
    PATH(step, packet_label_buffer, {400,register_y(instruction->a_operand)}, {460,register_y(instruction->a_operand)}, {460,370},
         {1070,370}, {1070,120}, {1150,120});
    break;
  case OPERATION_HALT:
    add_step(EXECUTE, HALT, 0, 0, "HALT: the clock stops doing useful work. Press R.", &state.current_instruction_steps[state.steps_count++]);
    break;
  }

  return state;
}

State reset(State state, Instruction program[]) {
  state.program_counter = 0;
  state.has_output = 0;
  state.instruction_register[0] = '\0';
  memset(state.registers, 0, sizeof state.registers);
  state.data_memory[0] = 5;
  state.data_memory[1] = 7;
  state.data_memory[2] = 0;
  state.data_memory[3] = 0;
  state = build_instruction(state, (Instruction *)program);
  return state;
}

State commit(State state, Instruction program[]) {
  Step *s = &state.current_instruction_steps[state.step_current_index];
  switch (s->machine_state_effect) {
    case SET_INSTRUCTION_REGISTER:
      snprintf(state.instruction_register, sizeof state.instruction_register, "%s", program[s->value].text);
      break;
    case INCREMENT_PROGRAM_COUNTER:
      state.program_counter++;
      break;
    case SET_REGISTER:
      state.registers[s->destination] = s->value;
      break;
    case SET_MEMORY:
      state.data_memory[s->destination] = s->value;
      break;
    case SET_OUTPUT:
      state.output_device_value = s->value;
      state.has_output = 1;
      break;
    case HALT:
      s->instruction_cycle_phase = HALTED;
      return state;
    case NONE:
      break;
  }

  state.step_progress = 0;
  if (++state.step_current_index < state.steps_count) {
    return state;
  }

  state = build_instruction(state, (Instruction *) program);
  return state;
}

State update(State state, Instruction program[], float dt) {
  static float hold;
  if (state.paused || state.current_instruction_steps[state.step_current_index].instruction_cycle_phase == HALTED) {
    return state;
  }

  state.step_progress += dt * state.playback_multiplier / 1.8f;
  if (state.step_progress < 1.0f) {
    return state;
  }

  state.step_progress = 1.0f;
  hold += dt * state.playback_multiplier;
  if (hold > 0.6f) {
    hold = 0;
    state = commit(state, (Instruction *)program);
  }

  return state;
}
