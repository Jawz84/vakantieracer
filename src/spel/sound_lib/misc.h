// Checks that stop the program, and a function that limits a value. The name ClipValue is in a
// message, the others are ours.
#ifndef SOUND_MISC_H
#define SOUND_MISC_H

// Stops with a message when the condition is false.
void Check(int condition, const char* format, ...); // 0x00472b50

// Stops with a message when the value is not from minimum to maximum.
void CheckRange(int value, int minimum, int maximum, const char* file, int line); // 0x00472b00

void ClipValue(int* value, int minimum, int maximum); // 0x00472bf0

#endif
