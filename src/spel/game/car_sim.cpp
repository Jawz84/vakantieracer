// How the cars drive: the computer's cars, and the forces on the player's car. The names are ours.
// Original file: a source between RED\Game\prog\car_data.cpp and Car_main.cpp. Its name is not
// known, so ours is a guess.
#include <iostream>

// GLOBAL: SPEL 0x00516e21
// _Ios_init

// GLOBAL: SPEL 0x00516e20
// _Wios_init

#include <math.h>
#include <stdlib.h>

#include "../engine/mesh.h"
#include "../engine/object.h"
#include "../engine/timing.h"
#include "ai.h"
#include "car_data.h"
#include "plr_car.h"
#include "settings.h"

void AddForces(int object, float throttle, float brake, float steer); // 0x00419360

// How much the player's car skids, 0 to 10.
// GLOBAL: SPEL 0x00516e14
int g_skid = 0;

// GLOBAL: SPEL 0x00516e28
AiCarData g_aiCarData[CAR_COUNT] = {0};

// GLOBAL: SPEL 0x005177d8
float g_rpm = 0;

// GLOBAL: SPEL 0x005177e0
CarData g_carData[CAR_COUNT] = {0};

// GLOBAL: SPEL 0x00518aa0
int g_unk0x00518aa0 = 0;

// Whether the player's car has braked until it stood still.
// GLOBAL: SPEL 0x00518aa4
bool g_isStopped = 0;

// GLOBAL: SPEL 0x00518aa5
bool g_hasExtraForce = 0;

// GLOBAL: SPEL 0x00518aa8
float g_extraForce = 0;

// GLOBAL: SPEL 0x00518aac
int g_gear = 0;

// GLOBAL: SPEL 0x00518ab0
float g_odometer = 0;

float GetPlayerAcceleration(int object, int gear, float* part); // 0x004168a0

inline float& AiCarData::GetMaxSpeed(int gear)
{
    return m_maxSpeed[g_gearboxLevel][gear];
}

// Gives the acceleration of an AI car in its gear, and how far it is to that gear's top speed.
// FUNCTION: SPEL 0x004169a0
float GetAiAcceleration(int record, float* part)
{
    int car = g_aiRecords[record].m_car;
    int gear = g_aiRecords[record].m_gear;
    float speed = g_objects[g_aiRecords[record].m_object].m_speed / g_aiCarData[car].m_maxSpeed[1][gear];
    *part = speed;
    return (1.0f - speed) * g_aiCarData[car].m_acceleration[1][gear];
}

// Lets an AI car roll back to level like a spring, and shakes it more when it drives faster.
// FUNCTION: SPEL 0x00416a00
void RollCar(int object)
{
    float force = g_objects[object].m_rollSpeed * -3.0f -
                  g_objectTypes[g_objects[object].m_type].m_roll * 3.0f;
    float& speed = g_objects[object].m_rollSpeed;
    speed += g_timing.GetUnk0x0c() * force;
    float& angle = g_objectTypes[g_objects[object].m_type].m_roll;
    angle += g_timing.GetUnk0x0c() * g_objects[object].m_rollSpeed;
    if (rand() % 10 < 5)
    {
        float& shake = g_objects[object].m_rollSpeed;
        shake += g_timing.GetUnk0x0c() * g_objects[object].m_speed * 4.0f;
    }
    else
    {
        float& shake = g_objects[object].m_rollSpeed;
        shake -= g_timing.GetUnk0x0c() * g_objects[object].m_speed * 4.0f;
    }
}

// The same for the pitch.
// FUNCTION: SPEL 0x00416b10
void PitchCar(int object)
{
    float force = g_objects[object].m_pitchSpeed * -3.0f -
                  g_objectTypes[g_objects[object].m_type].m_pitch * 3.0f;
    float& speed = g_objects[object].m_pitchSpeed;
    speed += g_timing.GetUnk0x0c() * force;
    float& angle = g_objectTypes[g_objects[object].m_type].m_pitch;
    angle += g_timing.GetUnk0x0c() * g_objects[object].m_pitchSpeed;
    if (rand() % 10 < 5)
    {
        float& shake = g_objects[object].m_pitchSpeed;
        shake += g_timing.GetUnk0x0c() * g_objects[object].m_speed * 4.0f;
    }
    else
    {
        float& shake = g_objects[object].m_pitchSpeed;
        shake -= g_timing.GetUnk0x0c() * g_objects[object].m_speed * 4.0f;
    }
}

