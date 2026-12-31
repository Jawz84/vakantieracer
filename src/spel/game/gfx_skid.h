// The skid marks of the player's car. Defined in gfx_skid.cpp; the names are ours.
#ifndef GFX_SKID_H
#define GFX_SKID_H

// Only gfx_skid.cpp uses these two, but it only matches when they are declared before the other headers.
int CheckSkidIndex(int index);  // 0x00431440
int CheckSkidVertex(int index); // 0x00431470

void MakeSkidMark(int object, int skid);
void DrawSkidMarks();

#endif
