// The console. Original file: RED\Game\prog\console.cpp. The names of the functions are ours.
#include "console.h"

#include "../dxdraw/font.h"
#include "../dxdraw/initlib.h"
#include "../inputlib/cinputmanager.h"
#include "settings.h"

#include <ctype.h>
#include <stdio.h>

// FUNCTION: SPEL 0x004581a0
CKeyboardDevice* Console::GetKeyboard()
{
    if (!m_keyboard)
        FatalError("%s (%d) Console: Keyboard device not initted yet!", "D:\\Work\\RED\\Game\\prog\\console.cpp", 81);
    return m_keyboard;
}

// FUNCTION: SPEL 0x004581d0
void Console::UpdateActive()
{
    float previousValue;
    GetInputManager()->GetValue("Console_Activate", &previousValue);
    if (g_tweakMode)
    {
        if (m_isActive)
        {
            if (GetInputManager()->IsDecreasing("Console_DeActivate"))
            {
                m_isActive = false;
                m_input.erase();
            }
        }
        else if (GetInputManager()->IsDecreasing("Console_Activate"))
        {
            m_isActive = true;
        }
    }
}

// FUNCTION: SPEL 0x00458430
void Console::ReadInput()
{
    int count = GetKeyboard()->m_activeCount;
    for (int i = 0; i < count; i++)
    {
        bool wasPressed;
        unsigned char key = GetKeyboard()->GetCharacter(i, &wasPressed);
        if (!wasPressed)
        {
            unsigned char character = toupper(key);
            if (character >= ' ' && character < 0x7f)
                m_input += character;
        }
    }
}

// FUNCTION: SPEL 0x00458550
void Console::AddLine(const std::string& line)
{
    m_lines.Add(line);
    m_current = m_lines.GetCount() - 1;
}

// FUNCTION: SPEL 0x00458e80
void Console::Draw()
{
    int count = m_lines.GetCount();
    int line = count - 1;
    for (int y = 50; y > 2; y -= 16)
    {
        if (line < 0 || line >= count)
            break;
        PrintText(1, 10, y, "COM:>%s", m_lines[line].c_str());
        line--;
    }
    PrintText(1, 10, 70, "COM:>%s", m_input.c_str());
}

// Template code of the standard library.
// TEMPLATE: SPEL 0x00450420
// ?_Construct@std@@YAXPAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@ABV21@@Z

// TEMPLATE: SPEL 0x0045a930
// ?begin@?$list@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@QAE?AViterator@12@XZ
