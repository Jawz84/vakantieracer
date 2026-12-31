// The actions that run beside the race, such as the finish. Defined in ev_main.cpp and the other
// ev_ files; the names are ours.
#ifndef EVENTS_H
#define EVENTS_H

extern int g_gameOverCause; // 0x004f68d8
extern int g_message;       // 0x004f8538
extern int g_isCop;         // 0x0054cfd0
extern int g_startLights;   // 0x004fe388: 1 while they run, else 0, or -1 without them
extern int g_finishText;    // 0x00563a2c

void SetGameState(int state);                                                // 0x00439280
void StartAction(int index, void (*init)(), int (*update)(), void (*end)()); // 0x00429c80
void PlaySample(const char* name, int loop);                                 // 0x0043ca10
int FindSample(const char* name);                                            // 0x0043c9c0

void InitArrest();        // 0x00428740
int UpdateArrest();       // 0x004287b0
void EndArrest();         // 0x00428820
void InitFinish();        // 0x00428920
int UpdateFinish();       // 0x00428a30
void EndFinish();         // 0x00428af0
void InitGameOver();      // 0x00429800
int UpdateGameOver();     // 0x00429930
void EndGameOver();       // 0x00429a30
void InitIntro();         // 0x00429f50
int UpdateIntro();        // 0x00429f60
void EndIntro();          // 0x00429f70

void InitStartEngines();  // 0x00429e30
int UpdateStartEngines(); // 0x00429e60
void EndStartEngines();   // 0x00429e90

extern int g_isAction9Active; // 0x00519cd8
extern int g_isAction9Done;   // 0x00519cdc

void InitAction9();       // 0x004282a0
int UpdateAction9();      // 0x004282c0
void EndAction9();        // 0x004282d0
void InitFlash();
void EndFlash();
int UpdateFlash();

extern int g_isFogChanging; // 0x0054e2e8
extern int g_fogInterval;   // 0x0054e2f0
extern int g_fogFrame;      // 0x0054e2f4
extern int g_fogRed;        // 0x0054e2f8
extern int g_fogGreen;      // 0x0054e2fc
extern int g_fogBlue;       // 0x0054e300

void StartFog();
void InitFogChange();
int UpdateFogChange();
void EndFogChange();

#endif
