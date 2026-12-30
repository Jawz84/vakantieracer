// Original file: InputLib\prog\CInputCommand.cpp. The names of the functions are ours.
//
// An exception gets the path and the line of the original source, so they are written out here.
#include "cinputcommand.h"
#include "cinputexception.h"

#define SOURCE "D:\\Work\\InputLib\\prog\\CInputCommand.cpp"

// The comparison needs this stub: GetID calls two functions that are not written yet, and without
// it both calls look the same. It lies between CKeyboardDevice.cpp and CInputCommand.cpp.
// STUB: SPEL 0x004b4980
CInputException::CInputException(const std::string& message)
{
}

// FUNCTION: SPEL 0x004b4bf0
int CInputCommand::GetID()
{
    if (m_id == -1) {
        throw CInputException(FormatString("Input exception in: %s (%d)\n", SOURCE, 41) +
                              "Trying to get an uninitted command ID!");
    }
    return m_id;
}

// FUNCTION: SPEL 0x004b4c70
void CInputCommand::SetRates(float attackRate, float releaseRate, bool unk)
{
    m_attackRate = attackRate;
    m_releaseRate = releaseRate;
    m_unk0x24 = unk;
}
