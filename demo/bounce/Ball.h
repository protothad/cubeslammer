#if !defined(BALL_H_INCLUDED)
#define BALL_H_INCLUDED

#include "Entity.h"

class Ball : public Entity
{
public:
    Ball();
    virtual ~Ball();

    virtual void update(int curtime);

public:
    float xdir;
    float ydir;
};

#endif // BALL_H_INCLUDED

