#if !defined(MYGAME_H_INCLUDED)
#define MYGAME_H_INCLUDED

#include "FpsGame.h"

#define INTERVAL_COUNT  5000

class MyGame : public FpsGame
{
public:
    MyGame();
    virtual ~MyGame();
    virtual void updateEntities(int curtime);

protected:
    int countdown;
};

#endif // MYGAME_H_INCLUDED
