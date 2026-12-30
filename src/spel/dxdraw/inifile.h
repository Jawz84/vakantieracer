// Reading and writing INI files. Defined in inifile.cpp.
#ifndef INIFILE_H
#define INIFILE_H

unsigned int read_ini_value_setting(const char* section, const char* key);                // 0x00492ec0
void read_ini_string_setting(const char* section, const char* key, char* text, int size); // 0x00492f00
void get_ini_argument_string(int index, char* text, int size);                            // 0x00493100

#endif
