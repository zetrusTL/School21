#include "interface.h"

#include "../../brick_game/tetris/code.h"

void terminateGame() {
  endwin();
  exit(0);
}

void showGameOverScreen() {
  State_t *state = getCurrentState();
  WINDOW *gameOverWin = newwin(10, 30, 5, 5);
  box(gameOverWin, 0, 0);
  mvwprintw(gameOverWin, 2, 8, "GAME OVER");
  mvwprintw(gameOverWin, 4, 5, "Final Score: %d", state->score);
  mvwprintw(gameOverWin, 6, 7, "Press 's' to restart");
  mvwprintw(gameOverWin, 7, 7, "Press ESC to exit");
  wrefresh(gameOverWin);
  delwin(gameOverWin);
}

void render(GameInfo_t info) {
  WINDOW *gameWindow = newwin(FIELD_H + 2, 3 * FIELD_W + 2, 0, 0);
  refresh();
  box(gameWindow, 0, 0);

  for (int i = 0; i < FIELD_H; i++) {
    for (int j = 0; j < FIELD_W; j++) {
      if (info.field[i][j] == 1) {
        mvwprintw(gameWindow, i + 1, 3 * j + 1, "[]");
      } else {
        mvwprintw(gameWindow, i + 1, 3 * j + 1, "   ");
      }
    }
  }

  wrefresh(gameWindow);

  WINDOW *paramsWindow = newwin(FIELD_H + 2, 20, 0, 3 * FIELD_W + 3);
  refresh();
  box(paramsWindow, 0, 0);

  char score[10];
  sprintf(score, "%d", info.score);
  mvwprintw(paramsWindow, 3, 2, "SCORE:");
  mvwprintw(paramsWindow, 3, 9, "%s", score);

  char highScore[10];
  sprintf(highScore, "%d", info.highScore);
  mvwprintw(paramsWindow, 4, 2, "MAX:%s", highScore);

  char level[10];
  sprintf(level, "%d", info.level);
  mvwprintw(paramsWindow, 6, 2, "LEVEL:%s", level);

  mvwprintw(paramsWindow, 8, 2, "NEXT:");

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (info.next[i][j] == 1)
        mvwprintw(paramsWindow, 10 + i, 2 + 3 * j, "[]");
    }
  }

  wrefresh(paramsWindow);

  if (info.pause != None) {
    WINDOW *textWindow = newwin(3, 7, FIELD_H / 2 - 1, FIELD_W / 2 - 1);
    refresh();
    box(textWindow, 0, 0);
    if (info.pause == GameStart) {
      mvwprintw(textWindow, 1, 1, "START");
    } else {
      mvwprintw(textWindow, 1, 1, "PAUSE");
    }
    wrefresh(textWindow);
    delwin(textWindow);
  }

  for (int i = 0; i < FIELD_H; i++) {
    free(info.field[i]);
  }
  free(info.field);

  for (int i = 0; i < 4; i++) {
    free(info.next[i]);
  }
  free(info.next);

  delwin(gameWindow);
  delwin(paramsWindow);
}