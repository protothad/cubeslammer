#if !defined(BALL_H_INCLUDED)
#define BALL_H_INCLUDED

#include "Entity.h"


class Ball : public Entity
{
public:
    Ball();
    virtual ~Ball();

    virtual void update(int curtime);

    // Resolve an elastic collision with another Ball (equal mass).
    // Updates both balls' `xdir` and `ydir` based on their positions
    // (use `getX()`/`getY()` from Entity) and current velocities.
    // Claude Sonnet version of collision resolution
    void collideWith(int curtime, Ball &other);
    // Gemini 5.2 version of collision resolution
    void resolveCollision(int curtime, Ball& other);

private:
    void capSpeeds(); // new: clamp max speed
    int last_collided_with_id;
    int last_collision_frame;

public:
    const int MAX_SPEED = 95;
    int ball_id = -1;
};

#endif // BALL_H_INCLUDED