// The speed and the gear of the player's car, in the simple way.
// FUNCTION: SPEL 0x00416f00
void DrivePlayer(int object, float throttle, float brake)
{
    int lastGear = 4 + (g_gearboxLevel != 0);
    float time = g_timing.GetUnk0x0c();
    if (throttle == 0.0f)
    {
        if (g_objects[object].m_speed < 0.0f)
        {
            g_objects[object].m_speed += time * g_aiCarData[g_playerCar].m_friction;
            if (g_objects[object].m_speed > 0.0f)
                g_objects[object].m_speed = 0.0f;
        }
        else
        {
            g_objects[object].m_speed -= time * g_aiCarData[g_playerCar].m_friction;
            if (g_objects[object].m_speed < 0.0f)
                g_objects[object].m_speed = 0.0f;
        }
    }
    if (throttle > 0.0f)
        g_isStopped = false;
    float part;
    float speed = g_objects[object].m_speed;
    float acceleration = GetPlayerAcceleration(object, g_gear, &part);
    if (g_objects[object].m_speed > 1.0f)
    {
        if (part > g_aiCarData[g_playerCar].m_gearUp && g_gear < lastGear)
        {
            g_gear++;
            acceleration = GetPlayerAcceleration(object, g_gear, &part);
        }
        if (part < g_aiCarData[g_playerCar].m_gearDown && g_gear > 0)
        {
            g_gear--;
            acceleration = GetPlayerAcceleration(object, g_gear, &part);
        }
    }
    float brakePower = g_aiCarData[g_playerCar].m_brakePower;
    if (brakePower > 0.0f)
        brakePower = -brakePower;
    if (g_absLevel)
        brakePower -= 0.5f;
    if (g_handbrake)
    {
        acceleration = 0.0f;
        brakePower = 0.0f;
    }
    g_objects[object].m_speed = (acceleration * throttle + brakePower * brake) * time + speed;
    if (brake > 0.0f)
    {
        g_unk0x00518aa0 = 1;
        if (fabs(g_objects[object].m_speed) < 0.4f && !g_isStopped)
        {
            g_objects[object].m_speed = 0.0f;
            g_isStopped = true;
        }
        brake = brake * g_objects[object].m_speed;
        if (brake > 1000.0f)
            brake = 1000.0f;
        float& pitch = g_objects[object].m_pitchSpeed;
        pitch -= g_timing.GetUnk0x0c() * brake * 0.5f;
    }
    else
        g_unk0x00518aa0 = 0;
    if (g_objects[object].m_speed <= 0.0f)
    {
        g_unk0x00518aa0 = 0;
        g_rpm = 800.0f;
    }
    if (g_objects[object].m_speed < 0.0f && throttle > 0.0f)
        g_unk0x00518aa0 = 1;
    if (g_objects[object].m_speed < -13.333f)
        g_objects[object].m_speed = -13.333f;
}

// The comparison needs the stubs in this file: functions that call them also call others that do not
// match yet, and without them these calls look the same.
// STUB: SPEL 0x00417aa0
void StopCar(int object)
{
}

// The direction in which the object sees the point, from -2048 to 2048: 4096 is a full turn.
// FUNCTION: SPEL 0x00417d70
int GetAngleTo(int object, Vector3 position)
{
    float x, z, angle, bearing;
    x = position.x - g_objectTypes[g_objects[object].m_type].m_position.x;
    z = position.z - g_objectTypes[g_objects[object].m_type].m_position.z;
    if (x == 0.0f)
        x = 0.0f; // the original divides by 0 here
    else if (x > 0.0f && x < 0.1f)
        x = 0.1f;
    else if (x < 0.0f && x > -0.1f)
        x = -0.1f;
    angle = (float)atan(z / x) * 0.15915494f; // 1 / (2 * pi)
    angle = angle * 4096.0f;
    if (x > 0.0f)
        bearing = angle + 3072.0f;
    else
        bearing = angle + 1024.0f;
    bearing -= g_objectTypes[g_objects[object].m_type].m_angle;
    if (bearing > 2048.0f)
        bearing -= 4096.0f;
    if (bearing < -2048.0f)
        bearing += 4096.0f;
    return (int)bearing;
}

