// The cars on the road. Defined in car_main.cpp; the names are ours.
#ifndef CAR_MAIN_H
#define CAR_MAIN_H

#include <string>

const int CAR_LIST_COUNT = 250;

// The kinds of cars.
const int CAR_PLAYER = 1;
const int CAR_TRAFFIC = 2;
const int CAR_OPPONENT = 3;
const int CAR_COP = 4;

struct CarListEntry
{
    int m_isUsed;
    int m_object;
    int m_kind; // such as CAR_COP
};

extern CarListEntry g_carList[CAR_LIST_COUNT]; // 0x00518ae0

// Makes a car of vehicles.ini and gives its object.
int MakeCar(std::string name, int chunk, int lane, int side, int direction, int (*handler)(int), int (*hit)(int),
            int kind); // 0x00419900

void AddToCarList(int object, int kind);

#endif
