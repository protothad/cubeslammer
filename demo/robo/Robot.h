#if !defined(ROBOT_H_INCLUDED)
#define ROBOT_H_INCLUDED

#include "FpsEntity.h"


class Robot : public FpsEntity
{
public:
    Robot();
    virtual ~Robot();
    virtual void update(int curtime);

private:
public:
    const int MAX_SPEED = 50;
    float xspeed;
    float yspeed;
};

#endif // ROBOT_H_INCLUDED