// The speed and the gear of an AI car. It brakes with the power of the player's car.
// FUNCTION: SPEL 0x00417e70
void Accelerate(int record)
{
    int object = g_aiRecords[record].m_object;
    int car = g_aiRecords[record].m_car;
    float throttle = g_aiRecords[record].m_unk0x8c;
    float brake = g_aiRecords[record].m_unk0x90;
    float time = g_timing.GetUnk0x0c();
    if (throttle == 0.0f)
    {
        if (g_objects[object].m_speed < 0.0f)
        {
            g_objects[object].m_speed += time * g_aiCarData[car].m_friction;
            if (g_objects[object].m_speed > 0.0f)
                g_objects[object].m_speed = 0.0f;
        }
        else
        {
            g_objects[object].m_speed -= time * g_aiCarData[car].m_friction;
            if (g_objects[object].m_speed < 0.0f)
                g_objects[object].m_speed = 0.0f;
        }
    }
    if (throttle > 0.0f)
        g_aiRecords[record].m_isStopped = 0;
    float part;
    float speed = g_objects[object].m_speed;
    float acceleration = GetAiAcceleration(record, &part);
    g_aiRecords[record].m_gear = -1;
    for (int gear = 0; gear < 5; gear++)
    {
        if (g_aiCarData[car].m_maxSpeed[1][gear] * g_aiCarData[car].m_gearUp > g_objects[object].m_speed)
        {
            g_aiRecords[record].m_gear = gear;
            acceleration = GetAiAcceleration(record, &part);
            gear = 5;
        }
    }
    if (g_aiRecords[record].m_gear == -1)
        g_aiRecords[record].m_gear = 5;
    float brakePower = g_aiCarData[g_playerCar].m_brakePower;
    if (brakePower > 0.0f)
        brakePower = -brakePower;
    if (g_aiRecords[record].m_unk0x94)
    {
        acceleration = 0.0f;
        brakePower = 0.0f;
    }
    g_objects[object].m_speed = (brakePower * brake + acceleration * throttle) * time + speed;
    if (brake > 0.0f)
    {
        if (fabs(g_objects[object].m_speed) < 0.4f && !g_aiRecords[record].m_isStopped)
        {
            g_objects[object].m_speed = 0.0f;
            g_aiRecords[record].m_isStopped = 1;
        }
        float force = brake * g_objects[object].m_speed;
        if (force > 1000.0f)
            force = 1000.0f;
        float& pitch = g_objects[object].m_pitchSpeed;
        pitch -= g_timing.GetUnk0x0c() * force;
    }
    if (g_objects[object].m_speed < -13.333f)
        g_objects[object].m_speed = -13.333f;
}

// FUNCTION: SPEL 0x004187f0
int GetGear()
{
    return g_gear;
}

// Steers a car that drives slowly.
// FUNCTION: SPEL 0x00418800
void SteerSlowly(int object, float steer)
{
    Object& car = g_objects[object];
    float time = g_timing.GetUnk0x0c();
    float change = time * car.m_turnSpeed * 3.0f;
    float turn;
    if (car.m_speed < 0.0f)
        turn = g_timing.GetUnk0x0c() * steer * -0.05f;
    else
        turn = g_timing.GetUnk0x0c() * steer * 0.05f;
    g_objects[object].m_turnSpeed -= change;
    g_objects[object].m_turnSpeed -= turn;
    float& sideSpeed = g_objects[object].m_sideSpeed;
    sideSpeed -= g_timing.GetUnk0x0c() * g_objects[object].m_sideSpeed * 4.0f;
}

// FUNCTION: SPEL 0x004188d0
void AccelerateSlowly(int object, float throttle, float brake)
{
    float change = g_timing.GetUnk0x0c() * throttle * 0.1f - g_timing.GetUnk0x0c() * brake * 0.1f;
    g_objects[object].m_speed += change;
    if (throttle == 0.0f && brake == 0.0f)
    {
        float& speed = g_objects[object].m_speed;
        speed -= g_timing.GetUnk0x0c() * g_objects[object].m_speed * 0.2f;
    }
}

// The angle between the direction of the tyres of an axle and the one in which they move.
// FUNCTION: SPEL 0x00418980
float GetSlipAngle(int object, int wheel, float steer)
{
    float rear = g_carData[g_playerCar].m_rearDistance;
    float angle;
    if (wheel < 2)
    {
        if (g_objects[object].m_speed == 0.0f)
            angle = 0.0f;
        else
            angle = steer * g_carData[g_playerCar].m_maxSteerAngle * 0.01f -
                    (float)atan((g_objects[object].m_sideSpeed -
                                 g_carData[g_playerCar].m_frontDistance * g_objects[object].m_turnSpeed) /
                                g_objects[object].m_speed);
    }
    else
    {
        if (g_objects[object].m_speed == 0.0f)
            angle = 0.0f;
        else
        {
            float turn = g_objects[object].m_turnSpeed;
            angle = -(float)atan((turn * rear + g_objects[object].m_sideSpeed) / g_objects[object].m_speed);
        }
    }
    if (g_objects[object].m_speed < 0.0f)
        angle = -angle;
    return angle;
}

