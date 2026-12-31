// Reading and writing INI files. Defined in inifile.cpp.
#ifndef INIFILE_H
#define INIFILE_H

void set_ini_filename(const char* name);                                                  // 0x00492d50
void write_ini_string_setting(const char* section, const char* key, const char* value);   // 0x00492e20
void write_ini_value_setting(const char* section, const char* key, int value);            // 0x00492e60
unsigned int read_ini_value_setting(const char* section, const char* key);                // 0x00492ec0
void read_ini_string_setting(const char* section, const char* key, char* text, int size); // 0x00492f00
int get_ini_arguments_online(const char* line, const char* separators);                   // 0x00492f50
int get_ini_argument_value(int index);                                                    // 0x004930b0
void get_ini_argument_string(int index, char* text, int size);                            // 0x00493100
int IsKeyDown(int key);                                                                   // 0x00493150

#endif
