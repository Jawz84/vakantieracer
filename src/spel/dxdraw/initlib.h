// Messages and the screen. Defined in initlib.cpp, from Davilex's dxdraw library; the names are ours.
#ifndef INITLIB_H
#define INITLIB_H

// Shows the message and stops the program.
// It does return for the compiler: code after a call is in the program.
void FatalError(const char* format, ...); // 0x00491620

// Writes a line to the log file, when logging is on.
void Log(const char* format, ...); // 0x00491470

extern int g_screenWidth;  // 0x0050a9c8
extern int g_screenHeight; // 0x0050a9cc

#endif
