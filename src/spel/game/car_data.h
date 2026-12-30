// The cars. docs/reference/file-formats.md and physics.md describe the fields; the names are ours.
#ifndef CAR_DATA_H
#define CAR_DATA_H

const int CAR_COUNT = 20;

// A record of carsN.dat: how the computer's cars drive.
struct AiCarData
{
    char m_unk0x00[0x18];
    float m_acceleration[6]; // for each gear
    float m_stockMaxSpeed[6];
    float m_maxSpeed[6];
    float m_gearUp;   // the part of a gear's top speed at which the player shifts up
    float m_gearDown; // and down
    char m_unk0x68[0x6c - 0x68];
    float m_brakePower;
    float m_friction;
    char m_unk0x74[0x78 - 0x74];
    float m_steerSpeed;
};

extern AiCarData g_aiCarData[CAR_COUNT]; // 0x00516e28

void SetExtraForce(float force); // for the player's car

#endif
