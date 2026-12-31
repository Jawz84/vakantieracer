// The radar. Defined in gfx_radr.cpp; the names are ours.
#ifndef GFX_RADR_H
#define GFX_RADR_H

#include "../davisupportlib/container.h"
#include "../engine/texture.h"

const int RADAR_VERTEX_COUNT = 4;

#pragma pack(push, 1)
// A rectangle on the screen or on the road.
struct RadarBox
{
    RadarBox();
    RadarBox(float left, float top, float right, float bottom);
    bool Contains(float x, float y);

    float GetLeft() { return m_left; }
    float GetTop() { return m_top; }
    float GetRight() { return m_right; }
    float GetBottom() { return m_bottom; }
    float GetWidth() { return m_right - m_left; }
    float GetHeight() { return m_bottom - m_top; }

    void SetLeft(const float& left)
    {
        m_left = left;
        m_isSet = true;
    }

    void SetTop(const float& top)
    {
        m_top = top;
        m_isSet = true;
    }

    void SetRight(const float& right)
    {
        m_right = right;
        m_isSet = true;
    }

    void SetBottom(const float& bottom)
    {
        m_bottom = bottom;
        m_isSet = true;
    }

    float m_left;
    float m_top;
    float m_right;
    float m_bottom;
    bool m_isSet;
};
#pragma pack(pop)

// The picture of a car on the radar.
struct RadarItem
{
    void Init(int x, int y, int width, int height, unsigned int color);
    void SetPosition(int x, int y);
    void Create(int x, int y, int width, int height, int kind, bool isFirst);
    void Draw();

    D3DTLVERTEX m_vertices[RADAR_VERTEX_COUNT];
    int m_width;
    int m_height;
    int m_texture;
};

#pragma pack(push, 1)
class Radar
{
public:
    Radar();

    void Create(int isHighResolution, int showOpponents);
    void Draw();

private:
    void SetVertices();
    void CalcRoadBox();
    void Clear();
    Vector3 GetPoint(const Vector3& position);
    void DrawDot(int x, int y, unsigned char* pixels, int pitch, int color, int borderColor);
    void DrawDot(int x, int y, unsigned short* pixels, int pitch, int color, int borderColor);
    void DrawDot(int x, int y, void* pixels, int pitch);
    void DrawRoad();
    void DrawMap();
    void InitLowResolution();
    void InitHighResolution();
    void MakeItems();
    void MakeItem(int object, int kind, bool isFirst);
    void MoveItem(int object, int index);
    void MoveItems();

    int m_background; // the texture of its picture
    int m_texture;    // the texture that the road is drawn in
    D3DTLVERTEX m_vertices[RADAR_VERTEX_COUNT];
    RadarBox m_place; // on the screen
    RadarBox m_road;  // around all chunks
    Vector3 m_center; // of the picture
    Vector3 m_roadCenter;
    Container<RadarItem> m_items;
    int m_width; // of the picture in the texture
    int m_height;
    int m_left;
    int m_top;
    int m_isHighResolution;
    int m_isCreated;
    int m_showOpponents;
};
#pragma pack(pop)

extern Radar g_radarPicture; // 0x0051f3b0

#endif
