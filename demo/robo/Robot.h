#if !defined(ROBOT_H_INCLUDED)
#define ROBOT_H_INCLUDED

#include "FpsEntity.h"


class Robot : public FpsEntity
{
public:
    Robot();
    virtual ~Robot();
    virtual void update(int curtime);

    virtual void onHit(int damage, Entity *attacker, Vector &velocity, int attack_type, float info1);
    virtual void onCollision(int collision_type, Entity *other_entity);

private:
    bool alive;
public:
    const int MAX_SPEED = 50;
    float xspeed;
    float yspeed;
    int trigger;
};

#endif // ROBOT_H_INCLUDED

