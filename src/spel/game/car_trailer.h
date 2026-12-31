// Trailers: caravans and the like behind a car. Defined in car_trailer.cpp; the names are ours.
#ifndef CAR_TRAILER_H
#define CAR_TRAILER_H

#include <string>

#include "../engine/vector.h"

const int TRAILER_COUNT = 10;

// Its size is odd, so it is packed.
#pragma pack(push, 1)
class Trailer
{
public:
    // FUNCTION: SPEL 0x0041ebb0
    Trailer()
    {
        m_damper = 0.0f;
        m_spring = 0.0f;
        m_looseTime = 0.0f;
        m_isHitched = false;
        m_object = -1;
        m_puller = -1;
        m_ownHitch = Vector3(0.0f, 0.0f, 0.0f);
        m_pullerHitch = Vector3(0.0f, 0.0f, 0.0f);
    }

    ~Trailer() {}

    bool SetObject(int object);
    bool SetPuller(int object);
    int Attach(int object, int puller, float spring, float damper);
    void Detach();
    int Handle();
    void Snap(int puller);
    void StopGhost();
    void Pull();
    Vector3 GetForce();
    void EnableBlending();
    void Fade();
    void SetShadowAlpha(int alpha);
    Vector3 GetTyrePosition(int index);

    int m_object; // -1 when it is not used
    int m_puller; // the car in front
    float m_damper;
    float m_spring;
    Vector3 m_pullerHitch;
    Vector3 m_ownHitch;
    bool m_isHitched;
    float m_looseTime; // how long it has been loose, in seconds
    int m_shadowAlpha; // the most that it may get
};
#pragma pack(pop)

extern Trailer g_trailerRecords[TRAILER_COUNT]; // 0x00519a50

int MakeTrailer(int object, std::string name);
int FindTrailer(int object); // in g_trailerRecords, or -1

#endif
