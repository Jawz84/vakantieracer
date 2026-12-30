// What fills the HUD. Defined in hud_filler.cpp; the names are ours.
#ifndef HUD_FILLER_H
#define HUD_FILLER_H

class CHudManager;

// VTABLE: SPEL 0x004e0988
class CHudFiller
{
public:
    CHudFiller(CHudManager* manager);
    // FUNCTION: SPEL 0x00465f90
    virtual ~CHudFiller() {}

    virtual void Fill() = 0;

protected:
    CHudManager* m_manager;
};

// SYNTHETIC: SPEL 0x0045fc70
// ??_GCHudFiller@@UAEPAXI@Z

#endif
