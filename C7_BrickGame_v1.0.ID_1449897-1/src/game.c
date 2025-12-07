#include "game.h"

#include "brick_game/tetris/code.h"
#include "gameInfo.h"
#include "gui/cli/interface.h"

int main() {
  initscr();
  if (stdscr == NULL) {
    fprintf(stderr, "Error initializing ncurses\n");
    return 1;
  }

  int max_y, max_x;
  getmaxyx(stdscr, max_y, max_x);
  if (max_y < FIELD_H + 2 || max_x < 3 * FIELD_W + 20) {
    endwin();
    printf("Terminal too small! Minimum size: %dx%d\n", 3 * FIELD_W + 20,
           FIELD_H + 2);
    return 1;
  }

  curs_set(0);
  cbreak();
  keypad(stdscr, TRUE);
  noecho();
  initializeState();
  render(updateCurrentState());

  while (1) {
    State_t *state = getCurrentState();

    if (state->status == Initial) {
      updateUserAction();
    } else if (state->status == Spawn) {
      spawnNewBlock();
    } else if (state->status == Moving) {
      updateUserAction();
    } else if (state->status == Shifting) {
      shiftBlock();
    } else if (state->status == Attaching) {
      attachBlock();
    } else if (state->status == GameOver) {
      showGameOverScreen();
      int c = getch();
      if (c == START_BUTTON) {
        freeMatrix(state->field, FIELD_H);
        freeMatrix(state->block, state->blockSize);
        freeMatrix(state->nextBlock, state->nextBlockSize);
        initializeState();
      } else if (c == TERMINATE_BUTTON) {
        terminateGame();
      }
    }

    struct timespec ts = {0, 10000000};
    nanosleep(&ts, NULL);

    GameInfo_t info = updateCurrentState();
    render(info);
  }
  return 0;
}

void updateUserAction() {
  State_t *state = getCurrentState();
  unsigned long long timeLeft = processTimer();

  timeout(timeLeft);
  int c = getch();
  if (c == START_BUTTON) {
    userInput(Start);
  } else if (c == KEY_LEFT) {
    userInput(Left);
  } else if (c == KEY_RIGHT) {
    userInput(Right);
  } else if ((c == KEY_DOWN) && (state->status == Moving)) {  
    while (blockIsAttached() == 0) {
      (state->coordX)++;
      render(updateCurrentState());
      struct timespec ts = {0, 10000000};
      nanosleep(&ts, NULL);
    }
    userInput(Down);
  } else if (c == ACTION_BUTTON) {
    userInput(Action);
  } else if ((c == PAUSE_BUTTON) && state->status != Initial) {
    userInput(Pause);
    render(updateCurrentState());
    char c = getch();
    while ((c != PAUSE_BUTTON) && (c != TERMINATE_BUTTON)) {
      c = getch();
    }
    if (c == PAUSE_BUTTON) {
      userInput(Pause);
    } else {
      userInput(Terminate);
      terminateGame();
    }
  } else if (c == TERMINATE_BUTTON) {
    userInput(Terminate);
    terminateGame();
  } else if (c == ERR) {
    state->status = Shifting;
  }
}
