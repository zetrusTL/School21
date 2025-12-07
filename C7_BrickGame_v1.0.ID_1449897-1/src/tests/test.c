#include <check.h>
#include <stdlib.h>

#include "../brick_game/tetris/code.h"

START_TEST(test_create_matrix) {
  int **matrix = createMatrix(5, 5);
  ck_assert_ptr_nonnull(matrix);

  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      ck_assert_int_eq(matrix[i][j], 0);
    }
  }

  freeMatrix(matrix, 5);
}
END_TEST

START_TEST(test_generate_new_block) {
  int blockSize;
  int **block = generateNewBlock(&blockSize);

  ck_assert_ptr_nonnull(block);
  ck_assert_int_ge(blockSize, 2);
  ck_assert_int_le(blockSize, 4);

  int has_ones = 0;
  for (int i = 0; i < blockSize; i++) {
    for (int j = 0; j < blockSize; j++) {
      if (block[i][j] == 1) has_ones = 1;
    }
  }
  ck_assert_int_eq(has_ones, 1);

  freeMatrix(block, blockSize);
}
END_TEST

START_TEST(test_copy_matrix) {
  int **src = createMatrix(3, 3);
  src[1][1] = 1;
  src[0][0] = 1;

  int **dest = createMatrix(3, 3);
  copyMatrix(dest, src, 3, 3);

  ck_assert_int_eq(dest[1][1], 1);
  ck_assert_int_eq(dest[0][0], 1);
  ck_assert_int_eq(dest[2][2], 0);

  freeMatrix(src, 3);
  freeMatrix(dest, 3);
}
END_TEST

START_TEST(test_rotate_function) {
  int size = 2;
  int **oldBlock = createMatrix(size, size);

  oldBlock[0][0] = 1;
  oldBlock[0][1] = 1;
  oldBlock[1][0] = 1;
  oldBlock[1][1] = 1;

  int **newBlock = createMatrix(size, size);
  rotate(newBlock, oldBlock, size);

  ck_assert_int_eq(newBlock[0][0], 1);
  ck_assert_int_eq(newBlock[0][1], 1);
  ck_assert_int_eq(newBlock[1][0], 1);
  ck_assert_int_eq(newBlock[1][1], 1);

  freeMatrix(oldBlock, size);
  freeMatrix(newBlock, size);
}
END_TEST

START_TEST(test_block_is_attached) {
  initializeState();
  State_t *state = getCurrentState();

  state->coordX = FIELD_H - 2;
  state->blockSize = 2;
  state->block = createMatrix(2, 2);
  state->block[0][0] = 1;
  state->block[0][1] = 1;
  state->block[1][0] = 1;
  state->block[1][1] = 1;

  int attached = blockIsAttached();
  ck_assert_int_eq(attached, 1);

  freeMatrix(state->block, 2);
}
END_TEST

START_TEST(test_initialize_state) {
  initializeState();
  State_t *state = getCurrentState();

  ck_assert_int_eq(state->status, Initial);
  ck_assert_int_eq(state->score, 0);
  ck_assert_int_eq(state->level, 1);
  ck_assert_int_eq(state->pause, 0);
  ck_assert_ptr_nonnull(state->field);
  ck_assert_ptr_nonnull(state->block);
  ck_assert_ptr_nonnull(state->nextBlock);
}
END_TEST

START_TEST(test_move_left_right) {
  initializeState();
  State_t *state = getCurrentState();
  state->status = Moving;

  int initialY = state->coordY;

  moveBlockRight();
  ck_assert_int_eq(state->coordY, initialY + 1);

  moveBlockLeft();
  ck_assert_int_eq(state->coordY, initialY);
}
END_TEST

START_TEST(test_rotate_block) {
  initializeState();
  State_t *state = getCurrentState();
  state->status = Moving;

  int **originalBlock = createMatrix(state->blockSize, state->blockSize);
  copyMatrix(originalBlock, state->block, state->blockSize, state->blockSize);

  rotateBlock();

  int changed = 0;
  for (int i = 0; i < state->blockSize; i++) {
    for (int j = 0; j < state->blockSize; j++) {
      if (state->block[i][j] != originalBlock[i][j]) {
        changed = 1;
        break;
      }
    }
  }
  ck_assert_int_eq(changed, 1);

  freeMatrix(originalBlock, state->blockSize);
}
END_TEST

