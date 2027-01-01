// The characters of the HUD: one animation for each. Defined in hud_font.cpp; the names are ours.
#ifndef HUD_FONT_H
#define HUD_FONT_H

#include <string>

const int HUD_CHARACTER_COUNT = 128;

class CHudFont
{
public:
    CHudFont(const std::string& name);

    int GetAnimation(char character) const;
    float GetWidth(char character) const;
    float GetMaxWidth() const;
    float GetDistance() const;
    void SetCharacter(char character, int animation, float width);
    void SetDistance(float distance);
    void CopyCapitals();
    const std::string& GetName() const { return m_name; }

private:
    // CHudManager::FindFont reads m_name directly: through GetName it does not match.
    friend class CHudManager;

    struct Character
    {
        int m_animation; // -1 without one
        float m_width;
    };

    void RecalculateMaxWidth();

    Character m_characters[HUD_CHARACTER_COUNT];
    float m_distance; // Between two characters.
    float m_maxWidth;
    std::string m_name;
};

#endif
