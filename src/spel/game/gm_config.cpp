// The configuration files of the game, each registered under a description. The functions lie
// between gm_clock.cpp and Gm_ini.cpp; the name of this file is a guess. The names are ours.
#include "gm_config.h"

#include <io.h>
#include <stdio.h>
#include <string.h>

#include "../davisupportlib/format.h"
#include "../dxdraw/initlib.h"

// GLOBAL: SPEL 0x0054b8d0
ConfigFiles g_configFiles;

// FUNCTION: SPEL 0x004350f0
ConfigFiles::ConfigFiles()
{
}

// FUNCTION: SPEL 0x00435180
ConfigFiles::~ConfigFiles()
{
}

// Registers a file under a description, unless that description has one already.
// FUNCTION: SPEL 0x00435240
bool ConfigFiles::Register(const char* file, const char* description)
{
    int index = FindIndex(description);
    if (index != -1)
    {
        if (strcmp(file, m_files[index]->c_str()) != 0)
            FatalError("There is already another config file registered under the description '%s'", description);
        return true;
    }
    if (_access(file, 0) == -1)
        FatalError("The config file %s belonging to the description '%s' does not exist", file, description);
    std::string* newFile = new std::string;
    std::string* newDescription = new std::string;
    *newFile = FormatString(file);
    *newDescription = FormatString(description);
    m_files.Add(newFile);
    m_descriptions.Add(newDescription);
    return true;
}

// FUNCTION: SPEL 0x004354a0
int ConfigFiles::FindIndex(const char* description)
{
    for (int i = 0; i < m_descriptions.GetCount(); i++)
        if (strcmp(m_descriptions[i]->c_str(), description) == 0)
            return i;
    return -1;
}

// FUNCTION: SPEL 0x00435530
std::string* ConfigFiles::Find(const char* description)
{
    int index = FindIndex(description);
    if (index == -1)
        FatalError("The given description '%s' does not refer to a registered config file", description);
    return m_files[index];
}

// FUNCTION: SPEL 0x00435570
bool ConfigFiles::RegisterSettings(int)
{
    Register("RASER.INI", "System Settings");
    Register("GAME.INI", "Game Settings");
    return true;
}

// FUNCTION: SPEL 0x004355a0
void ConfigFiles::WriteList()
{
    FILE* file = fopen("CfgFiles.INI", "w");
    if (file)
    {
        fprintf(file, "[Config Files]\n");
        int i;
        for (i = 0; i < m_files.GetCount(); i++)
            fprintf(file, "%d=%s,%s\n", i, m_files[i]->c_str(), m_descriptions[i]->c_str());
        fprintf(file, "count=%d\n", i);
        fclose(file);
    }
}

// FUNCTION: SPEL 0x00435670
void ConfigFiles::Clear()
{
    int i;
    int count = m_files.GetCount();
    for (i = 0; i < count; i++)
        delete m_files[i];
    count = m_descriptions.GetCount();
    for (i = 0; i < count; i++)
        delete m_descriptions[i];
    m_files.Clear();
    m_descriptions.Clear();
}

// TEMPLATE: SPEL 0x004357b0
// ?insert@?$list@PAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@PAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@QAE?AViterator@12@V312@ABQAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@2@@Z

// TEMPLATE: SPEL 0x00435810
// ?_Buynode@?$list@PAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@PAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@IAEPAU_Node@12@PAU312@0@Z

// The functions of the list, which the linker put after RaceConsole.cpp.
// TEMPLATE: SPEL 0x0045a940
// ?erase@?$list@PAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@PAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: SPEL 0x0045a980
// ??Eiterator@?$list@PAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@PAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@QAE?AV012@H@Z

// TEMPLATE: SPEL 0x0045a990
// ?GetCount@?$List@PAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@@UAEHXZ

// TEMPLATE: SPEL 0x0045a9a0
// ?GetFirst@?$List@PAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@@UAEAAPAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ

// TEMPLATE: SPEL 0x0045a9b0
// ?Clear@?$List@PAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@@UAEXXZ

// TEMPLATE: SPEL 0x0045a9f0
// ?GetLast@?$List@PAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@@UAEAAPAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ

// The linker put this one after Hud_Manager.cpp.
// TEMPLATE: SPEL 0x00468900
// ?_Construct@std@@YAXPAPAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@ABQAV21@@Z

// VTABLE: SPEL 0x004e064c
// class IList<std::basic_string<char, struct std::char_traits<char>, class std::allocator<char>> *>

// VTABLE: SPEL 0x004e063c
// class List<std::basic_string<char, struct std::char_traits<char>, class std::allocator<char>> *>

// SYNTHETIC: SPEL 0x00435780
// $CRT_CPP_Initializer
