// The computer that the program runs on. Defined in hwinfo.cpp; the names are ours.
#ifndef HWINFO_H
#define HWINFO_H

extern int g_totalMemory; // 0x005908e4: in bytes

// Gives the letter of the next drive for CDs, or -1 when there are no more. With 1 it only goes back to the start.
int FindNextCdromDrive(int isFromStart); // 0x0049a220

#endif
