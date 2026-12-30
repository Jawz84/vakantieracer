// What the player has, and the time of the race. Defined in plr_main.cpp; the names are ours.
#ifndef PLR_MAIN_H
#define PLR_MAIN_H

#include "ai.h"

extern int g_isFinished;                                // 0x0054d030
extern int g_playerChunksDriven;                        // 0x0054d04c

int GetUnk0x0054d00c();
void SetUnk0x0054d00c(int value);
void AddUnk0x0054d00c(int value);
void AddUnk0x0054d010(int value);
int GetMoney();
void SetMoney(int value);
void AddMoney(int value);
int GetUnk0x0054cff8();
void SetUnk0x0054cff8(int value);
void SubtractUnk0x0054cff8(int value);

#endif
