// The objects beside and on the road, and the bonuses. Defined in tob_main.cpp and the other
// tob_ files; the names are ours.
#ifndef TOB_MAIN_H
#define TOB_MAIN_H

extern int g_camerasKnockedDown;   // 0x0054d338
extern bool g_isBonusInvulnerable; // 0x0054d334
extern float g_wantedFieldOfView;  // 0x004fe2a4
extern float g_fieldOfViewDelay;   // 0x004fe2a8

int InitBonus(int object, const char* name);

// Whether the player's car, or what hangs behind it, touches the object; other gets which of the two.
int TouchesPlayer(int object, int* other);
int IsNear(int object, int other, float distance);

// An object that is hit flies, rolls over and then lies still.
int HitObject(int object, float mass, float distance);
int FlyObject(int object, int, float height);
int RollObject(int object, int angle);

#endif
