// What the race overlay is made of. Defined in ovl_element.cpp; the names are ours.
#ifndef OVL_ELEMENT_H
#define OVL_ELEMENT_H

#include <string>

class CHudManager;

// The sizes of the derived classes are odd, so they are packed.
#pragma pack(push, 1)

// VTABLE: SPEL 0x004e0ca4
class COverlayElement
{
public:
    COverlayElement(CHudManager* manager, const std::string& name); // 0x0046c570
    virtual ~COverlayElement();                                     // 0x0046c6c0

    virtual void Init() = 0;
    virtual void Exit() = 0;
    virtual void Update(int state) = 0; // an OverlayState

protected:
    CHudManager* m_manager;
    std::string m_name;
};

// SYNTHETIC: SPEL 0x0046c740
// ??_GCOverlayElement@@UAEPAXI@Z

#pragma pack(pop)

#endif
