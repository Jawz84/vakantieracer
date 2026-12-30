// The paths of cameras, of police cars, helicopters and other scenery, and of cars that leave the
// road. Defined in pth_main.cpp; the names are ours.
#ifndef PATHS_H
#define PATHS_H

const int PATH_COUNT = 40;
const int PATH_POINT_COUNT = 50;

struct PathPoint
{
    char m_unk0x00[4];
    float m_x;
    float m_y;
    float m_z;
};

struct Path
{
    int m_chunk;     // the path starts when the player is here
    int m_lastChunk; // and stops when the player is here; 0 for no such place
    int m_type;      // in g_pathTypes
    int m_lap;       // 0 in every lap
    int m_time;      // milliseconds
    int m_pointCount;
    PathPoint m_points[PATH_POINT_COUNT];
    int m_isBusy;
    int m_object;
};

// Something that moves along a path.
struct PathState
{
    int m_isRunning;
    int m_stepCount; // from the time of the path and the time of a frame
    int m_step;
    char m_unk0x0c[0x18 - 0x0c];
    int m_path;
    char m_unk0x1c[0x20 - 0x1c];
    int m_isClosed; // 1 when the last point is joined to the first
};

extern Path g_paths[PATH_COUNT]; // 0x0055b238
extern int g_pathCount;          // 0x00563438

int StartCameraPath(int path); // 0x0044c0d0
int FindPath(int index);       // 0x0044ce20

#endif
