#if !defined(GAMEENTITY_H_INCLUDED)
#define GAMEENTITY_H_INCLUDED

#include "Entity.h"

// Wrapper class for the Tesseract gameent struct

class GameEntity : Entity
{
public:
    GameEntity();
    virtual ~GameEntity();

    virtual void update(int curtime);
    virtual void render();

protected:
    //entity_struct *entity_;
};

#endif // ENTITY_H_INCLUDED
