// A text that the library keeps itself. Original file: C:\libraries\dx3d\Str.cpp. The functions before
// 0x0048ecc0 lie between Viewport.cpp and it; that they belong here is a guess. The names are ours.
#include "str.h"

#include <string.h>

// FUNCTION: SPEL 0x0048ec90
String::String()
{
    m_isAllocated = 0;
    m_text = 0;
    m_size = 0;
}

// FUNCTION: SPEL 0x0048eca0
String::~String()
{
    if (m_isAllocated == 1)
    {
        delete m_text;
        m_isAllocated = 0;
        m_text = 0;
        m_size = 0;
    }
}
