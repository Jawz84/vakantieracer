// The player's car. Original file: RED\Game\prog\plr_car.cpp. The names are ours.
#include "plr_car.h"

// The action CarHandbrake of the controls. AddForces also sets it when the race is not going on.
// GLOBAL: SPEL 0x0054cfb8
int g_handbrake = 0;

// GLOBAL: SPEL 0x0054cfbc
int g_turbo = 0;

// GLOBAL: SPEL 0x0054cfcc
int g_brakeLight = 0;

// The number of the player's object.
// GLOBAL: SPEL 0x0054cff0
int g_playerObject = 0;

// The car's record in g_carData.
// GLOBAL: SPEL 0x0054cff4
int g_playerCar = 0;

// GLOBAL: SPEL 0x0054cffc
int g_unk0x0054cffc = 0;

// GLOBAL: SPEL 0x0054d014
int g_playerChunk = 0;

// Set to 1 when a chase of the player starts and when it ends.
// GLOBAL: SPEL 0x0054d050
float g_unk0x0054d050 = 0;

// The upgrades of the car, 0 to 2.
// GLOBAL: SPEL 0x0054d0a0
int g_engineLevel = 0;

// GLOBAL: SPEL 0x0054d0a4
int g_tyreLevel = 0;

// GLOBAL: SPEL 0x0054d0a8
int g_turboLevel = 0;

// GLOBAL: SPEL 0x0054d0ac
int g_absLevel = 0;

// GLOBAL: SPEL 0x0054d0b0
int g_gearboxLevel = 0;

// GLOBAL: SPEL 0x0054d0b4
int g_injectionLevel = 0;
