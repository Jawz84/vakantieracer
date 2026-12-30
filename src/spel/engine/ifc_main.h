// The interface between the game and the engine. Defined in ifc_main.cpp; the names are ours.
#ifndef IFC_MAIN_H
#define IFC_MAIN_H

extern int* g_chunkOrder;     // 0x0056517c
extern int g_chunkOrderCount; // 0x00565180

int WrapChunk(int chunk);                                // 0x004773a0
int ChunkDistance(int a, int b);                         // 0x004773c0
int GetLaneWaypoint(int chunk, int lane, int side);      // 0x00476db0
void ShowError(int unknown, const char* format, ...);    // 0x004769d0
void SetTrigger(int index, void (*trigger)(int object)); // 0x00476c80
void UpdateChunk(int object);                            // 0x00476cd0
void AddMovingObject(int object);                        // 0x00477350

void FUN_00476b20(int value);

#endif
