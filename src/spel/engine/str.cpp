// A text that the library keeps itself. Original file: C:\libraries\dx3d\Str.cpp. The functions before
// 0x0048ecc0 lie between Viewport.cpp and it; that they belong here is a guess. The names are ours.
#include "str.h"

#include <string.h>

#include "../dxdraw/initlib.h"

#define SOURCE "C:\\libraries\\dx3d\\Str.cpp"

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

// FUNCTION: SPEL 0x0048ecc0
String& String::operator=(const char* text)
{
    int size = strlen(text) + 1;
    if (size <= 0)
        FatalError(" %s(%d) : assignment to a nul size string\n", SOURCE, 69);
    char* copy;
    switch (m_isAllocated)
    {
    case 0:
        copy = new char[size];
        break;
    case 1:
        delete m_text;
        copy = new char[size];
        break;
    default:
        FatalError(" %s(%d) : unknown string status\n", SOURCE, 94);
        return *this;
    }
    m_text = copy;
    memset(copy, 0, size);
    strcpy(m_text, text);
    m_size = size;
    m_isAllocated = 1;
    return *this;
}
