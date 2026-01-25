#include <iostream>
#include <random>
#include <cmath>
#include "Ball.h"

extern int frame_count;

Ball::Ball()
{
    setXVelocity(((float) (rand() % MAX_SPEED) + 5.0) * ((rand()%2)*2-1.0));
    setYVelocity(((float) (rand() % MAX_SPEED) + 5.0) * ((rand()%2)*2-1.0));
    last_collided_with_id = -1;
    last_collision_frame = -1;
}

Ball::~Ball()
{
}

void Ball::update(int curtime)
{
    Ball *ball = NULL;
    int result = checkMove(curtime, (Entity **) &ball);
    if (result | 1) {
        float xmove = getXVelocity() * curtime / 1000.0f;
        float ymove = getYVelocity() * curtime / 1000.0f;
        if (checkCollision(xmove, 0, 0)) {
            setXVelocity(getXVelocity() * -1.0);
        }
        if (checkCollision(0, ymove, 0)) {
            setYVelocity(getYVelocity() * -1.0);
        }
        // Unstick from wall
        setPosition(getX()+xmove, getY()+ymove, 508);
    }
    if (ball) {
        //collideWith(curtime, *ball);
        resolveCollision(curtime, *ball);
        capSpeeds();
        ball->capSpeeds();
    }
}

void Ball::collideWith(int curtime, Ball &other)
{
    printf("Frame %d Collision Detected!\n", frame_count);

    // Make sure the balls separate before trigging another collision
    if ((this->last_collided_with_id == other.ball_id && this->last_collision_frame == frame_count - 1) ||
        (other.last_collided_with_id == this->ball_id && other.last_collision_frame == frame_count - 1))
    {
        this->last_collided_with_id = other.ball_id;
        this->last_collision_frame = frame_count;
        other.last_collided_with_id = this->ball_id;
        other.last_collision_frame = frame_count;
        return;
    }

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
    //float dist = std::sqrt(dist2) * (1000.0f / (float) curtime);
    float dist = std::sqrt(dist2);
    nx /= dist; ny /= dist; // unit normal from A to B

    // Velocities
    float v1x = getXVelocity();
    float v1y = getYVelocity();
    float v2x = other.getXVelocity();
    float v2y = other.getYVelocity();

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
    setXVelocity(v1t_x + v1n_after*nx);
    setYVelocity(v1t_y + v1n_after*ny);

    other.setXVelocity(v2t_x + v2n_after*nx);
    other.setYVelocity(v2t_y + v2n_after*ny);

    this->last_collided_with_id = other.ball_id;
    this->last_collision_frame = frame_count;
    other.last_collided_with_id = this->ball_id;
    other.last_collision_frame = frame_count;
}


void Ball::resolveCollision(int curtime, Ball& other)
{
    printf("Frame %d Collision Detected!\n", frame_count);

    // Make sure the balls separate before trigging another collision
    if ((this->last_collided_with_id == other.ball_id && this->last_collision_frame == frame_count - 1) ||
        (other.last_collided_with_id == this->ball_id && other.last_collision_frame == frame_count - 1))
    {
        this->last_collided_with_id = other.ball_id;
        this->last_collision_frame = frame_count;
        other.last_collided_with_id = this->ball_id;
        other.last_collision_frame = frame_count;
        return;
    }

    // Calculate the vector between the two ball centers
    float dx = other.getX() - this->getX();
    float dy = other.getY() - this->getY();
    float distance = std::sqrt(dx * dx + dy * dy);
    if (distance == 0) return; // Prevent division by zero

    // Normal vector (direction of collision)
    float nx = dx / distance;
    float ny = dy / distance;

    // Decompose velocities into normal and tangential components
    float v1n = this->getXVelocity() * nx + this->getYVelocity() * ny;
    float v2n = other.getXVelocity() * nx + other.getYVelocity() * ny;

    // Tangential components are unchanged
    float v1tx = this->getXVelocity() - v1n * nx;
    float v1ty = this->getYVelocity() - v1n * ny;
    float v2tx = other.getXVelocity() - v2n * nx;
    float v2ty = other.getYVelocity() - v2n * ny;

    // For equal masses, swap the normal components of velocity
    this->setXVelocity(v1tx + v2n * nx);
    this->setYVelocity(v1ty + v2n * ny);
    other.setXVelocity(v2tx + v1n * nx);
    other.setYVelocity(v2ty + v1n * ny);

    this->last_collided_with_id = other.ball_id;
    this->last_collision_frame = frame_count;
    other.last_collided_with_id = this->ball_id;
    other.last_collision_frame = frame_count;
}

void Ball::capSpeeds()
{
    float currentXVel = getXVelocity();
    float currentYVel = getYVelocity();
    if (currentXVel > (float) MAX_SPEED) setXVelocity((float) MAX_SPEED);
    else if (currentXVel < -(float) MAX_SPEED) setXVelocity(-(float) MAX_SPEED);
    if (currentYVel > (float) MAX_SPEED) setYVelocity((float) MAX_SPEED);
    else if (currentYVel < -(float) MAX_SPEED) setYVelocity(-(float) MAX_SPEED);
}
