// The pieces of road that are drawn, and the waypoints on them. Names are ours.
#ifndef RD_DRMAP_H
#define RD_DRMAP_H

void LoadWaypoints(const char* path);
int FindNearestWaypoint(int object, int side); // 0x00477ca0

#endif
