// The game's timers. Defined in gm_clock.cpp; the names are ours.
#ifndef GM_CLOCK_H
#define GM_CLOCK_H

const int TIMER_COUNT = 18;

struct Timer
{
    int m_limit;
    int m_start; // the time it started, or -1
    int m_countsDown;
    int m_created;
    int m_pausedAt; // the time of the pause, or 0
};

extern Timer g_timers[TIMER_COUNT]; // 0x0054b768

int CheckTimerIndex(int index);
void ResetTimer(int index);
void PauseTimer(int index);
void ResumeTimer(int index);
int GetTimer(int index);
void SetTimerLimit(int index, int limit);
void CreateTimer(int index, int limit, int countsDown);
int IsTimerExpired(int index);

#endif
