// Counts the frames. Defined in gm_rate.cpp, which is a guess; the names are ours.
#ifndef GM_RATE_H
#define GM_RATE_H

void StartFrameCount(); // 0x00439df0
void CountFrame();      // 0x00439e10
int StopFrameCount();   // 0x00439e20: gives the frames per second

#endif
