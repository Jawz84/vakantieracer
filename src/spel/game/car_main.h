// The cars on the road. Defined in car_main.cpp; the names are ours.
#ifndef CAR_MAIN_H
#define CAR_MAIN_H

const int CAR_LIST_COUNT = 250;

struct CarListEntry
{
    int m_isUsed;
    int m_object;
    int m_kind; // such as CAR_COP
};

extern CarListEntry g_carList[CAR_LIST_COUNT]; // 0x00518ae0

void AddToCarList(int object, int kind);

#endif
