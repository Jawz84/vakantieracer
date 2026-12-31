// The cars on the road. Original file: RED\Game\prog\Car_main.cpp. The functions from 0x00419c80 on
// lie between Car_main.cpp and Car_Parts.cpp, so for these the file is a guess.
// get_free_car_list_entry comes from its message, the other names are ours.
//
// FatalError gets the path and the line of the original source, so they are written out here.
#include <iostream>

// GLOBAL: SPEL 0x00518ad9
// _Ios_init

// GLOBAL: SPEL 0x00518ad8
// _Wios_init

#include "../dxdraw/initlib.h"
#include "../engine/object.h"
#include "../engine/object3d.h"
#include "../engine/animsys.h"
#include "car_data.h"
#include "plr_car.h"
#include "settings.h"

#define SOURCE "D:\\Work\\RED\\Game\\prog\\Car_main.cpp"

const int CAR_LIST_COUNT = 250;

struct CarListEntry
{
    int m_used;
    int m_unk0x04;
    int m_unk0x08;
};

// GLOBAL: SPEL 0x00518ae0
CarListEntry g_carList[CAR_LIST_COUNT] = {0};

// FUNCTION: SPEL 0x00419860
float GetTopSpeed(int car)
{
    if (car < 0 || car >= CAR_COUNT)
        FatalError("%s (%d) Incorrect index car : %d", SOURCE, 370, car);
    float speed;
    if (g_gearboxLevel)
        speed = g_aiCarData[car].m_maxSpeed[5];
    else
        speed = g_aiCarData[car].m_stockMaxSpeed[4];
    if (g_engineLevel)
        speed += 4.0f;
    return speed;
}

// FUNCTION: SPEL 0x00419bd0
void MakeShadow()
{
    Vector3 angle(0.0f, 0.0f, 0.0f);
    Vector3 position(0.0f, 0.0f, 0.0f);
    int type = g_animSystem.Find("S_SHADOW");
    g_unk0x0054cba6 = CreateObjectType(position, angle, type, 0, 0);
    g_objectTypes[g_unk0x0054cba6].m_unk0xa1 = 2;
}

// FUNCTION: SPEL 0x00419c80
void SetShadow(int object)
{
    g_objects[object].m_unk0x3c = g_unk0x0054cba6;
}

// FUNCTION: SPEL 0x00419ca0
void DeleteShadow()
{
    DeleteObjectType(g_unk0x0054cba6);
}

// FUNCTION: SPEL 0x00419cb0
int get_free_car_list_entry()
{
    for (int i = 0; i < CAR_LIST_COUNT; i++)
        if (!g_carList[i].m_used)
            return i;
    FatalError("(get_free_car_list_entry) no more free entry's");
    return -1;
}

// FUNCTION: SPEL 0x00419d00
void AddToCarList(int a, int b)
{
    int index = get_free_car_list_entry();
    g_carList[index].m_used = 1;
    g_carList[index].m_unk0x04 = a;
    g_carList[index].m_unk0x08 = b;
}
