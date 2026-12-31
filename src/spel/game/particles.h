// Dirt, leaves and other pieces that fly around. Defined in particles.cpp, which is a guess;
// the names are ours.
#ifndef PARTICLES_H
#define PARTICLES_H

// They start at the first object, with the speed and the angle of the second.
int StartLeafs(int source, int object);     // 0x00444620
int StartMail(int source, int object);      // 0x004446c0
int StartSparks(int source, int object);    // 0x00444760
int StartTrash(int source, int object);     // 0x00444800
int StartBirds(int source, int object);     // 0x004448a0
int StartPaper(int source, int object);     // 0x00444940
int StartWheelDirt(int source, int object); // 0x004449e0
int StartWheelWater(int source, int object); // 0x00444d30
int StartCarParts(int source, int object);  // 0x00445080

#endif
