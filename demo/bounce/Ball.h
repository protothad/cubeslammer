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
    void collideWith(Ball &other);
    // Gemini 5.2 version of collision resolution
    void resolveCollision(Ball& other);

private:
    void capSpeeds(); // new: clamp xdir/ydir to max speed

public:
    float xdir;
    float ydir;
};

#endif // BALL_H_INCLUDED

