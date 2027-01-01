// An action of the game and the commands that start it. Original file:
// InputLib\prog\CBindedAction.cpp. The names of the functions are ours.
#include <iostream>

// GLOBAL: SPEL 0x0059b429
// _Ios_init

// GLOBAL: SPEL 0x0059b428
// _Wios_init

#include "cbindedaction.h"

// The messages have the path and the line of the original source, so they are written out here.
#define SOURCE "D:\\Work\\InputLib\\prog\\CBindedAction.cpp"

// FUNCTION: SPEL 0x004b4d50
void CBindedAction::Init()
{
    m_combinationCount = 0;
}

// FUNCTION: SPEL 0x004b4d60
CBindedAction::CBindedAction(const std::string& name, InputCommandRef* command)
{
    Init();
    m_name = name;
    AddCommand(command);
}

// FUNCTION: SPEL 0x004b4f00
int CBindedAction::AddCommand(InputCommandRef* command)
{
    int index = m_combinationCount;
    if (index < 0 || index >= MAX_COMBINATIONS)
        THROW_INPUT(SOURCE, 47,
                    FormatString("Illegal index m_NrCmdCombinations. Buffer overflow?"
                                 "m_NrCmdCombinations: %d, max: %d",
                                 index, MAX_COMBINATIONS));
    m_combinations[index].Add(command);
    m_combinationCount++;
    return index;
}

// A bug of the original: it copies nothing.
// FUNCTION: SPEL 0x004b4fc0
CBindedAction& CBindedAction::operator=(const CBindedAction& other)
{
    return *this;
}

// FUNCTION: SPEL 0x004b4fd0
Container<InputCommandRef*>& CBindedAction::GetCombination(int index)
{
    if (index < 0 || index >= m_combinationCount)
        THROW_INPUT(SOURCE, 80,
                    FormatString("Input group does not exist!\na_Combination: %d, "
                                 "m_NrCmdCombinations: %d",
                                 index, m_combinationCount));
    return m_combinations[index];
}

// TEMPLATE: SPEL 0x004b5080
// ??0?$Container@PAVInputCommandRef@@@@QAE@XZ

// SYNTHETIC: SPEL 0x004b50c0
// $CRT_CPP_Initializer