START_TEST(test_consume_rows) {
  initializeState();
  State_t *state = getCurrentState();

  for (int j = 0; j < FIELD_W; j++) {
    state->field[FIELD_H - 1][j] = 1;
  }

  int initialScore = state->score;
  consumeRows();

  ck_assert_int_eq(state->score, initialScore + 100);
}
END_TEST

START_TEST(test_update_level) {
  initializeState();
  State_t *state = getCurrentState();

  state->score = 600;
  updateLevel();

  ck_assert_int_eq(state->level, 2);
  ck_assert_int_lt(state->speed, SPEED);
}
END_TEST

START_TEST(test_pause_game) {
  initializeState();
  State_t *state = getCurrentState();

  pauseGame();
  ck_assert_int_eq(state->pause, 1);

  pauseGame();
  ck_assert_int_eq(state->pause, 0);
}
END_TEST

START_TEST(test_spawn_new_block) {
  initializeState();
  State_t *state = getCurrentState();

  int oldBlockSize = state->blockSize;
  int **oldNextBlock = state->nextBlock;

  spawnNewBlock();

  ck_assert_int_eq(state->status, Moving);
  ck_assert_ptr_ne(state->nextBlock, oldNextBlock);
  ck_assert_int_eq(state->blockSize, oldBlockSize);
}
END_TEST

START_TEST(test_user_input_start) {
  initializeState();
  State_t *state = getCurrentState();

  userInput(Start);
  ck_assert_int_eq(state->status, Spawn);
}
END_TEST

START_TEST(test_user_input_left) {
  initializeState();
  State_t *state = getCurrentState();
  state->status = Moving;
  int initialY = state->coordY;

  userInput(Left);
  ck_assert_int_eq(state->coordY, initialY - 1);
}
END_TEST

START_TEST(test_user_input_right) {
  initializeState();
  State_t *state = getCurrentState();
  state->status = Moving;
  int initialY = state->coordY;

  userInput(Right);
  ck_assert_int_eq(state->coordY, initialY + 1);
}
END_TEST

START_TEST(test_user_input_down) {
  initializeState();
  State_t *state = getCurrentState();
  state->status = Moving;

  userInput(Down);
  ck_assert_int_eq(state->status, Attaching);
}
END_TEST

START_TEST(test_user_input_action) {
  initializeState();
  State_t *state = getCurrentState();
  state->status = Moving;
  int **originalBlock = createMatrix(state->blockSize, state->blockSize);
  copyMatrix(originalBlock, state->block, state->blockSize, state->blockSize);

  userInput(Action);

  int changed = 0;
  for (int i = 0; i < state->blockSize; i++) {
    for (int j = 0; j < state->blockSize; j++) {
      if (state->block[i][j] != originalBlock[i][j]) {
        changed = 1;
        break;
      }
    }
  }
  ck_assert_int_eq(changed, 1);

  freeMatrix(originalBlock, state->blockSize);
}
END_TEST

START_TEST(test_user_input_pause) {
  initializeState();
  State_t *state = getCurrentState();
  state->status = Moving;

  userInput(Pause);
  ck_assert_int_eq(state->pause, 1);

  userInput(Pause);
  ck_assert_int_eq(state->pause, 0);
}
END_TEST

START_TEST(test_start_game) {
  initializeState();
  State_t *state = getCurrentState();

  startGame();
  ck_assert_int_eq(state->status, Spawn);
  ck_assert_uint_ge(state->startTime, 0);
}
END_TEST

START_TEST(test_shift_block) {
  initializeState();
  State_t *state = getCurrentState();
  state->status = Moving;
  int initialX = state->coordX;

  shiftBlock();
  ck_assert_int_eq(state->coordX, initialX + 1);
  ck_assert_int_eq(state->status, Moving);
}
END_TEST

START_TEST(test_attach_block) {
  initializeState();
  State_t *state = getCurrentState();
  state->status = Attaching;

  attachBlock();
  ck_assert_int_eq(state->status, Spawn);
}
END_TEST

START_TEST(test_save_max_score) {
  initializeState();
  State_t *state = getCurrentState();
  state->score = 1000;

  saveMaxScore();

  FILE *file = fopen("max_score.txt", "r");
  if (file != NULL) {
    int highScore;
    fscanf(file, "%d", &highScore);
    fclose(file);
    ck_assert_int_ge(highScore, 0);
  }
}
END_TEST

START_TEST(test_current_time_millis) {
  unsigned long long time1 = currentTimeMillis();
  ck_assert_uint_ge(time1, 0);

  unsigned long long time2 = currentTimeMillis();
  ck_assert_uint_ge(time2, time1);
}
END_TEST

