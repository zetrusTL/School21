#ifndef GAME_H
#define GAME_H

#include <ncurses.h>
#include <time.h>
#include <unistd.h>

#include "gameInfo.h"

#define ACTION_BUTTON 32
#define TERMINATE_BUTTON 27
#define PAUSE_BUTTON 112
#define START_BUTTON 115

void updateUserAction();
void showGameOverScreen();

#endif