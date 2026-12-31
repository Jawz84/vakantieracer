// The other racers at the start of a race and at the finish. Defined in car_race.cpp; the names are
// ours.
#ifndef CAR_RACE_H
#define CAR_RACE_H

void MakeOpponents();
void PlaceOpponents();
void FinishOpponents();
void CreateOpponentTimers();
void StartOpponentTimers();
void StopOpponentTimer(int object);
void PauseOpponentTimers();
void ResumeOpponentTimers();

#endif
