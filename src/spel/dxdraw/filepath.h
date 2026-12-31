// Where the files of the game are. Defined in filepath.cpp; the names are ours.
#ifndef FILEPATH_H
#define FILEPATH_H

// Gives the path of the file in the current folder when it is there, otherwise that on the CD.
char* ResolvePath(char* result, const char* path); // 0x0049acc0

#endif
