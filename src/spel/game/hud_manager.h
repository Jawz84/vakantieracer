// The manager that keeps the parts of the head-up display. Defined in hud_manager.cpp; the names are ours.
#ifndef HUD_MANAGER_H
#define HUD_MANAGER_H

#include "../davisupportlib/container.h"
#include "../engine/d3dev.h"
#include "hud_font.h"
#include "hud_object.h"
#include "hud_string.h"

// VTABLE: SPEL 0x004e0bb0
class CHudManager
{
public:
    CHudManager();          // 0x00466340
    virtual ~CHudManager(); // 0x004663f0
    void Init();            // 0x00466530
    // 0x004667d0
    CHudElement* AddElement(CHudComposite* parent, const std::string& animation, const std::string& name);
    CHudElement* AddElement(CHudComposite* parent, const std::string& name);     // 0x00466800
    CHudComposite* AddComposite(CHudComposite* parent, const std::string& name); // 0x00466a80
    void AddToComposite(CHudComposite* composite, CHudObject* object);           // 0x00466d00
    bool Contains(const std::string& name);                                      // 0x00466f60
    const CHudObject* Find(const std::string& name) const;                       // 0x004670d0
    CHudObject* Find(const std::string& name);                                   // 0x00467240
    const CHudElement* FindElement(const std::string& name) const;               // 0x004673b0
    CHudElement* FindElement(const std::string& name);                           // 0x004673d0
    const CHudComposite* FindComposite(const std::string& name) const;           // 0x004673f0
    CHudComposite* FindComposite(const std::string& name);                       // 0x00467410
    void Draw();                                                                 // 0x00467430
    CHudFont* FindFont(const std::string& name);                                 // 0x004675e0
    CHudFont* AddFont(const std::string& name);                                  // 0x004677b0
    CHudString* AddString(CHudComposite* composite, const std::string& name, int length, CHudFont* font,
                          int type);                                             // 0x00467ad0
    void SetTextureFilter(bool isOn);                                            // 0x00468180
    void SetColored(bool isColored);                                             // 0x00468190
    void SetAlphaBlend(bool isOn);                                               // 0x004681b0
    CHudString* FindString(const std::string& name);                             // 0x004681c0
    void Print() const;                                                         // 0x00468780

private:
    // The last two arguments are not used.
    void BeginDraw(D3DMATRIX* view, D3DMATRIX* projection, int* unk3, int* unk4); // 0x00468340
    void EndDraw(D3DMATRIX* view, D3DMATRIX* projection, int* unk3, int* unk4);   // 0x00468590

    CHudComposite* m_root;            // 0x04, named "Screen"
    CHudList<CHudFont*> m_fonts;      // 0x08
    Container<CHudString*> m_strings; // 0x10
    HudTransform m_transform;         // 0x18: the screen, for the root
    D3DMATRIX m_projection;           // 0x48
    bool m_isTextureFilterOn;         // 0x88
    bool m_wasTextureFilterOn;        // 0x89: what the device had before Draw
    bool m_isColored;                 // 0x8a
    bool m_isAlphaBlendOn;            // 0x8b: only with m_isColored
};

// SYNTHETIC: SPEL 0x004687d0
// ??_GCHudManager@@UAEPAXI@Z

#endif
