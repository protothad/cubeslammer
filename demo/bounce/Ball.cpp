#include <iostream>
#include <random>
#include <cmath>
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
    Ball *ball = NULL;
    int result = checkMove(xdir, ydir, 0, (Entity **) &ball);
    if (result | 1) {
        if (checkCollision(xdir, 0, 0)) {
            xdir *= -1.0;
        }
        if (checkCollision(0, ydir, 0)) {
            ydir *= -1.0;
        }
        // TDP unstick from wall... need to fix this
        setPosition(getX()+xdir, getY()+ydir, 508);
    }
    if (ball) {
        //collideWith(*ball);
        resolveCollision(*ball);
        capSpeeds();
        ball->capSpeeds();
    }
}

void Ball::collideWith(Ball &other)
{
    float ax = getX();
    float ay = getY();
    float bx = other.getX();
    float by = other.getY();

    float nx = bx - ax;
    float ny = by - ay;
    float dist2 = nx*nx + ny*ny;
    const float EPS = 1e-6f;
    if (dist2 < EPS) {
        nx = 1.0f; ny = 0.0f;
        dist2 = 1.0f;
    }
    float dist = std::sqrt(dist2);
    nx /= dist; ny /= dist; // unit normal from A to B

    // Velocities
    float v1x = xdir;
    float v1y = ydir;
    float v2x = other.xdir;
    float v2y = other.ydir;

    // Decompose velocities into normal and tangential components
    float v1n = v1x*nx + v1y*ny;
    float v1t_x = v1x - v1n*nx;
    float v1t_y = v1y - v1n*ny;

    float v2n = v2x*nx + v2y*ny;
    float v2t_x = v2x - v2n*nx;
    float v2t_y = v2y - v2n*ny;

    // For equal masses and perfectly elastic collision, swap normal components
    float v1n_after = v2n;
    float v2n_after = v1n;

    // Reconstruct final velocities
    xdir = v1t_x + v1n_after*nx;
    ydir = v1t_y + v1n_after*ny;

    other.xdir = v2t_x + v2n_after*nx;
    other.ydir = v2t_y + v2n_after*ny;
}


void Ball::resolveCollision(Ball& other)
{
    // 1. Calculate the vector between the two ball centers
    float dx = other.getX() - this->getX();
    float dy = other.getY() - this->getY();
    float distance = std::sqrt(dx * dx + dy * dy);

    if (distance == 0) return; // Prevent division by zero

    // 2. Normal vector (direction of collision)
    float nx = dx / distance;
    float ny = dy / distance;

    // 3. Dot product of the velocities and the normal
    // This represents the magnitude of motion along the collision axis
    float p1 = this->xdir * nx + this->ydir * ny;
    float p2 = other.xdir * nx + other.ydir * ny;

    // 4. Swap the components along the normal (perfectly elastic collision)
    float efficiency = p1 - p2;

    this->xdir -= efficiency * nx;
    this->ydir -= efficiency * ny;
    other.xdir += efficiency * nx;
    other.ydir += efficiency * ny;
}

void Ball::capSpeeds()
{
    const float MAX_SPEED = 1.0f;
    if (xdir > MAX_SPEED) xdir = MAX_SPEED;
    else if (xdir < -MAX_SPEED) xdir = -MAX_SPEED;
    if (ydir > MAX_SPEED) ydir = MAX_SPEED;
    else if (ydir < -MAX_SPEED) ydir = -MAX_SPEED;
}
