// The wheels, lights and windows of the cars. Defined in car_whl.cpp; the names are ours.
#ifndef CAR_WHL_H
#define CAR_WHL_H

void HandleWheels(int object, int isBraking);
void HandleTrafficLights(int object, int isBraking);
void AddCopLights(int object);
void HandleCopLights(int object, int isOn);

#endif
