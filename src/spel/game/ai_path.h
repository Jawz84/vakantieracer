// The path that an opponent takes. Defined in ai_path.cpp; the names are ours.
#ifndef AI_PATH_H
#define AI_PATH_H

const int PATH_OPTION_COUNT = 5;

// Two waypoints ahead: two to the right, right and ahead, ahead, left and ahead, two to the left.
#pragma pack(push, 1)
struct PathOption
{
    PathOption();
    void Reset();

    bool m_isUsable;
    float m_speed; // of the slowest car on it
    int m_waypoint;
};
#pragma pack(pop)

extern PathOption g_pathOptions[PATH_OPTION_COUNT]; // 0x005166f8

int ChoosePath(int record); // 0x0040e990
int LookAhead(int object);  // 0x0040e9c0

#endif
