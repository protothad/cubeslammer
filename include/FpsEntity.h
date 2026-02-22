#if !defined(FPSENTITY_H_INCLUDED)
#define FPSENTITY_H_INCLUDED

#include "Entity.h"


class FpsEntity : public Entity
{
public:
    FpsEntity();
    virtual ~FpsEntity  ();
    virtual void initialize();
    virtual void update(int curtime);

    virtual void onHit(int damage, Entity *attacker, Vector &velocity, int attack_type, float info1);

    bool hasCollided() { return collided_; }
    
private:
    gameent_struct *gameent_;
    bool collided_;
};

#endif // FPSENTITY_H_INCLUDED
