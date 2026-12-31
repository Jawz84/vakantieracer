// What is drawn over the race, as overlay.ini describes it. Original file: RED\Game\prog\Overlay.cpp.
// Not written yet; the names are ours.
#ifndef OVERLAY_H
#define OVERLAY_H

class Overlay
{
public:
    void Load(int unknown); // 0x0046a650
    void Close();           // 0x0046a780
    void Draw();            // 0x0046a800
    void Init();            // 0x0046a880
    void Start();           // 0x0046aa40
};

extern Overlay g_overlay; // 0x00563998

#endif
