#include <iostream>
#include <random>
#include <cmath>
#include "Robot.h"


Robot::Robot()
{
    xspeed = ((float) (rand() % MAX_SPEED) + 5.0) * ((rand()%2)*2-1.0);
    yspeed = ((float) (rand() % MAX_SPEED) + 5.0) * ((rand()%2)*2-1.0);
    //setBounds(4.0f, 2.0f, 12.0f);
    setBounds(4.0f, 4.0f, 6.0f);
}

Robot::~Robot()
{
}

void Robot::update(int curtime)
{
    //printf("TDP: in Robot update\n");
    setXVelocity(xspeed);
    setYVelocity(yspeed);

    FpsEntity::update(curtime);
}