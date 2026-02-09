#if !defined(FPSENTITY_H_INCLUDED)
#define FPSENTITY_H_INCLUDED

#include "Entity.h"


class FpsEntity : public Entity
{
public:
    FpsEntity();
    virtual ~FpsEntity  ();
    //virtual void initialize();
    virtual void update(int curtime);

private:
    gameent_struct *gameent_;
};

#endif // FPSENTITY_H_INCLUDED
