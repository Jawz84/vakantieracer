// The name of the file is ours. Apart from object.h, because more names there change the code of files that include it.
#ifndef MOTION_H
#define MOTION_H

#include "vector.h"

// How much a MotionState changes in a step.
struct MotionChange
{
    Vector3 m_velocity;
    Vector3 m_position;
    float m_turnSpeed;
    float m_angle;
};

// Where an object is and how it moves.
struct MotionState
{
    Vector3 m_force;
    Vector3 m_velocity;
    Vector3 m_position;
    float m_torque;
    float m_turnSpeed;
    float m_angle;
    float m_inverseMass;
    float m_inverseInertia;

    void Step(const MotionState* from, MotionChange* change, float time);
};

#endif
