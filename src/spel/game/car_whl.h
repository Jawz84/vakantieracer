// The wheels, lights and windows of the cars. Defined in car_whl.cpp; the names are ours.
#ifndef CAR_WHL_H
#define CAR_WHL_H

void InitWheels(int type, int object);
void HandleSteeredWheels(int object, int isBraking);
void HandleWheels(int object, int isBraking);
void ReadFloatArgument(int index, float* value);
void AddCarLights(int type, int object);
void HandleTrafficLights(int object, int isBraking);
void AddCopLights(int object);
void HandleCopLights(int object, int isOn);
void DrawWaypoints(int chunk, int range);

#endif
