// A text that the library keeps itself. Defined in str.cpp; the names are ours.
#ifndef STR_H
#define STR_H

#include "../dxdraw/initlib.h"
#include "../t_array.h"

#define STR_SOURCE DX3D_DIRECTORY "str.h"

class String
{
public:
    String();                            // 0x0048ec90
    ~String();                           // 0x0048eca0
    String& operator=(const char* text); // 0x0048ecc0

    const char* GetText()
    {
        if (!m_isAllocated)
            FatalError(" %s(%d) : string is not initialised\n", STR_SOURCE, 36);
        return m_text;
    }

private:
    char* m_text;
    int m_isAllocated;
    int m_size; // with the zero at the end
    char m_unk0x0c[0x04];
};

#endif