// The weight on an axle. Wheels 0 and 1 are in front.
// FUNCTION: SPEL 0x00418a50
float GetAxleLoad(int wheel, int object)
{
    float mass = g_objects[object].m_inverseMass;
    mass = 1.0f / mass;
    float load;
    if (wheel < 2)
        load = mass * g_carData[g_playerCar].m_frontShare * 9.8f;
    else
    {
        load = mass * g_carData[g_playerCar].m_rearShare * 9.8f;
        if (g_handbrake)
            load *= 0.6f;
    }
    return load;
}

// The force with which the tyres of an axle push the car sideways.
// FUNCTION: SPEL 0x00418ac0
Vector3 GetTyreForce(int object, float slip, int wheel, float steer)
{
    Vector3 force(0.0f, 0.0f, 0.0f);
    float a, b, c;
    if (wheel == 0 || wheel == 1)
    {
        a = g_carData[g_playerCar].m_frontTyreA[g_tyreLevel];
        b = g_carData[g_playerCar].m_frontTyreB[g_tyreLevel];
        c = g_carData[g_playerCar].m_frontTyreC[g_tyreLevel];
    }
    else
    {
        a = g_carData[g_playerCar].m_rearTyreA[g_tyreLevel];
        b = g_carData[g_playerCar].m_rearTyreB[g_tyreLevel];
        c = g_carData[g_playerCar].m_rearTyreC[g_tyreLevel];
    }
    float angle = steer * g_carData[g_playerCar].m_maxSteerAngle * 0.01f;
    float load = GetAxleLoad(wheel, object) * 0.25f;
    force.x = ((float)sin(c * slip) * b + a * slip) * load * (float)cos(angle);
    return force;
}

// FUNCTION: SPEL 0x00418bd0
void AddAxleForces(int object, Vector3 front, Vector3 rear)
{
    Vector3 at(0.0f, 0.0f, 0.0f);
    at.z = g_carData[g_playerCar].m_frontDistance;
    g_objects[object].AddForce(front, at);
    at.z = -g_carData[g_playerCar].m_rearDistance;
    g_objects[object].AddForce(rear, at);
}

// FUNCTION: SPEL 0x00418cb0
void AddTyreForces(int object, float steer)
{
    float frontSlip = GetSlipAngle(object, 0, steer);
    Vector3 front = GetTyreForce(object, frontSlip, 0, steer);
    float rearSlip = GetSlipAngle(object, 2, steer);
    Vector3 rear = GetTyreForce(object, rearSlip, 2, steer);
    AddAxleForces(object, front, rear);
}

// FUNCTION: SPEL 0x00418d50
float GetTorque()
{
    float a = g_carData[g_playerCar].m_engineA[g_engineLevel];
    float b = g_carData[g_playerCar].m_engineB[g_engineLevel];
    float c = g_carData[g_playerCar].m_engineC[g_engineLevel];
    return (a * g_rpm + b) * g_rpm + c;
}

// The force of the engine and the brakes. The weight on the axle is not used.
// FUNCTION: SPEL 0x00418d90
Vector3 GetDriveForce(int object, int wheel, float throttle, float brake)
{
    Vector3 force(0.0f, 0.0f, 0.0f);
    GetAxleLoad(wheel, object);
    float drive = GetTorque() * g_carData[g_playerCar].m_gears[g_gearboxLevel][g_gear] * throttle *
                  (3.07f * 0.01f); // 0.0307f differs in the last bit
    float brakeForce = brake * g_carData[g_playerCar].m_maxBrakeForce * 0.01f;
    if (g_absLevel == 1)
        brakeForce *= 1.2f;
    else if (g_absLevel == 2)
        brakeForce *= 1.5f;
    float extra;
    if (g_turbo)
        extra = 4000.0f;
    else
        extra = 0.0f;
    if (g_hasExtraForce)
        extra += g_extraForce;
    force.z += drive;
    force.z += extra;
    force.z -= brakeForce;
    return force;
}

// STUB: SPEL 0x00418e80
Vector3 GetResistance(int object)
{
    return Vector3(0.0f, 0.0f, 0.0f);
}

