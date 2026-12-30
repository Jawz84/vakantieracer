// A command that an action of the input manager is bound to. Original file: CInputCommand.h
// (the path is in an assertion). The class name is original; the other names are ours.
#ifndef CINPUTCOMMAND_H
#define CINPUTCOMMAND_H

class CInputCommand
{
public:
    void SetRates(float attackRate, float releaseRate, bool unk); // 0x004b4c70

private:
    char m_unk0x00[0x1c];
    // The keyboard's steering (0x4566c0) passes two rates through CInputManager (0x4b1930); which is
    // the attack and which the release rate is a guess from the order of the arguments.
    float m_attackRate;  // 0x1c
    float m_releaseRate; // 0x20
    bool m_unk0x24;      // the steering passes 1
};

#endif
