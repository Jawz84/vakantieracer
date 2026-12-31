// An object on the road: a car, a police car or a piece of scenery. The names are ours.
#ifndef OBJECT_H
#define OBJECT_H

#include <string>

#include "../t_array.h"
#include "object3d.h"
#include "timing.h"
#include "vector.h"

struct Object
{
    // How the three functions divide the members is a guess. The code of the constructor needs them.
    Object() : m_name("")
    {
        Clear();
        ClearBody();
        ClearSubObjects();
        m_unk0xd8 = -1;
        m_unk0xdc = -1;
        m_unk0xe0 = -1;
        m_unk0x40 = -1;
        m_unk0x44 = -1;
    }

    void Clear()
    {
        m_hasBody = 0;
        m_unk0x1c = 0;
        m_unk0x10 = 0;
        m_type = -1;
        m_ai = -1;
        m_state = 0;
        m_unk0x50 = 1;
        m_unk0x58 = 1;
        m_sample = 0;
        m_unk0x68 = 0;
        m_unk0x70 = 0;
        m_handler = 0;
        m_unk0x74 = 0;
        m_isOpposite = 0;
        m_fadeOutTime = 0.0f;
        m_unk0x5c = 0;
        m_unk0x64 = 0;
        m_waypoint = 0;
        m_unk0x3c = -1;
        m_color = -1;
    }

    void ClearBody()
    {
        m_inverseMass = 0.0f;
        m_inverseInertia = 0.0f;
        m_restitution = 1.0f;
        m_sideSpeed = 0.0f;
        m_unk0xb4 = 0.0f;
        m_speed = 0.0f;
        m_pitchSpeed = 0.0f;
        m_turnSpeed = 0.0f;
        m_rollSpeed = 0.0f;
        m_forceX = 0.0f;
        m_forceY = 0.0f;
        m_forceZ = 0.0f;
        m_torque = 0.0f;
    }

    void ClearSubObjects()
    {
        m_subObjectCount = 0;
        memset(m_subObjects, 0, sizeof(m_subObjects));
    }

    void Create(int index, Vector3 position, Vector3 angle, int mesh, int texture, int (*unk0x68)(int), void (*unk0x70)(),
                int state, int sample);
    void CreateFromList(int index, Vector3 position, Vector3 angle, int list, int item, int (*unk0x68)(int), void (*unk0x70)(),
                        int state, int sample);
    void SetColor(unsigned int color);
    void SetVertexColor(unsigned int color);
    void SetDamageMesh(int region, int mesh); // 0x00473f50
    unsigned int GetVertexColor();
    void SetSubObjectColor(unsigned int color);
    int GetSubObject(int index);
    int GetDamageLevelCount();
    int GetMesh();
    void AddForce(Vector3 force, Vector3 at);

    Vector3& GetVelocity() { return *(Vector3*)&m_sideSpeed; }
    Vector3& GetTurnSpeed() { return *(Vector3*)&m_pitchSpeed; }

    // Take a part of a speed away, in proportion to the time of the frame.
    void SlowDown(float factor)
    {
        float time = g_timing.GetUnk0x0c();
        m_speed -= time * m_speed * factor;
    }

    void SlowSideways(float factor)
    {
        float time = g_timing.GetUnk0x0c();
        m_sideSpeed -= time * m_sideSpeed * factor;
    }

    void SlowTurn(float factor)
    {
        float time = g_timing.GetUnk0x0c();
        m_turnSpeed -= time * m_turnSpeed * factor;
    }

    std::string m_name;
    int m_unk0x10;
    int m_hasBody;
    int m_unk0x18; // bits
    int m_unk0x1c;
    int m_type;
    int m_ai; // in g_aiStates
    int m_state; // what the handler of its kind is doing with it
    int m_sample;
    int m_chunk;
    int m_unk0x34;
    int m_waypoint;
    int m_unk0x3c;
    int m_unk0x40; // of the player's car: a second object, or -1
    int m_unk0x44;
    unsigned int m_color;
    int m_isOpposite; // 1 on the lanes against the chunks
    int m_unk0x50; // of a bonus: whether it is active
    union
    {
        float m_fadeOutTime; // of a bonus
        float m_gravity;     // of an object that was hit
    };
    int m_unk0x58; // 1 while it moves
    int m_unk0x5c;
    int m_isHit;
    int m_unk0x64;
    int (*m_unk0x68)(int object);
    int (*m_handler)(int object);
    void (*m_unk0x70)();
    int m_unk0x74;
    int m_subObjects[10];
    int m_subObjectCount;
    union
    {
        float m_inverseMass;
        float m_respawnTime; // of a bonus
    };
    float m_inverseInertia;
    union
    {
        float m_restitution;
        float m_effectDuration; // of a bonus
    };
    float m_sideSpeed;
    float m_unk0xb4;
    float m_speed;
    float m_pitchSpeed;
    float m_turnSpeed;
    float m_rollSpeed;
    float m_forceX;
    float m_forceY;
    float m_forceZ;
    float m_torque;
    int m_unk0xd8;
    int m_unk0xdc; // its mesh when that can be damaged, or -1
    int m_unk0xe0; // a copy of that mesh
};

// The shape of an object.
struct Mesh
{
    char m_unk0x00[0x10];
    Vector3 m_corners[8]; // of the box around it: 0 is the lowest of each, 6 the highest
    float m_unk0x70;
    float m_radius;
    char m_unk0x78[0x80 - 0x78];
    D3DLVERTEX* m_vertices;
    int m_vertexCount;
    char m_unk0x88[0x9c - 0x88];
    int m_indexCount;
    char m_unk0xa0[0xbc - 0xa0];
};

int DoObjectsTouch(int object, int other); // 0x0047cc30

// Gives an object its mass and bounce.
void SetObjectBody(int index, Vector3 velocity, float turnSpeed, float mass, float restitution, float width,
                   float length);

extern T_ARRAY<Object> g_objectArray; // 0x00563d80
extern Mesh* g_meshes;                // 0x0058af28

// An operator of the array instead of this does not give the code of the original.
#define g_objects g_objectArray.m_items

#endif
