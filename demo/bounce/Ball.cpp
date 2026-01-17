#include <iostream>
#include <random>
#include "Ball.h"

Ball::Ball()
{
    xdir = ((rand() % 60) / 60.0 + 0.1) * ((rand()%2)*2-1.0);
    ydir = ((rand() % 60) / 60.0 + 0.1) * ((rand()%2)*2-1.0);
}

Ball::~Ball()
{
}

void Ball::update(int curtime)
{
    if (!move(xdir, ydir, 0)) {
        if (checkCollision(xdir, 0, 0)) {
            xdir *= -1.0;
        }
        if (checkCollision(0, ydir, 0)) {
            ydir *= -1.0;
        }
        // TDP unstick from wall... need to fix this
        setPosition(getX()+xdir, getY()+ydir, 508);
    }
}

