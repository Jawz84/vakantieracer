// The configuration files of the game, each registered under a description. Defined in
// gm_config.cpp; the names are ours.
#ifndef GM_CONFIG_H
#define GM_CONFIG_H

#include "list.h"

#include <string>

class ConfigFiles
{
public:
    ConfigFiles();
    ~ConfigFiles();

    bool Register(const char* file, const char* description); // 0x00435240
    int FindIndex(const char* description);                   // 0x004354a0
    std::string* Find(const char* description);               // 0x00435530
    bool RegisterSettings(int);                               // 0x00435570
    void WriteList();                                         // 0x004355a0
    void Clear();                                             // 0x00435670

private:
    List<std::string*> m_files;
    List<std::string*> m_descriptions;
};

extern ConfigFiles g_configFiles; // 0x0054b8d0

#endif
