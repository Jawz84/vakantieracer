// The name of the file and of the function are ours.
#ifndef FLOAT_TO_INT_H
#define FLOAT_TO_INT_H

// Rounds to the nearest whole number. The original has these four instructions in six functions, and the compiler does
// not make frndint from C++, so they were written as assembly.
inline void FloatToInt(int& result, float value)
{
    __asm
    {
        fld value
        mov edx, result
        frndint
        fistp dword ptr [edx]
    }
}

#endif
