// The triggers in the road: what happens when the player's car passes them. The names are ours.
#ifndef TRIGGERS_H
#define TRIGGERS_H

const int MAX_TIME_CHECKS = 10;

extern int g_lastTimeCheckCount;                // 0x004feee0
extern int g_recordTimeChecks[MAX_TIME_CHECKS]; // 0x0054e33c
extern int g_timeLeft;                          // 0x0054e3f0

#endif
