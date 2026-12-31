// The objects that the program loaded, with their names. Defined in animsys.cpp; the names are ours.
#ifndef ANIMSYS_H
#define ANIMSYS_H

class AnimSystem
{
public:
    int Find(const char* name);      // 0x00484a10
    bool IsLoaded(const char* name); // 0x00484b50
};

extern AnimSystem g_animSystem; // 0x00563448

#endif