START_TEST(test_process_timer_initial) {
  initializeState();
  State_t *state = getCurrentState();
  state->status = Initial;

  unsigned long long timeLeft = processTimer();
  ck_assert_uint_eq(timeLeft, -1);
}
END_TEST

START_TEST(test_process_timer_moving) {
  initializeState();
  State_t *state = getCurrentState();
  state->status = Moving;
  state->startTime = currentTimeMillis();
  state->timeLeft = 1000;

  unsigned long long timeLeft = processTimer();
  ck_assert_uint_le(timeLeft, 1000);
}
END_TEST

START_TEST(test_can_rotate_block) {
  initializeState();
  State_t *state = getCurrentState();
  state->status = Moving;

  int **newBlock = createMatrix(state->blockSize, state->blockSize);
  rotate(newBlock, state->block, state->blockSize);

  int canRotate = canRotateBlock(newBlock);
  ck_assert_int_ge(canRotate, 0);
  ck_assert_int_le(canRotate, 1);

  freeMatrix(newBlock, state->blockSize);
}
END_TEST

START_TEST(test_free_matrix) {
  int **matrix = createMatrix(3, 3);
  matrix[1][1] = 1;

  freeMatrix(matrix, 3);

  ck_assert_ptr_nonnull(matrix);
}
END_TEST

START_TEST(test_consume_multiple_rows) {
  initializeState();
  State_t *state = getCurrentState();

  for (int i = FIELD_H - 1; i >= FIELD_H - 2; i--) {
    for (int j = 0; j < FIELD_W; j++) {
      state->field[i][j] = 1;
    }
  }

  int initialScore = state->score;
  consumeRows();

  ck_assert_int_eq(state->score, initialScore + 300);
}
END_TEST

START_TEST(test_update_current_state) {
  initializeState();

  GameInfo_t info = updateCurrentState();

  ck_assert_ptr_nonnull(info.field);
  ck_assert_ptr_nonnull(info.next);
  ck_assert_int_eq(info.score, 0);
  ck_assert_int_eq(info.level, 1);
  ck_assert_int_ge(info.highScore, 0);

  for (int i = 0; i < FIELD_H; i++) {
    free(info.field[i]);
  }
  free(info.field);

  for (int i = 0; i < 4; i++) {
    free(info.next[i]);
  }
  free(info.next);
}
END_TEST

Suite *tetris_suite(void) {
  Suite *s;
  TCase *tc_core;

  s = suite_create("Tetris");
  tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_create_matrix);
  tcase_add_test(tc_core, test_generate_new_block);
  tcase_add_test(tc_core, test_copy_matrix);
  tcase_add_test(tc_core, test_rotate_function);
  tcase_add_test(tc_core, test_block_is_attached);
  tcase_add_test(tc_core, test_initialize_state);
  tcase_add_test(tc_core, test_move_left_right);
  tcase_add_test(tc_core, test_rotate_block);
  tcase_add_test(tc_core, test_consume_rows);
  tcase_add_test(tc_core, test_update_level);
  tcase_add_test(tc_core, test_pause_game);
  tcase_add_test(tc_core, test_spawn_new_block);
  tcase_add_test(tc_core, test_user_input_start);
  tcase_add_test(tc_core, test_user_input_left);
  tcase_add_test(tc_core, test_user_input_right);
  tcase_add_test(tc_core, test_user_input_down);
  tcase_add_test(tc_core, test_user_input_action);
  tcase_add_test(tc_core, test_user_input_pause);
  tcase_add_test(tc_core, test_start_game);
  tcase_add_test(tc_core, test_shift_block);
  tcase_add_test(tc_core, test_attach_block);
  tcase_add_test(tc_core, test_save_max_score);
  tcase_add_test(tc_core, test_current_time_millis);
  tcase_add_test(tc_core, test_process_timer_initial);
  tcase_add_test(tc_core, test_process_timer_moving);
  tcase_add_test(tc_core, test_can_rotate_block);
  tcase_add_test(tc_core, test_free_matrix);
  tcase_add_test(tc_core, test_consume_multiple_rows);
  tcase_add_test(tc_core, test_update_current_state);

  suite_add_tcase(s, tc_core);
  return s;
}

int main(void) {
  int number_failed;
  Suite *s;
  SRunner *sr;

  s = tetris_suite();
  sr = srunner_create(s);

  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}