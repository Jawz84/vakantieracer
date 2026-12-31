// Davi-Script, the scripts that decide what a bonus does. script.cpp has what a script can use of
// the game; ScriptProgram is part of the library that runs the scripts. The names are ours.
#ifndef SCRIPT_H
#define SCRIPT_H

#include <string>

// For the game a ScriptValue is 4 bytes smaller than for the library that fills it, so its files
// were compiled with another packing. The library writes the second half of a number behind it.
#pragma pack(push, 1)
#include "../davi_script/args.h"
#pragma pack(pop)
#include "../davi_script/items.h"
#include "../davi_script/program.h"

// The script of the bonuses, bonus.dso.
class BonusScript : public ScriptProgram
{
public:
    BonusScript();
    ~BonusScript(); // 0x0045b910

    void Load(std::string file); // 0x0045b920
    void Load();
};

#endif
