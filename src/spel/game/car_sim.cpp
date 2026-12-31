// How the cars drive: the computer's cars, and the forces on the player's car. The names are ours.
// Original file: a source between RED\Game\prog\car_data.cpp and Car_main.cpp. Its name is not
// known, so ours is a guess.
#include "car_data.h"

// GLOBAL: SPEL 0x00516e28
AiCarData g_aiCarData[CAR_COUNT] = {0};

// The comparison needs the stubs in this file: functions that call them also call others that do not
// match yet, and without them these calls look the same.
// STUB: SPEL 0x00417aa0
void StopCar(int object)
{
}
