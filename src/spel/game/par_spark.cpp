// The sparks that fly off when a car hits something. Original file: RED\Game\prog\par_spark.cpp.
// Only the functions at 0x00448fb0 and 0x004492d0, which are not written yet, name it. The functions
// before them lie between Par_Paper.cpp and this one, so for these the file is likely. CSparkEmitter and
// CSparkParticle are names from messages of the original, the other names are ours.
#include <iostream>

// GLOBAL: SPEL 0x0055addd
// _Ios_init

// GLOBAL: SPEL 0x0055addc
// _Wios_init

#include "../engine/animsys.h"
#include "par_main.h"
#include "par_trash.h"

// VTABLE: SPEL 0x004e0788
class CSparkParticle : public CParticle
{
public:
    CSparkParticle(float lifeTime, float mass, Vector3* speed, Vector3* position);

    virtual bool DoUpdate(float time);
    bool Update(float time);
    void Draw();
    virtual void DoDraw();
    float GetGravity();

private:
    float m_gravity;
};

// Packed, as its base class is.
#pragma pack(push, 1)
// VTABLE: SPEL 0x004e0780
class CSparkEmitter : public CEmitter
{
public:
    CSparkEmitter(int count, D3DMATRIX matrix, Vector3 velocity, Vector3* direction);

    virtual bool DoUpdate(float time, float ground);
    void Draw(D3DMATRIX matrix);
    virtual void DoDraw(D3DMATRIX matrix);

private:
    CSparkParticle* m_particles;
};
#pragma pack(pop)

// Each spark starts where the one before it ends up a quarter of a second later.
// FUNCTION: SPEL 0x00448a80
CSparkEmitter::CSparkEmitter(int count, D3DMATRIX matrix, Vector3 velocity, Vector3* direction)
    : CEmitter(matrix, velocity, direction)
{
    m_radius = 1.0f;
    m_texture = g_animSystem.FindTexture("S_SFX.PCX");
    Vector3 position;
    Vector3 speed;
    position.x = GetRandom(-m_radius, m_radius);
    position.y = 0.0f;
    position.z = GetRandom(-m_radius, m_radius);
    speed.x = GetRandom(position.x * -15.0f, position.x * 15.0f) * direction->x;
    speed.y = GetRandom(2.0f, 5.0f) * direction->y;
    speed.z = GetRandom(position.z * -15.0f, position.z * 15.0f) * direction->z;
    CSparkParticle* first = new CSparkParticle(GetRandom(0.0f, 1.0f), GetRandom(0.5f, 2.0f), &speed, &position);
    m_particles = first;
    position.x += speed.x * 0.25f;
    position.y += speed.y * 0.25f;
    position.z += speed.z * 0.25f;
    speed.y += first->GetGravity() * 0.25f;
    first->Add(new CSparkParticle(m_particles->GetLifeTime(), GetRandom(0.5f, 2.0f), &speed, &position));
    CSparkParticle* second = (CSparkParticle*)first->GetNext();
    for (int i = 2; i <= count / 2; i++)
    {
        position.x = GetRandom(-m_radius, m_radius);
        position.y = 0.0f;
        position.z = GetRandom(-m_radius, m_radius);
        speed.x = GetRandom(position.x * -15.0f, position.x * 15.0f) * direction->x;
        speed.y = GetRandom(2.0f, 5.0f) * direction->y;
        speed.z = GetRandom(position.z * -15.0f, position.z * 15.0f) * direction->z;
        second->Add(new CSparkParticle(GetRandom(0.0f, 1.0f), GetRandom(0.5f, 2.0f), &speed, &position));
        first = (CSparkParticle*)second->GetNext();
        position.x += speed.x * 0.25f;
        position.y += speed.y * 0.25f;
        position.z += speed.z * 0.25f;
        speed.y += first->GetGravity() * 0.25f;
        first->Add(new CSparkParticle(first->GetLifeTime(), GetRandom(0.5f, 2.0f), &speed, &position));
        second = (CSparkParticle*)first->GetNext();
    }
}

// FUNCTION: SPEL 0x00448ef0
bool CSparkEmitter::DoUpdate(float time, float ground)
{
    m_age += time;
    if (m_particles == 0)
        return false;
    m_matrix(3, 0) += m_speed.x * time;
    m_matrix(3, 1) += m_speed.y * time;
    m_matrix(3, 2) += m_speed.z * time;
    CSparkParticle* particle = m_particles;
    while (particle)
    {
        if (!particle->Update(time))
        {
            CSparkParticle* dead = particle;
            particle = (CSparkParticle*)particle->GetNext();
            m_particles = (CSparkParticle*)dead->Remove();
        }
        else
            particle = (CSparkParticle*)particle->GetNext();
    }
    return true;
}

// FUNCTION: SPEL 0x00448f90
void CSparkEmitter::Draw(D3DMATRIX matrix)
{
    DoDraw(matrix);
}

// FUNCTION: SPEL 0x00449180
CSparkParticle::CSparkParticle(float lifeTime, float mass, Vector3* speed, Vector3* position)
    : CParticle(lifeTime, mass, speed, position)
{
    m_unk0x40 = 1.0f;
    m_unk0x44 = 1.0f;
    m_unk0x48 = 1.0f;
    m_alpha = 1.0f;
    m_gravity = -10.0f;
}

// FUNCTION: SPEL 0x004491d0
bool CSparkParticle::DoUpdate(float time)
{
    m_age += time;
    if (m_age > m_lifeTime)
        return false;
    Vector3 force;
    force.x = m_force.x;
    force.y = m_force.y + m_gravity * m_mass;
    force.z = m_force.z;
    m_speed.x += force.x / m_mass * time;
    m_speed.y += force.y / m_mass * time;
    m_speed.z += force.z / m_mass * time;
    m_position.x += m_speed.x * time;
    m_position.y += m_speed.y * time;
    m_position.z += m_speed.z * time;
    if (m_age > m_lifeTime * 0.5)
    {
        float half = m_lifeTime * 0.5f;
        m_alpha = 1.0f - (m_age - half) / half;
    }
    return true;
}

// FUNCTION: SPEL 0x004492b0
bool CSparkParticle::Update(float time)
{
    return DoUpdate(time);
}

// FUNCTION: SPEL 0x004492c0
void CSparkParticle::Draw()
{
    DoDraw();
}

// FUNCTION: SPEL 0x00449480
float CSparkParticle::GetGravity()
{
    return m_gravity;
}