// The handbrake slows the car down until it stands still.
// FUNCTION: SPEL 0x00419010
void AddDriveForces(int object, float throttle, float brake)
{
    Vector3 rear(0.0f, 0.0f, 0.0f);
    int rpm = (int)g_rpm;
    if (g_objects[object].m_speed < 0.0f)
        g_rpm = 4000.0f;
    Vector3 force = GetDriveForce(object, 0, throttle, brake);
    force += GetResistance(object);
    g_rpm = rpm;
    if (g_handbrake)
    {
        if (g_objects[object].m_speed > 0.0f)
        {
            if (g_objects[object].m_speed >= 10.0f)
                force.z -= 30000.0f;
            else
                force.z -= g_objects[object].m_speed * 1000.0f;
        }
        else if (g_objects[object].m_speed > -10.0f)
            force.z -= g_objects[object].m_speed * 1000.0f;
        else
            force.z += 30000.0f;
    }
    AddAxleForces(object, force, rear);
}

// STUB: SPEL 0x00419190
void ChooseGear(int object)
{
}

// The brake lights are on when the car drives the other way than the driver wants.
// FUNCTION: SPEL 0x004192d0
void SetBrakeLight(float throttle, float brake)
{
    g_brakeLight = 0;
    if (throttle > 0.0f && g_objects[g_playerObject].m_speed < 0.0f)
        g_brakeLight = 1;
    if (brake > 0.0f && g_objects[g_playerObject].m_speed > 0.0f)
        g_brakeLight = 1;
}

// The forces on the player's car. Below 10 m/s it steers without the tyres.
// FUNCTION: SPEL 0x00419360
void AddForces(int object, float throttle, float brake, float steer)
{
    SetBrakeLight(throttle, brake);
    if (g_gameState == 8)
    {
        StopCar(object);
        return;
    }
    if (g_gameState != 0)
    {
        g_handbrake = 1;
        throttle = 0.0f;
        brake = 0.0f;
    }
    g_skid = 0;
    if (CountWheelsOnGround(object) >= 2)
    {
        float forward = g_objects[object].m_speed;
        float side = g_objects[object].m_sideSpeed;
        float square = side * side + forward * forward;
        float& speed = g_objects[object].m_speed;
        if (square < 100.0f)
        {
            if (square < 5.0f)
            {
                float factor = square * 0.2f;
                steer *= factor;
            }
            SteerSlowly(object, steer);
        }
        else
        {
            // Never true: the square is at least 100 here.
            if (square < 20.0f)
            {
                steer = (3.0f - square * 0.15f + 1.0f) * steer;
                speed -= g_timing.GetUnk0x0c() * g_objects[object].m_speed * 0.1f;
            }
            AddTyreForces(object, steer);
        }
        AddDriveForces(object, throttle, brake);
        ChooseGear(object);
        if (g_objects[object].m_speed < -15.0f)
            g_objects[object].m_speed = -15.0f;
        g_skid = (int)fabs(g_objects[object].m_sideSpeed * 0.5f);
        if (g_skid > 10)
            g_skid = 10;
        if (g_handbrake && fabs(g_objects[object].m_speed) > 1.0)
            g_skid = 10;
    }
    g_odometer += g_objects[object].m_speed;
}

// The force that a bonus gives the car.
// FUNCTION: SPEL 0x00419560
void SetExtraForce(float force)
{
    g_hasExtraForce = true;
    if (force > 50000.0f)
        g_extraForce = 50000.0f;
    else if (force < 0.0f)
        g_extraForce = 0.0f;
    else
        g_extraForce = force;
}

// FUNCTION: SPEL 0x004195b0
void ClearExtraForce()
{
    g_hasExtraForce = false;
}

// FUNCTION: SPEL 0x004195c0
bool HasExtraForce()
{
    return g_hasExtraForce;
}

// Where a sub-object of the object is, a wheel for example.
// FUNCTION: SPEL 0x00419680
Vector3 GetSubObjectPosition(int object, int index)
{
    return g_objectTypes[g_objects[object].GetSubObject(index)].m_position;
}

// The width of an object in meters.
// FUNCTION: SPEL 0x004196d0
float GetWidth(int object)
{
    int mesh = g_objects[object].GetMesh();
    return (g_meshes[mesh].m_bounds.m_corners[6].x - g_meshes[mesh].m_bounds.m_corners[0].x) * 0.1f;
}

// FUNCTION: SPEL 0x00419710
float GetLength(int object)
{
    int mesh = g_objects[object].GetMesh();
    return (g_meshes[mesh].m_bounds.m_corners[6].z - g_meshes[mesh].m_bounds.m_corners[0].z) * 0.1f;
}
