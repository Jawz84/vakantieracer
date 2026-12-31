// The interface between the game and the engine. Defined in ifc_main.cpp; the names are ours.
#ifndef IFC_MAIN_H
#define IFC_MAIN_H

#include "vector.h"

void ShowError(int unknown, const char* format, ...);
void SetRoadUnk0x9a(int value);
void SetTrigger(int index, void (*trigger)(int object));
void UpdateChunk(int object);
int GetLaneWaypoint(int chunk, int lane, int side);
void AddMovingObject(int object);
int WrapChunk(int chunk);
int ChunkDistance(int a, int b);

#endif
