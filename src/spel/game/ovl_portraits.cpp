// The portraits overlay. Original file: RED\Game\prog\Ovl_Portraits.cpp. The names are ours.
//
// name guessed
#pragma pack(push, 1)
class PortraitOverlay
{
public:
    void FreeUnk0x41(); // name guessed

    char m_unk0x00[0x41];
    int* m_unk0x41;
};
#pragma pack(pop)

// FUNCTION: SPEL 0x0046d7a0
void PortraitOverlay::FreeUnk0x41()
{
    if (m_unk0x41)
        delete[] m_unk0x41;
}
